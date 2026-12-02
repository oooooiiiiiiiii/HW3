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