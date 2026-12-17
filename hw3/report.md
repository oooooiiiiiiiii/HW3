# 41443124 金廷臻
---
## HW3: Polynomial Class (Circular Linked List with Header)
---

## 1.解題說明

<img width="746" height="996" alt="image" src="https://github.com/user-attachments/assets/8abad3bd-b9d7-4af9-b9ed-e5bbc6c00644" />


**這次作業跟 HW2 一樣都是在做多項式（Polynomial）類別 差別在於上次是用動態陣列存每一項 這次題目要求改用「含有標頭節點的環狀鏈結串列（Circular Linked List with Header Node）」來當底層結構 除了基本的多項式加減乘（`+` `-` `*`）跟代入數值求值之外 也要透過運算子重載實作輸入（`>>`） 輸出（`<<`）複製建構子 指派運算子（`=`）以及解構子**

---

### 1-1.環狀串列與標頭節點（課本 4.4 & 4.5 節）

**在一般單向鏈結串列裡 最後一個節點的指標會指向 `nullptr`（或 0）但在環狀串列裡 最後一個節點會指回最前面 整條串列繞成一個圈**
**為了避免「空串列」或「零多項式」每次都要寫一堆特例判斷 課本 4.4 節跟 4.7.3 節的做法是在最前面多加一個不放實際多項式資料的標頭節點（Header Node，`head`）：**
* **當串列是空的時候 `head->next` 就直接指回 `head` 自己**
* **走訪串列的時候 從 `head->next`（第一筆真正的資料）開始走 只要繞回 `head` 就代表整條多項式走完了**
* **另外課本 4.5 節也有提到可用空間串列（Available-Space List，`av`）的概念 主要用來把刪除的節點串起來回收再利用 讓刪除整條環狀串列可以在 O(1) 時間完成 實作上則要確保解構子與指派運算子有正確釋放節點 才不會記憶體洩漏**

---

### 1-2.多項式結構與運算子重載（課本 4.7 節）

**這份程式把整個架構拆成五個類別來分工合作：**
1. **`ChainNode<T>`**：鏈結串列最基本的節點 裡面裝資料 `data` 跟指向下一個節點的指標 `next`
2. **`CircularListWithHeader<T>`**：利用 `ChainNode<T>` 串起來的附頭節點環形串列 負責前端插入（`InsertFront`）、尾端插入（`InsertBack`）跟記憶體管理
3. **`ChainIterator`**：定義在 `CircularListWithHeader` 裡的迭代器類別 像一根指著目前節點的手指，重載了 `*`、`->`、`++`、`!=`、`==` 讓外層可以直接一格一格走訪串列
4. **`Term`**：代表多項式裡的其中一項，包含係數 `coef`（`float`）跟指數 `exp`（`int`），並用 `friend` 讓 `Polynomial` 與 `operator<<` 可以直接存取
5. **`Polynomial`**：多項式本身 裡面有 `CircularListWithHeader<Term> poly` 並實作 `>>`、`<<`、`=`、`+`、`-`、`*` 與 `Evaluate(x)`

---

## 2.解題策略

**1. 參考課本 4.4 與 4.7 節的架構 先建立樣板類別 `ChainNode` 與 `CircularListWithHeader`
用標頭節點 `head` 把串列串成環狀 並寫好 `ChainIterator` 讓後面算多項式時不用一直手動碰指標**

**2. 輸入輸出用 `friend` 重載 `operator>>` 和 `operator<<`: 輸入時先用 `getline` 讀整行多項式字串 再丟進 `istringstream` 搭配 `peek()` 偷看下一個字元來拆出係數跟指數；輸出時則根據是不是第一項、係數是不是 1 或 -1、指數是不是 0 或 1 來排版**

**3. 加法（`operator+`）跟減法（`operator-`）參考課本 4.7.2 節的雙指標合併思路：用兩個迭代器 `ai`、`bi` 同時從頭開始走 指數大的先塞進結果串列 指數一樣就把係數相加或相減（如果抵銷變 0 就不存） 最後把還沒走完的那一條剩下的項全部接上去**

**4. 乘法（`operator*`）用雙層迴圈把兩邊每一項兩兩相乘（係數相乘、指數相加）再丟進 `std::map<int, float>` 幫我們自動把同次方的係數累加起來 因為 `map` 預設是照指數由小到大排
所以最後走訪 `map` 時用 `InsertFront` 塞進新串列 出來剛好就是指數由大到小**

