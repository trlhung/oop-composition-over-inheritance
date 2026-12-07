<!-- Trang bìa | Đối chiếu hình thức theo tk Latex/project_report_tk.md & tk Latex/main.tex -->

<div align="center">

**TRƯỜNG ĐẠI HỌC KHOA HỌC TỰ NHIÊN, ĐHQG - TP.HCM**  
**KHOA CÔNG NGHỆ THÔNG TIN**

![Logo Trường Đại học Khoa học Tự nhiên, ĐHQG - TP.HCM](../tk%20Latex/assets/logo.png)

---

### BÁO CÁO NGHIÊN CỨU MÔN HỌC PHƯƠNG PHÁP LẬP TRÌNH HƯỚNG ĐỐI TƯỢNG

# COMPOSITION OVER INHERITANCE TRONG LẬP TRÌNH HƯỚNG ĐỐI TƯỢNG

</div>

- **Học phần:** Phương pháp Lập trình hướng đối tượng (CSC1003)
- **Lớp:** 25CTT5
- **Giảng viên hướng dẫn:** Trần Duy Thảo
- **Sinh viên thực hiện:** Trần Lê Hưng — **MSSV:** `25120332`
- **Ngôn ngữ mã nguồn minh họa:** C++

<div align="center"><strong>TP. Hồ Chí Minh, tháng 12 năm 2026</strong></div>

---

## Mục lục

