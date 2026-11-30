# 41443124
---
## HW3: Polynomial Class (Circular Linked List)
---

## 1.解題說明
<img width="746" height="996" alt="image" src="https://github.com/user-attachments/assets/9dc48e28-9a56-4133-be7e-24cd7e74705b" />
**使用具標頭節點的環狀鏈結串列（Circular Linked List with Header Node）實作單變數多項式（Polynomial）類別，並搭配可用空間串列（Available-Space List）進行節點回收與記憶體管理，完成輸入輸出多載、複製建構、賦值、解構、加減乘法與代入求值功能**
---

### 1-1.節點與環狀串列結構 (Node & Circular List)

**每個多項式項次由一個節點（Node）表示，內部包含三個成員：`int coef`（整數係數）、`int exp`（次方）、`Node* link`（指向下一個節點的指標）**
**多項式採用「具標頭節點的環狀鏈結串列」儲存非零項，標頭節點的 `exp` 設為 `-1`，其餘非零項依照次方由大到小嚴格遞減排列（$e_1 > e_2 > \dots > e_n$）**

---

### 1-2.可用空間串列與運算子實作 (Available-Space List & Operators)

**參考課本 Section 4.5 實作靜態可用空間串列 `av`（Available-Space List），透過 `GetNode()` 與 `RetNode()` 重複利用釋放的節點，在刪除多項式時可直接將整條環狀串列接回 `av`，大幅提升記憶體回收效率**
**此外實作以下 9 個指定函式：**
- **(a) `operator>>`：讀取外部格式 $n, c_1, e_1, \dots, c_n, e_n$ 並建立環狀鏈結串列**
- **(b) `operator<<`：將環狀鏈結串列轉換為外部格式輸出**
- **(c) `Polynomial(const Polynomial& a)`：複製建構子（深拷貝）**
- **(d) `operator=(const Polynomial& a)`：賦值運算子（先回收舊串列再深拷貝）**
- **(e) `~Polynomial()`：解構子（將所有節點歸還至可用空間串列 `av`）**
- **(f) `operator+` / (g) `operator-` / (h) `operator*`：多項式加法、減法與乘法**
- **(i) `Evaluate(float x)`：代入浮點數 $x$ 計算多項式的值**

---

## 2.解題策略

**1.改用環狀鏈結串列（Circular Linked List）搭配標頭節點（Header Node）儲存非零項，不再受限於陣列容量大小，並將標頭節點 `exp` 設為 `-1` 作為走訪終止條件，簡化邊界判斷**

**2.建立靜態可用空間串列 `av` 管理回收節點，配置節點時優先從 `av` 取得，解構或清空多項式時直接將整條環狀串列接回 `av` 前端，實現 $O(1)$ 快速釋放記憶體**

**3.加減法利用雙指標同時走訪兩條串列，次方大的先接入結果、次方相同則係數相加或相減（不為 0 才建立節點）；乘法用兩層迴圈逐項相乘，再透過加法合併同類項**

**4.使用 `friend` 多載 `>>` 與 `<<` 運算子，依照題目規定的外部表示法（先輸出項數 $n$，再依序輸出各組係數與次方）進行連續輸入與輸出**

---

## 3. Algorithm Design & Programming 

## 4.效能分析

## 5.測試與驗證

## 6.效能量測:

## 7.申論及開發報告:

## 8.心得