---

## 3. Algorithm Design & Programming

### 完整程式碼

```cpp
#include <iostream>
#include <sstream>   // 用來把輸入的多項式字串轉成串流 istringstream 逐項解析
#include <map>       // 乘法時用來暫存 <指數,係數> 並自動合併同類項
#include <ctime>     // 計算運算花費的時間 clock()
#include <cstdlib>   // 使用 system("chcp 65001")解決亂碼
#include <string>

using namespace std;

// 前向宣告：先告訴編譯器後面會有 CircularListWithHeader 這個樣板類別
// 這樣 ChainNode 裡面的 friend 宣告才不會報錯
template <class T>
class CircularListWithHeader;

// ==========================================
// 1. ChainNode 類別：鏈結串列的單一節點
// ==========================================
template <class T>
class ChainNode {
    // 讓 CircularListWithHeader 可以直接存取節點的私有成員 data 和 next
    friend class CircularListWithHeader<T>;

private:
    T data;              // 節點存的資料（在多項式裡會是 Term 物件）
    ChainNode<T>* next;  // 指向下一個節點的指標

public:
    // 預設建構子：初始化為空資料、指標指向 nullptr
    ChainNode() : data(), next(nullptr) {}

    // 帶資料的建構子
    ChainNode(const T& d) : data(d), next(nullptr) {}

    // 帶資料與下一個節點指標的建構子
    ChainNode(const T& d, ChainNode<T>* n) : data(d), next(n) {}
};

// ==========================================
// 2. CircularListWithHeader 類別：附標頭節點的環形串列
// ==========================================
template <class T>
class CircularListWithHeader {
private:
    ChainNode<T>* head;  // 指向標頭節點（不存實際資料 作為起點與終點標記）

    // 內部輔助函式：把整條環形串列的節點都 delete 掉 避免記憶體洩漏
    void clearNodes() {
        if (!head) return;
        ChainNode<T>* curr = head->next;
        while (curr != head) {
            ChainNode<T>* nxt = curr->next; // 先記住下一個節點 避免 delete 後斷掉
            delete curr;
            curr = nxt;
        }
        delete head;  //最後把標頭節點本身也釋放掉
        head = nullptr; //指標歸零 避免變成懸空指標
    }

public:
    CircularListWithHeader();                                         // 預設建構子
    CircularListWithHeader(const CircularListWithHeader<T>& other);   // 複製建構子
    CircularListWithHeader<T>& operator=(const CircularListWithHeader<T>& other); // 指派運算子
    ~CircularListWithHeader();                                        // 解構子

    void InsertFront(const T& e);  // 在標頭節點後面（串列最前端）插入元素
    void InsertBack(const T& e);   // 在串列最尾端插入元素

    class ChainIterator;           // 宣告內部迭代器類別
    ChainIterator begin() const;   // 回傳指向第一個實際資料節點的迭代器
    ChainIterator end() const;     // 回傳指向標頭節點的迭代器（當作繞完一圈的終點）
};

// ==========================================
// 3. ChainIterator 類別：環形串列的迭代器
// ==========================================
template <class T>
class CircularListWithHeader<T>::ChainIterator {
private:
    ChainNode<T>* current; // 目前迭代器指到的節點

public:
    ChainIterator(ChainNode<T>* startNode=nullptr); // 建構子 預設指向 nullptr

    T& operator*() const;          // 取值運算子 (*it)：拿到目前節點裡面的 data
    T* operator->() const;         // 箭頭運算子 (it->coef)：方便直接存取 Term 成員
    ChainIterator& operator++();   // 前置遞增 (++it)：往下一格移動
    ChainIterator operator++(int); // 後置遞增 (it++)：往下一格移動 回傳移動前的位置

    bool operator!=(const ChainIterator right) const; // 判斷兩個迭代器是不是不同位置
    bool operator==(const ChainIterator right) const; // 判斷兩個迭代器是不是相同位置
};

// ---------- ChainIterator 成員函式實作 ----------
// 迭代器建構子：設定起始指向的節點
template <class T>
CircularListWithHeader<T>::ChainIterator::ChainIterator(ChainNode<T>* startNode) {
    current = startNode;
}

// 重載 *：回傳目前節點儲存的資料參考 可直接讀寫內容
template <class T>
T& CircularListWithHeader<T>::ChainIterator::operator*() const {
    return current->data;
}

// 重載 ->：回傳目前節點資料的記憶體位址 方便用 it->coef 存取成員
template <class T>
T* CircularListWithHeader<T>::ChainIterator::operator->() const {
    return &current->data;
}

// 重載前置 ++：先移到下一個節點 再回傳更新後的自己
template <class T>
typename CircularListWithHeader<T>::ChainIterator&
CircularListWithHeader<T>::ChainIterator::operator++() {
    current = current->next;
    return *this;
}

// 重載後置 ++：先備份原本的迭代器 移到下一個節點後回傳舊的備份
template <class T>
typename CircularListWithHeader<T>::ChainIterator
CircularListWithHeader<T>::ChainIterator::operator++(int) {
    ChainIterator old = *this; // 先把舊的位置存起來 
    current = current->next;   // 再移到下一個節點
    return old;                // 回傳舊的位置
}

// 重載 !=：比較兩個迭代器是否指向不同節點 常用於 for 迴圈終止條件
template <class T>
bool CircularListWithHeader<T>::ChainIterator::operator!=(const ChainIterator right) const {
    return current != right.current;
}

// 重載 ==：比較兩個迭代器是否指向同一個節點
template <class T>
bool CircularListWithHeader<T>::ChainIterator::operator==(const ChainIterator right) const {
    return current == right.current;
}

// ---------- CircularListWithHeader 成員函式實作 ----------



// 建構子：建立標頭節點並讓它指向自己 形成空的環形串列
template <class T>
CircularListWithHeader<T>::CircularListWithHeader() {
    head = new ChainNode<T>();
    head->next = head;
}

// 複製建構子：重新配置新節點 把 other 的每個節點依序複製過來
template <class T>
CircularListWithHeader<T>::CircularListWithHeader(const CircularListWithHeader<T>& other) {
    head = new ChainNode<T>(); // 先建立自己的標頭節點
    head->next = head;
    if (!other.head) return;// 如果來源沒有標頭節點 直接回傳

    ChainNode<T>* tail = head; //tail 用來記錄目前新串列的最後一個節點 方便接在後面
    for (ChainNode<T>* curr = other.head->next; curr != other.head; curr = curr->next) {
        ChainNode<T>* newNode = new ChainNode<T>(curr->data, head);// 建立新節點並指回標頭
        tail->next = newNode;// 把新節點接在尾端
        tail = newNode; // 更新 tail 指標
    }
}

// 指派運算子：先清掉原本自己的節點 再把 other 複製過來
template <class T>
CircularListWithHeader<T>&
CircularListWithHeader<T>::operator=(const CircularListWithHeader<T>& other) {
    if (this != &other) { // 避免自己指派給自己 (a = a)
        clearNodes(); // 先釋放原本串列的節點
        head = new ChainNode<T>(); // 重新建立空的標頭節點
        head->next = head;
        if (other.head) {
            ChainNode<T>* tail = head;
            for (ChainNode<T>* curr = other.head->next; curr != other.head; curr = curr->next) {
                ChainNode<T>* newNode = new ChainNode<T>(curr->data, head);
                tail->next = newNode;
                tail = newNode;
            }
        }
    }
    return *this; // 回傳自身參考，支援連續指派 (a = b = c)
}

// 解構子：物件生命週期結束時釋放所有節點
template <class T>
CircularListWithHeader<T>::~CircularListWithHeader() {
    clearNodes();
}

// InsertFront：把新節點插在 head 的正後方（變成第一筆資料）
template <class T>
void CircularListWithHeader<T>::InsertFront(const T& e) {
    ChainNode<T>* newNode = new ChainNode<T>(e);
    if (head) {
        newNode->next = head->next; // 新節點先接住原本的第一個節點
        head->next = newNode;       // 再讓 head 指向新節點
    } else {
        head = new ChainNode<T>();
        head->next = newNode;
        newNode->next = head;
    }
}

// InsertBack：走到目前最後一個節點 把新節點接在它後面並指回 head
template <class T>
void CircularListWithHeader<T>::InsertBack(const T& e) {
    ChainNode<T>* newNode = new ChainNode<T>(e);
    if (head) {
        newNode->next = head;       // 新節點當尾巴 所以 next 指回 head
        ChainNode<T>* last = head;
        while (last->next != head) {
            last = last->next;      // 一路找到目前的最後一顆節點
        }
        last->next = newNode;       // 接上去完成循環
    } else {
        head = new ChainNode<T>();
        head->next = newNode;
        newNode->next = head;
    }
}

// begin()：從頭節點的下一個開始 這才是第一筆真正的多項式資料
template <class T>
typename CircularListWithHeader<T>::ChainIterator
CircularListWithHeader<T>::begin() const {
    return CircularListWithHeader<T>::ChainIterator(head->next);
}

// end()：回傳指向標頭節點的迭代器 走訪時遇到 head 就停下來
template <class T>
typename CircularListWithHeader<T>::ChainIterator
CircularListWithHeader<T>::end() const {
    return CircularListWithHeader<T>::ChainIterator(head);
}

// ==========================================
// 4. Term 類別：代表多項式中的單一項 (係數 指數)
// ==========================================
class Polynomial; // 前向宣告 讓 Term 可以把 Polynomial 設成 friend

class Term {
    friend class Polynomial;
    friend ostream& operator<<(ostream& output, const Polynomial& p);

private:
    float coef; // 係數（例如 5x^9 的 5）
    int exp;    // 指數（例如 5x^9 的 9）

public:
    Term(float c = 0.0f, int e = 0) : coef(c), exp(e) {}

    // 快速設定係數和指數，並回傳自己方便直接丟進 InsertBack / InsertFront
    Term Set(float c, int e) {
        this->coef = c;
        this->exp = e;
        return *this;
    }
};

// ==========================================
// 5. Polynomial 類別：多項式本體與各種運算
// ==========================================
class Polynomial {
    friend istream& operator>>(istream& input, Polynomial& p);
    friend ostream& operator<<(ostream& output, const Polynomial& p);

private:
    CircularListWithHeader<Term> poly; // 底層用附頭節點的環形串列存所有非零項

public:
    Polynomial();                                   // 預設建構子 p(x) = 0
    Polynomial(const Polynomial& a);                // 複製建構子
    ~Polynomial();                                  // 解構子
    const Polynomial& operator=(const Polynomial& a); // 指派運算子
    Polynomial operator+(const Polynomial& b) const;  // 加法
    Polynomial operator-(const Polynomial& b) const;  // 減法
    Polynomial operator*(const Polynomial& b) const;  // 乘法
    float Evaluate(float x) const;                    // 代入 x 求值
};

// ---------- Polynomial 成員函式實作 ----------

Polynomial::Polynomial() : poly() {}

Polynomial::Polynomial(const Polynomial& a) : poly(a.poly) {}

Polynomial::~Polynomial() {
    // poly 是物件成員 離開作用域時會自動呼叫 ~CircularListWithHeader() 釋放節點
}

// 多載輸入運算子 >>：支援直接輸入像 5x^9-3x^8+x-10 這樣的多項式字串
istream& operator>>(istream& input, Polynomial& p) {
    Term tmp;
    float t_coef = 0.0f;
    int t_exp = 0;

    string s;
    // 跳過前面可能殘留的空行（例如前一次 cin 留下的換行符號）
    while (getline(input, s) && s.empty()) {}
    if (!input && s.empty()) return input;

    istringstream sin(s);               // 把整行字串轉成字串串流 方便解析
    p.poly = CircularListWithHeader<Term>(); // 清空原本的多項式重新建立

    while (sin >> ws && !sin.eof()) {
        int sign = 1; // 紀錄正負號 方便處理像 -x^2 這種省略係數 1 的寫法

        if (sin.peek() == '+') {
            sin.ignore(1); // 忽略正號
        } else if (sin.peek() == '-') {
            sin.ignore(1); // 記下負號
            sign = -1;
        }

        sin >> ws; // 跳過符號後面可能有的空白

        // 情況 1：省略係數 1 的項，例如 x^3、-x^2、x、-x
        if (sin.peek() == 'x' || sin.peek() == 'X') {
            sin.ignore(1); // 跳過 'x'
            if (!sin.eof() && sin.peek() == '^') {
                sin.ignore(1); // 跳過 '^'
                sin >> t_exp;  // 讀取指數
                p.poly.InsertBack(tmp.Set(static_cast<float>(sign), t_exp));
            } else {
                // 後面沒接 '^' 代表指數預設是 1
                p.poly.InsertBack(tmp.Set(static_cast<float>(sign), 1));
            }
        }
        // 情況 2：有明確寫出係數的標準項或常數項 例如 5x^9、3x、10
        else {
            sin >> t_coef;
            t_coef *= sign; //把剛剛讀到的正負號乘回去

            if (!sin.eof() && (sin.peek() == 'x' || sin.peek() == 'X')) {
                sin.ignore(1); // 跳過 'x'
                if (!sin.eof() && sin.peek() == '^') {
                    sin.ignore(1); // 跳過 '^'
                    sin >> t_exp;  // 讀取指數
                    if (t_coef != 0.0f) {
                        p.poly.InsertBack(tmp.Set(t_coef, t_exp));
                    }
                } else {
                    // 有 x 但沒 '^' 代表一次項
                    if (t_coef != 0.0f) {
                        p.poly.InsertBack(tmp.Set(t_coef, 1));
                    }
                }
            } else {
                // 後面沒有 x 代表是常數項（指數為 0）
                if (t_coef != 0.0f) {
                    p.poly.InsertBack(tmp.Set(t_coef, 0));
                }
            }
        }
    }
    return input;
}

// 多載輸出運算子 <<：自動處理正負號、係數為 1/-1、指數為 0/1 的排版
ostream& operator<<(ostream& output, const Polynomial& p) {
    // 如果串列是空的（零多項式），直接印 0
    if (p.poly.begin() == p.poly.end()) {
        output << "0";
        return output;
    }

    for (CircularListWithHeader<Term>::ChainIterator i = p.poly.begin(); i != p.poly.end(); i++) {
        // 不是第一項且係數為正數時 前面補上 "+"
        if (i != p.poly.begin() && i->coef > 0) {
            output << "+";
        }

        if (i->exp == 0) {
            output << i->coef;                 // 常數項只印係數
        } else if (i->coef == 1 && i->exp == 1) {
            output << "x";                     // 1x^1 簡寫成 x
        } else if (i->coef == -1 && i->exp == 1) {
            output << "-x";                    // -1x^1 簡寫成 -x
        } else if (i->exp == 1) {
            output << i->coef << "x";          // 一次項不印 ^1
        } else if (i->coef == 1) {
            output << "x^" << i->exp;          // 係數 1 省略不印
        } else if (i->coef == -1) {
            output << "-x^" << i->exp;         // 係數 -1 只印負號
        } else {
            output << i->coef << "x^" << i->exp; // 一般情況
        }
    }
    return output;
}

// 指派運算子 =：把 a 的環形串列深拷貝到自己身上
const Polynomial& Polynomial::operator=(const Polynomial& a) {
    if (this != &a) {
        poly = a.poly;
    }
    return *this;
}

// 多項式加法 +：雙迭代器同步走訪比較指數（時間複雜度 O(n + m)）
Polynomial Polynomial::operator+(const Polynomial& b) const {
    Term temp;
    CircularListWithHeader<Term>::ChainIterator ai = poly.begin();
    CircularListWithHeader<Term>::ChainIterator bi = b.poly.begin();
    Polynomial c;

    while (ai != poly.end() && bi != b.poly.end()) {
        if (ai->exp == bi->exp) {
            // 指數相同：係數相加 不為 0 才存進結果
            float sum = ai->coef + bi->coef;
            if (sum != 0.0f) {
                c.poly.InsertBack(temp.Set(sum, ai->exp));
            }
            ai++;
            bi++;
        } else if (ai->exp < bi->exp) {
            // b 的指數比較大 先把 b 放進結果 bi往前走
            c.poly.InsertBack(temp.Set(bi->coef, bi->exp));
            bi++;
        } else {
            // a 的指數比較大 先把 a 放進結果 ai往前走
            c.poly.InsertBack(temp.Set(ai->coef, ai->exp));
            ai++;
        }
    }

    // 把還沒走完的剩餘項目補進結果串列
    while (ai != poly.end()) {
        c.poly.InsertBack(temp.Set(ai->coef, ai->exp));
        ai++;
    }
    while (bi != b.poly.end()) {
        c.poly.InsertBack(temp.Set(bi->coef, bi->exp));
        bi++;
    }
    return c;
}

// 多項式減法 -：邏輯跟加法一樣 但遇到 b 的項目要記得變號 (-bi->coef)
Polynomial Polynomial::operator-(const Polynomial& b) const {
    Polynomial c;
    Term temp;
    CircularListWithHeader<Term>::ChainIterator ai = poly.begin();
    CircularListWithHeader<Term>::ChainIterator bi = b.poly.begin();

    while (ai != poly.end() && bi != b.poly.end()) {
        if (ai->exp > bi->exp) {
            c.poly.InsertBack(temp.Set(ai->coef, ai->exp));
            ai++;
        } else if (ai->exp < bi->exp) {
            // 因為是 a - b 所以 b 單獨出現的項要乘上 -1
            c.poly.InsertBack(temp.Set(bi->coef * -1, bi->exp));
            bi++;
        } else {
            float diff = ai->coef - bi->coef;
            if (diff != 0.0f) {
                c.poly.InsertBack(temp.Set(diff, ai->exp));
            }
            ai++;
            bi++;
        }
    }

    // a 剩下的項直接照抄
    while (ai != poly.end()) {
        c.poly.InsertBack(temp.Set(ai->coef, ai->exp));
        ai++;
    }
    // b 剩下的項一樣要記得變號
    while (bi != b.poly.end()) {
        c.poly.InsertBack(temp.Set(bi->coef * -1, bi->exp));
        bi++;
    }
    return c;
}

// 多項式乘法 *：雙層迴圈展開後用 map 合併同類項
Polynomial Polynomial::operator*(const Polynomial& b) const {
    Polynomial c;
    Term temp;
    CircularListWithHeader<Term>::ChainIterator ai, bi;
    map<int, float> data; // key = 指數, value = 該指數累加後的係數

    for (ai = poly.begin(); ai != poly.end(); ai++) {
        for (bi = b.poly.begin(); bi != b.poly.end(); bi++) {
            float t_coef = ai->coef * bi->coef; // 係數相乘
            int t_exp = ai->exp + bi->exp;      // 指數相加

            if (data.find(t_exp) == data.end()) {
                data[t_exp] = t_coef;  // 這個指數還沒出現過 直接新增
            } else {
                data[t_exp] += t_coef; // 已經出現過 把係數加上去
            }
        }
    }

    // map 會自動照 key（指數）由小到大排序
    // 所以依序用 InsertFront 塞進串列 最後就會變成指數由大到小
    for (auto id = data.begin(); id != data.end(); id++) {
        if (id->second != 0.0f) {
            c.poly.InsertFront(temp.Set(id->second, id->first));
        }
    }
    return c;
}

// Evaluate(x)：代入數值 x 計算多項式的值
float Polynomial::Evaluate(float x) const {
    float res = 0.0f;
    CircularListWithHeader<Term>::ChainIterator ai = poly.begin();

    while (ai != poly.end()) {
        float ans = ai->coef;
        // 乘上 x 的 exp 次方
        for (int i = 0; i < ai->exp; i++) {
            ans *= x;
        }
        res += ans; // 累加到總結果中
        ai++;
    }
    return res;
}

// ==========================================
// 主程式：測試輸入、輸出、加減乘、求值與計時
// ==========================================
int main() {
    system("chcp 65001 > nul"); // 設定 Windows 終端機為 UTF-8 避免中文亂碼
    clock_t start, finish;
    Polynomial a, b;

    cout << "輸入a多項式: ";
    cin >> a;
    cout << "輸入b多項式: ";
    cin >> b;
    cout << "----------------------------------------\n";
    cout << "a = " << a << '\n';
    cout << "b = " << b << '\n';

    start = clock();
    Polynomial sum = a + b;
    finish = clock();
    cout << "a+b = " << sum << "  需時: " << (double)(finish - start) / CLOCKS_PER_SEC << "s\n";

    start = clock();
    Polynomial diff = a - b;
    finish = clock();
    cout << "a-b = " << diff << "  需時: " << (double)(finish - start) / CLOCKS_PER_SEC << "s\n";

    start = clock();
    Polynomial prod = a * b;
    finish = clock();
    cout << "a*b = " << prod << "  需時: " << (double)(finish - start) / CLOCKS_PER_SEC << "s\n";
    cout << "----------------------------------------\n";

    cout << "請輸入x, 以求出a(x)、b(x)的值? ";
    float x;
    cin >> x;

    start = clock();
    float valA = a.Evaluate(x);
    finish = clock();
    cout << "a(" << x << ") = " << valA << "  需時: " << (double)(finish - start) / CLOCKS_PER_SEC << "s\n";

    start = clock();
    float valB = b.Evaluate(x);
    finish = clock();
    cout << "b(" << x << ") = " << valB << "  需時:" << (double)(finish - start) / CLOCKS_PER_SEC << "s\n";

    return 0;
}
```
---
## 4.效能分析
**假設多項式 a 有 m 項，多項式 b 有 n 項 乘法合併後有 k 個不同指數的項 最高次方為 E**

