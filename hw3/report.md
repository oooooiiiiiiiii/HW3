# 41443124
---
## HW3: Polynomial Class (Circular Linked List)
---

## 1.解題說明
<img width="746" height="996" alt="image" src="https://github.com/user-attachments/assets/9dc48e28-9a56-4133-be7e-24cd7e74705b" />

**本次作業是實作 Polynomial（多項式） 要求 Polynomial 內部是要用「Circular Linked**
**Lists with Header Nodes」，也就是說要用環形鏈結串列作為底層儲存資料結構 因此在實**
**作上總共有五個類別分別是 ChainNode、CircularListWithHeader、ChainIterator、Term 和Polynommial** 

**ChainNode 和 Term 是最基底的資料類別，CircularListWithHeader 是實作在**
**ChainNode 之上 CircularListWithHeader 內部有 ChainIterator 類別用於環形串列可以有迭**
**器的功能 Polynomial 是實作在 CircularListWithHeader 之上 CircularListWithHeader 內**
**部資料是使用 Term 類別**

---

## 2.解題策略

**1.改用環狀鏈結串列（Circular Linked List）搭配標頭節點（Header Node）儲存非零項，不再受限於陣列容量大小，並將標頭節點 `exp` 設為 `-1` 作為走訪終止條件，簡化邊界判斷**

**2.建立靜態可用空間串列 `av` 管理回收節點，配置節點時優先從 `av` 取得，解構或清空多項式時直接將整條環狀串列接回 `av` 前端，實現 $O(1)$ 快速釋放記憶體**

**3.加減法利用雙指標同時走訪兩條串列 次方大的先接入結果、次方相同則係數相加或相減（不為 0 才建立節點）乘法用兩層迴圈逐項相乘 再透過加法合併同類項**

**4.使用 `friend` 多載 `>>` 與 `<<` 運算子 依照題目規定的外部表示法（先輸出項數 n 再依序輸出各組係數與次方）進行連續輸入與輸出**

---

## 3. Algorithm Design & Programming 

## 4.效能分析

## 5.測試與驗證

## 6.效能量測:

## 7.申論及開發報告:

## 8.心得