- [Tóm tắt](#tom-tat)
- [Giới thiệu (Introduction)](#gioi-thieu)
- [Part 1 – Fundamental Concepts](#part-1)
  - [1.1. Inheritance](#part-1-1)
  - [1.2. Composition](#part-1-2) *(chưa biên soạn)*
  - [1.3. Composition vs. Inheritance](#part-1-3) *(chưa biên soạn)*
  - [1.4. Composition over Inheritance](#part-1-4) *(chưa biên soạn)*
- [Part 2 – Practical Examples](#part-2) *(chưa biên soạn)*
- [Part 3 – Design Problems and Refactoring](#part-3) *(chưa biên soạn)*
- [Part 4 – Critical Thinking and Trade-offs](#part-4) *(chưa biên soạn)*
- [Part 5 – Personal Conclusion](#part-5) *(sinh viên tự viết không dùng AI)*
- [Tài liệu Tham khảo](#tai-lieu-tham-khao)
- [Phụ lục – Danh mục Thuật ngữ & Từ viết tắt (Glossary)](#glossary) *(chưa biên soạn)*
- [AI Use Statement](#ai-use-statement)

---

<a id="tom-tat"></a>
## Tóm tắt

<!-- TODO: Viết tóm tắt ngắn (1 đoạn) sau khi hoàn thiện toàn bộ nội dung Part 1 – Part 5 và mã nguồn minh họa. -->

---

<a id="gioi-thieu"></a>
## Giới thiệu (Introduction)

Trong kỹ thuật lập trình hiện đại, lập trình hướng đối tượng — Object-Oriented Programming (OOP) — là một chuẩn mực cho kiến trúc hệ thống. Ở tầng thiết kế, *design patterns* là những mô hình tổ chức sự tương tác giữa các *objects* và các *classes* được tùy biến nhằm giải quyết một vấn đề thiết kế tổng quát có tính lặp lại trong một ngữ cảnh cụ thể [[1]](#ref-1):

> *"The design patterns in this book are descriptions of communicating objects and classes that are customized to solve a general design problem in a particular context."* — Gamma et al., Chapter 1, Section 1.1, p. 3 [[1]](#ref-1)

Các cơ chế nền tảng như `Inheritance` và `Composition` đóng vai trò cơ sở xây dựng nên các *design patterns* tổng quát cho hệ thống. Báo cáo này tập trung phân tích hai cơ chế nổi bật nhất của OOP là `Inheritance` và `Composition`, cùng các nguyên lý thiết kế kinh điển xoay quanh chúng. Các nguyên lý OOP và hệ thống ưu/nhược điểm phổ quát được tham khảo chủ yếu từ tài liệu *Design Patterns* của Gamma et al. [[1]](#ref-1), do đó ngôn ngữ dùng cho mã nguồn minh họa trong báo cáo được lựa chọn là **C++**.

<!-- TODO: Bổ sung 1–2 câu nêu rõ phạm vi và cấu trúc 5 phần (Part 1 – Part 5) của báo cáo. -->

---

<a id="part-1"></a>
## Part 1 – Fundamental Concepts

Trong OOP, hai cơ chế nền tảng được sử dụng để hiện thực hóa các *design patterns* là `Inheritance` (gồm *class inheritance* và *interface inheritance*) và `Composition` (*object composition*) [[1]](#ref-1). Trước khi đi sâu vào từng cơ chế, cần phân biệt hai cặp khái niệm cốt lõi sau (Bảng 1):

**Bảng 1.** Phân biệt các cặp khái niệm nền tảng giữa *Interface* và *Implementation* trong OOP [[1]](#ref-1).

| Cặp khái niệm | Thành phần thứ nhất | Thành phần thứ hai |
|---|---|---|
| **Type vs. Class** | **Type (`Interface`):** định nghĩa tập hợp các *operations* (hợp đồng giao tiếp) mà một đối tượng có thể đáp ứng. | **Class (`Implementation`):** định nghĩa cách đối tượng được cài đặt bên trong (*internal state* và phần *implementation* của các *operations*). |
| **Interface Inheritance vs. Class Inheritance** | **Interface Inheritance (`Subtyping`):** xác định *khi nào một đối tượng có thể được dùng thay thế cho đối tượng khác* (dựa trên việc chia sẻ chung *interface*, tạo nền tảng cho `Polymorphism`). | **Class Inheritance (`Implementation Inheritance`):** xác định *cách cài đặt của một lớp được xây dựng dựa trên cài đặt của lớp khác* (tái sử dụng mã nguồn và biểu diễn bên trong). |

*Lưu ý quan trọng:* Nhiều ngôn ngữ lập trình như C++ hay Java dùng chung một cú pháp kế thừa cho cả hai dạng trên nên rất dễ gây nhầm lẫn. Khi bàn về nguyên lý **"Composition over Inheritance"**, mục tiêu là hạn chế `class inheritance` (kế thừa cài đặt), chứ không phải loại bỏ `interface inheritance` — vốn rất cần thiết cho `Polymorphism` và cho chính `Composition` [[1]](#ref-1).

<a id="part-1-1"></a>
### 1.1. Inheritance

#### 1.1.1. Định nghĩa

`Inheritance` gồm hai dạng là `class inheritance` và `interface inheritance` [[1]](#ref-1):

- **`Class Inheritance`** là phương thức định nghĩa các lớp mới (*subclasses*) từ những lớp đã tồn tại (*parent classes*). Khi được định nghĩa bằng `class inheritance`, *subclass* thừa kế toàn bộ *data* và *operations* mà *parent class* định nghĩa. Nhờ đó, *object* được khởi tạo từ *subclass* sở hữu cả *data* và *operations* do bản thân *subclass* định nghĩa lẫn từ các *parent classes* của nó [[1]](#ref-1). <!-- GoF Ch. 1, Sec. 1.6, p. 15 -->
- **Phân biệt `abstract class` và `concrete class`** [[1]](#ref-1): <!-- GoF Ch. 1, Sec. 1.6, p. 15 -->
  - **`Abstract class`:** là lớp có chức năng chính là định nghĩa một *interface* chung cho các *subclasses* của nó. Một `abstract class` trì hoãn (*defer*) một phần hoặc toàn bộ *implementation* của các *operations* xuống cho từng lớp con tự định nghĩa, và không thể khởi tạo trực tiếp thành *object*.
  - **`Concrete class`:** là những lớp không phải `abstract class` — có phần cài đặt đầy đủ và có thể khởi tạo trực tiếp thành *object*.
- Một cách tổng quát, `class inheritance` là cơ chế mở rộng chức năng của ứng dụng bằng cách tái sử dụng những chức năng sẵn có, cho phép định nghĩa các đối tượng mới một cách nhanh chóng [[1]](#ref-1). <!-- GoF Ch. 1, Sec. 1.6, p. 17 -->

#### 1.1.2. Những vấn đề `Inheritance` giải quyết

1. **Tái sử dụng mã nguồn (*Code reuse*):** giúp tránh lặp lại mã nguồn (*code duplication*) giữa các lớp có chung *data*/*operations*, cho phép xây dựng lớp mới bằng cách chỉ viết phần khác biệt so với *parent class* [[1]](#ref-1).
2. **Định nghĩa họ đối tượng dùng chung *interface* và hỗ trợ `Polymorphism`:** thường thông qua việc kế thừa cùng một `abstract class` [[1]](#ref-1): <!-- GoF Ch. 1, Sec. 1.6, p. 18 -->
   - **Điều kiện dùng kế thừa đúng cách để tạo `Subtype`:** mọi lớp con kế thừa từ `abstract class` phải giữ trọn *interface* của lớp cha — chỉ thêm (*add*) hoặc ghi đè (*override*), **không ẩn đi** (*not hide*) các *operations* của lớp cha. Khi đó mọi lớp con đều đáp ứng được các *requests* của `abstract class` và thực sự là *subtype* thay thế được.
   - **Hai lợi ích khi *client* chỉ thao tác qua *interface* của `abstract class`:**
     - *Client* không cần biết kiểu cụ thể (*specific types*) của đối tượng đang dùng, miễn là đối tượng tuân thủ đúng *interface* mà *client* kỳ vọng.
     - *Client* không cần biết lớp cài đặt (*implementing classes*) bên dưới, mà chỉ phụ thuộc vào `abstract class` định nghĩa *interface*.
   - **Nguyên lý thiết kế cốt lõi rút ra (GoF):** ***"Program to an interface, not an implementation."*** Nguyên lý này giúp giảm mạnh *implementation dependencies* giữa các phân hệ — tạo nền tảng liên hệ trực tiếp tới Open/Closed Principle (OCP) và Dependency Inversion Principle (DIP) ở Part 4 [[1]](#ref-1).

#### 1.1.3. Ưu điểm và Nhược điểm

**Ưu điểm (*Advantages*):**

1. **Tái sử dụng và mở rộng nhanh (`class inheritance`):** nhờ được ngôn ngữ lập trình hỗ trợ trực tiếp, `class inheritance` được định nghĩa tĩnh tại *compile-time*, dễ dàng kế thừa *data*/*operations* và tùy biến thông qua `override` [[1]](#ref-1).
2. **Hỗ trợ `Polymorphism` (`interface inheritance`):** cho phép tạo họ đối tượng dùng chung *interface*, giúp *client* tương tác đồng nhất thông qua `abstract class` mà không cần thiết lập các cơ chế phân loại đối tượng thủ công [[1]](#ref-1).

**Nhược điểm (*Disadvantages*):**

1. **Phá vỡ `Encapsulation` (*white-box reuse*) và gây `Tight coupling`:** khái niệm *"white-box"* phản ánh việc thông qua `Inheritance`, các cơ chế được cài đặt trong *subclass* phụ thuộc vào chi tiết nội tại của *parent class*. Những thay đổi trong *parent class* dễ dẫn đến lỗi ở *subclass*, buộc *subclass* phải được rà soát và cập nhật mỗi khi *parent class* chỉnh sửa [[1]](#ref-1).
2. **Cố định tại *compile-time*:** quan hệ kế thừa và phần *implementation* được kế thừa bị khóa cứng từ lúc biên dịch, nên không thể thay đổi hành vi kế thừa của đối tượng một cách linh hoạt tại *runtime*. Khi đối tượng cần đổi hành vi trong quá trình chạy, `class inheritance` buộc phải tạo đối tượng mới từ lớp khác và sao chép lại trạng thái thay vì thay thế hành vi trực tiếp [[1]](#ref-1). <!-- GoF Ch. 1, Sec. 1.6, p. 19 -->
3. **Hạn chế tái sử dụng độc lập và dễ gây bùng nổ lớp con (`Subclass explosion`):** *subclass* buộc phải mang theo toàn bộ *data*, *operations* và các phụ thuộc từ *parent class*; nếu có phần cài đặt không phù hợp với ngữ cảnh mới thì rất khó tách *subclass* ra để tái sử dụng độc lập. Ngoài ra, khi đối tượng có nhiều chiều biến thiên độc lập nhưng lại dùng `Inheritance` để tổ hợp, số lượng *subclasses* sẽ tăng theo cấp số nhân (tích Descartes), làm cây phân cấp lớp phình to và khó bảo trì [[1]](#ref-1).

#### 1.1.4. Quan hệ `IS-A` (*IS-A Relationship*)

Theo Scott Meyers (*Effective C++*, Chapter 6, Item 32, p. 150), **`IS-A` relationship** là mối liên hệ giữa *subclass* và *parent class* khi khai báo *subclass* thông qua `public inheritance` [[2]](#ref-2). Khi viết *subclass* `A` kế thừa công khai từ *parent class* `B`, ta đang khẳng định rằng mọi đối tượng kiểu `A` đều **là** (*"is-a"*) kiểu `B`, nhưng không có chiều ngược lại — tức `B` đại diện cho khái niệm tổng quát hơn, còn `A` đại diện cho khái niệm cụ thể hơn suy ra từ `B` [[2]](#ref-2).

- **Ví dụ hợp lệ (`Student` `IS-A` `Person`):** một `Student` chắc chắn là một `Person`; mọi đặc tính mà đối tượng `Person` có (*tên, tuổi, ngày sinh...*) thì `Student` đều có, đồng thời `Student` có thêm những đặc tính riêng (*mã học sinh, lớp...*) mà `Person` không có. Quan trọng hơn, mọi thao tác áp dụng được cho `Person` đều áp dụng được cho `Student`, còn chiều ngược lại thì không [[2]](#ref-2).
- **Bẫy trực giác khi thiết kế `IS-A` (`Square` và `Rectangle`):** một cách trực quan theo hình học, ta dễ nghĩ có thể định nghĩa lớp `Square` (hình vuông) là một *subclass* kế thừa công khai từ lớp `Rectangle` (hình chữ nhật), bởi mọi hình vuông đều là hình chữ nhật nhưng không phải hình chữ nhật nào cũng là hình vuông (Đoạn mã 1).

```cpp
class Rectangle { /* ... */ };
class Square : public Rectangle { /* ... */ };
```

*Đoạn mã 1: Thiết kế `Square` kế thừa `Rectangle` qua `public inheritance` dễ gây nhầm lẫn theo trực giác hình học [[2]](#ref-2).*

Tuy nhiên, trong OOP thiết kế này là **SAI** khi xét `Rectangle` là đối tượng **`mutable`** (có thể thay đổi trạng thái sau khi khởi tạo): với một `Rectangle`, ta có thể tùy ý thay đổi độc lập chiều dài và chiều rộng; nếu khai báo `Square` `IS-A` `Rectangle`, đối tượng `Square` cũng phải đáp ứng được điều đó. Trên thực tế, độ dài các cạnh của hình vuông phải luôn bằng nhau, nên không thể độc lập thay đổi riêng một cặp cạnh mà giữ nguyên cặp cạnh còn lại [[2]](#ref-2).

Như vậy, về bản chất, **`IS-A` relationship** trong OOP là **hợp đồng hành vi**: mọi điều đúng với *parent class* buộc phải đúng với *subclass*, do đó cần cẩn trọng và không thiết lập cây kế thừa `IS-A` chỉ dựa trên trực giác toán học hay ngôn ngữ đời thường [[2]](#ref-2).

<a id="part-1-2"></a>
### 1.2. Composition

<!-- TODO: Chuyển ghi chú Part 1.2 (Định nghĩa Composition, khác biệt với Inheritance, quan hệ HAS-A, cách hỗ trợ code reuse & Delegation). -->

<a id="part-1-3"></a>
### 1.3. Composition vs. Inheritance

<!-- TODO: Bảng so sánh tổng hợp duy nhất gồm 6 tiêu chí (Code reuse, Coupling, Flexibility, Extensibility, Maintainability, Testing), mỗi ô có giải thích ngắn. -->

<a id="part-1-4"></a>
### 1.4. Composition over Inheritance

<!-- TODO: Ý nghĩa nguyên lý, lý do khuyến nghị, các vấn đề ngăn chặn, và giải thích vì sao không có nghĩa là không bao giờ dùng Inheritance. -->

---

<a id="part-2"></a>
## Part 2 – Practical Examples

<!-- TODO: Tối thiểu 3 ví dụ thuộc 3 lĩnh vực khác nhau (≥ 1 kịch bản tự nghĩ ngoài danh sách gợi ý); ví dụ có code C++ phải in Họ tên + MSSV và đính kèm console output thật. -->

---

<a id="part-3"></a>
## Part 3 – Design Problems and Refactoring

<!-- TODO: Thảo luận ≥ 3 vấn đề của Inheritance; refactor ≥ 1 thiết kế kèm bằng chứng lỗi, mã nguồn C++, sơ đồ lớp và nêu ≥ 1 điểm trở nên phức tạp/dài dòng hơn sau khi dùng Composition. -->

---

<a id="part-4"></a>
## Part 4 – Critical Thinking and Trade-offs

<!-- TODO: Thảo luận 6 câu hỏi tư duy phản biện & trade-offs kèm ví dụ minh họa. -->

---

<a id="part-5"></a>
## Part 5 – Personal Conclusion

<!-- Sinh viên tự viết hoàn toàn không sử dụng AI theo quy định đề bài. -->

---

<a id="tai-lieu-tham-khao"></a>
## Tài liệu Tham khảo

- <a id="ref-1"></a>**[1]** E. Gamma, R. Helm, R. Johnson, and J. Vlissides, *Design Patterns: Elements of Reusable Object-Oriented Software*, Addison-Wesley, 1994. ISBN: `0-201-63361-2`. *(Ch. 1, Sec. 1.1 p. 3; Sec. 1.6 pp. 15, 17–19.)*
- <a id="ref-2"></a>**[2]** S. Meyers, *Effective C++: 55 Specific Ways to Improve Your Programs and Designs*, 3rd ed., Addison-Wesley, 2005. ISBN: `0-321-33487-6`. *(Ch. 6, Item 32, p. 150.)*

<!-- TODO: Bổ sung đủ tối thiểu 6 nguồn tham khảo (≥ 2 nguồn uy tín) và xác nhận đã tự mở đọc trong AI_using_log.md. -->

---

<a id="glossary"></a>
## Phụ lục – Danh mục Thuật ngữ & Từ viết tắt (Glossary)

<!-- TODO: Hoàn thiện bảng thuật ngữ (~0.5–1 trang) gồm các thuật ngữ tiếng Anh và từ viết tắt dùng xuyên suốt báo cáo. -->

| Thuật ngữ / Viết tắt | Nghĩa đầy đủ / Giải thích ngắn |
|---|---|
| `OOP` | Object-Oriented Programming (Lập trình hướng đối tượng) |
| `OCP` | Open/Closed Principle |
| `DIP` | Dependency Inversion Principle |
| `LSP` | Liskov Substitution Principle |

---

<a id="ai-use-statement"></a>
## AI Use Statement

```text
I used AI tools for this assignment.
Tools used: ____________________
How I used them (1-3 sentences): ____________________
I checked all references and ran all submitted code. Part 5 is my own writing.
Name / Student ID / Date: Trần Lê Hưng / 25120332 / [YYYY-MM-DD]
```