* **時間複雜度**:
  * **加法（`operator+`）與減法（`operator-`）**: 參考課本 4.7.2 節的分析 兩個迭代器 `ai`、`bi` 每次迴圈至少有一個會往前移 最多比較與插入 m + n次 雖然這份程式的 `InsertBack` 每次都會從頭找到尾巴（若未維護 `last` 指標會多花走訪時間） 演算法核心合併次數本身為 O(m + n)（如果再補一個 `last` 指標指向尾端 整體就能穩定壓在 O(m + n)）
  * **乘法（`operator*`）**: 雙層迴圈總共跑 m x n 次，每次查表與寫入 `std::map` 需要 O(log k)所以是 O(m x n x log k) 最後走訪 `map` 並用 `InsertFront` 插入只要 O(k)
  * **求值（`Evaluate`）**: 逐項用迴圈乘上 x 的次方 時間複雜度約為 O(m x E)
* **空間複雜度**:
  * 加法與減法結果最多有 m + n 個節點 為 O(m + n)
  * 乘法除了結果串列外 額外開了 `std::map` 暫存乘積項 最壞情況需要 O(m x n) 的空間
---
## 5.測試與驗證

### 測試案例:

| 測試案例 | 輸入參數 | 預期輸出 | 實際輸出 |
|----------|--------------|----------|----------|
| 測試一（基本運算與 HW2 同參數） | `a: 4x^5+3x^3+2x+1`<br>`b: 3x^3+5`<br>`x: 2` | `a+b = 4x^5+6x^3+2x+6`<br>`a-b = 4x^5+2x-4`<br>`a*b = 12x^8+9x^6+20x^5+6x^4+15x^3+10x+5`<br>`a(2) = 157`, `b(2) = 29` | <img width="446" height="239" alt="image" src="https://github.com/user-attachments/assets/7d685c7a-afce-4027-a6b9-a7ad2eea1c05" />
|
| 測試二（高次多項式與正負交替） | `a: 3x^9 - 2x^4 + 5`<br>`b: -x^9 + 4x^4 - 1`x: 1` | `a+b = 2x^9+2x^4+4`<br>`a-b = 4x^9-6x^4+6`<br>`a*b=-3x^18+14x^13-8x^9-8x^8+22x^4-5<br>`a(2) = 6`, `b(2) = 2` |<img width="388" height="232" alt="image" src="https://github.com/user-attachments/assets/36d4febc-be65-43e9-ab1d-ca2c5996d266" />
|
| 測試三（同次方完全抵銷與負號） | `a: 2x^2+3x`<br>`b: 2x^2+3x`<br>`x: 1` | `a+b = 4x^2+6x`<br>`a-b = 0`<br>`a*b = 4x^4+12x^3+9x^2`<br>`a(1) = 5`, `b(1) = 5` | <img width="308" height="237" alt="image" src="https://github.com/user-attachments/assets/91d05093-c66d-44e2-89e4-2109f6c421df" />
 |
| 測試四（b 有剩餘低次項的減法） | `a: 3x^3`<br>`b: x^2+5`<br>`x: 2` | `a+b = 3x^3+x^2+5`<br>`a-b = 3x^3-x^2-5`<br>`a*b = 3x^5+15x^3`<br>`a(2) = 24`, `b(2) = 9` |<img width="305" height="231" alt="image" src="https://github.com/user-attachments/assets/f6eb1eee-5e6e-4bf4-b499-ea650a657109" />
|

### 編譯與執行指令:

```bash
g++ -std=c++17 hw3.cpp -o hw3
./hw3
```

<!-- 這裡可以放你的編譯與執行畫面截圖 -->

<!-- <img width="500" alt="image" src="貼上你的執行截圖網址" /> -->

---
## 6.效能量測:
* **使用平台:Paiza.IO**
<img width="1262" height="1050" alt="image" src="https://github.com/user-attachments/assets/aa64372c-bd8f-420f-92ed-a1a4578f5968" />

* **空間容量:20.5kB**
* **耗費時間:8微秒**
---
## 7.申論及開發報告:

### 1.為什麼要從動態陣列改成「含標頭節點的環狀鏈結串列」
**上次 HW2 用動態陣列時 空間滿了就要重新開一個兩倍大的新陣列 再把資料全部搬過去 這次改成環狀鏈結串列後 多一項就 `new` 一顆新節點接上去就好 不用一直搬資料 而且多加一個標頭節點（`head`）之後 不管是零多項式還是正常多項式 結構都長得一樣（空的就是 `head->next == head`）寫迴圈走訪時不用一直判斷 `head == nullptr` 這種邊界狀況 乾淨很多**

### 2.關於課本 4.5 節的「可用空間串列（Available-Space List）」
**看課本的時候有注意到 如果每次刪除整條多項式都要一個節點一個節點 `delete` 時間會跟串列長度成正比（O(n)） 課本 4.5 節教的做法是額外維護一條靜態的回收鏈 `av`刪除整條環狀串列時只要把尾巴接到 `av`、再把 `av` 指向頭，就能在 O(1) 時間內把整條回收起來 之後需要新節點時再用 `GetNode` 從 `av` 拿來重複用 這次程式碼先把基礎的深拷貝跟 `clearNodes()` 解構釋放寫穩 避免記憶體洩漏 之後要進階優化時就能直接把 `new`/`delete` 換成 `GetNode`/`RetNode`**

### 3.遭遇到的困難與解決方案:
#### (1) 看懂樣板（`template`）、指標跟迭代器（`ChainIterator`）的寫法
* **問題**: 剛開始看 `CircularListWithHeader<T>::ChainIterator` 這種寫法真的看不懂 尤其是類別定義後面常忘記加分號 `;` 或是函式寫在類別外面時漏掉 `typename` 編譯器就會跑出一整排看不懂的錯
* **解決方案**: 把五個類別拆開來看清楚誰包誰（`Polynomial` 包 `CircularListWithHeader<Term>` 裡面裝 `ChainNode<Term>`） 確認每個 `class` 結尾都有補上 `;` 並把原本程式碼裡拼錯的地方（像是 `operator==` 寫成 `operator=`、`Term::Set` 把指數誤assign成係數）逐一修掉

#### (2) `operator=`、`operator-` 跟 `Evaluate` 的邏輯漏洞
* **問題**: 檢查程式碼時發現三個容易出事的地方：第一是 `operator=` 原本回傳區域變數的參考 函式結束後會變成懸空參考；第二是 `operator-` 處理 `b` 剩下的項時忘記變號（會變成加而不是減）；第三是 `Evaluate` 裡寫成 `res + ans;` 少了等號 算出來永遠是 0
* **解決方案**: 幫 `CircularListWithHeader` 補上完整的複製建構子與指派運算子做深拷貝`operator-` 的第二個 `while` 迴圈補上 `bi->coef * -1` `Evaluate` 改成 `res += ans;`，再拿幾組測資手算驗證就都正常了

#### (3) UTF-8 中文編碼亂碼問題
* **問題**: 在 Windows 終端機執行時 中文提示字容易變成亂碼
* **解決方案**: 跟 HW2 一樣 在 `main()` 一開始加上 `system("chcp 65001 > nul");`並把 `.cpp` 檔案存成 UTF-8 編碼

---
## 8.心得
   老實說這次 HW3 剛打開題目跟學長程式碼的時候真的有點看不太懂<br>
   之前對 class 跟 linked list 本來就只有略懂一點點 這次還一次加上樣板、環狀串列、標頭節點跟迭代器 剛開始看指標有點看不懂<br>
   後來把課本第 4 章翻出來對著圖慢慢看，才搞懂為什麼要多一個 head 節點，也比較理解迭代器其實就是幫我們一格一格走訪串列的工具<br>
   在整理程式碼的過程中 自己也順便抓出原本程式裡好幾個小bug 像是減法忘記變號、解構子沒釋放記憶體跟複製建構子沒寫好這些問題<br>
   跟上次 HW2 用動態陣列比起來 雖然鏈結串列寫起來比較麻煩、指標也比較容易寫錯 但寫完之後對 C++ 物件底層怎麼串資料跟管記憶體真的比以前清楚很多<br>
---
