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

- [Giới thiệu (Introduction)](#gioi-thieu)
- [Part 1 – Fundamental Concepts](#part-1)
  - [1.1. Inheritance](#part-1-1)
  - [1.2. Composition](#part-1-2)
  - [1.3. Composition vs. Inheritance](#part-1-3)
  - [1.4. Composition over Inheritance](#part-1-4)
- [Part 2 – Practical Examples](#part-2) *(chưa biên soạn)*
- [Part 3 – Design Problems and Refactoring](#part-3) *(chưa biên soạn)*
- [Part 4 – Critical Thinking and Trade-offs](#part-4) *(chưa biên soạn)*
- [Part 5 – Personal Conclusion](#part-5) *(sinh viên tự viết không dùng AI)*
- [Tài liệu Tham khảo](#tai-lieu-tham-khao)
- [Phụ lục – Danh mục Thuật ngữ & Từ viết tắt (Glossary)](#glossary) *(chưa biên soạn)*
- [AI Use Statement](#ai-use-statement)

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

#### 1.2.1. Định nghĩa

`Object composition` (gọi tắt là `Composition`) là một cơ chế thay thế cho `class inheritance` nhằm tái sử dụng mã nguồn. Với cơ chế này, một chức năng mới phức tạp hơn được tạo thành bằng cách kết hợp nhiều đối tượng khác nhau [[1]](#ref-1). <!-- GoF Ch. 1, Sec. 1.6, p. 19 -->

Đối với `Composition`, các đối tượng được sử dụng làm thành phần cấu tạo bắt buộc phải có *well-defined interfaces* — tức *interface* của từng đối tượng phải được định nghĩa một cách chi tiết, chặt chẽ — và chúng chỉ tương tác với nhau thông qua các *interfaces* đó [[1]](#ref-1). Cách tái sử dụng mã nguồn này được gọi là *black-box reuse* (đối lập với *white-box reuse* của `Inheritance`), bởi không có bất kỳ chi tiết nội tại nào của các đối tượng thành phần (*component objects*) bị lộ ra hay có thể bị truy cập trực tiếp bởi đối tượng chứa, qua đó bảo toàn `Encapsulation` [[1]](#ref-1). <!-- GoF Ch. 1, Sec. 1.6, p. 19 -->

#### 1.2.2. Sự khác biệt so với `Inheritance`

So với `Inheritance`, `Composition` khác biệt trên ba phương diện cơ chế cốt lõi sau [[1]](#ref-1):

1. **Cơ chế tái sử dụng:** *white-box reuse* của `class inheritance` phụ thuộc vào chi tiết cài đặt bên trong của *parent class*, trong khi *black-box reuse* của `Composition` chỉ phụ thuộc vào bản thân *interface* — hai cách tiếp cận này đối lập nhau [[1]](#ref-1).
2. **Thời điểm ràng buộc (*Binding time*):** `Inheritance` được cố định tĩnh tại *compile-time*, trong khi `Composition` có thể thay đổi thành phần một cách linh hoạt xuyên suốt *run-time* (định nghĩa động), miễn là đối tượng mới tuân thủ cùng *interface* [[1]](#ref-1). <!-- GoF Ch. 1, Sec. 1.6, p. 19 -->
   - *Minh họa định nghĩa động tại run-time:* Giả sử một đối tượng `Hero` có hai phương thức tấn công là `Sword` và `Bow`. Nếu chương trình thiết kế hai phương thức này bằng `Inheritance`, hệ thống sẽ hình thành hai nhánh cây kế thừa độc lập là `Hero` → `SwordHero` và `Hero` → `BowHero`. Khi chương trình đang chạy mà người chơi muốn chuyển đổi phương thức tấn công, chương trình buộc phải thực hiện thao tác chuyển đổi gượng gạo: tạo đối tượng thuộc lớp phương thức tấn công mới, sao chép trạng thái hiện tại, rồi xóa bỏ đối tượng cũ. Ngược lại, với `object composition`, `Hero` chứa một thành phần `Attack` thông qua một *interface* chung; miễn là cả `Sword` và `Bow` cùng hiện thực (*implement*) *interface* này, việc thay đổi phương thức tấn công của `Hero` trong lúc chạy chỉ đơn giản là thay thế đối tượng `Attack`, giữ nguyên thể hiện `Hero` hiện có.
3. **Tác động lên kiến trúc hệ thống:** Khác với `Inheritance` dễ dẫn đến cây phân cấp lớp sâu và phình to, `Composition` giữ cho các lớp nhỏ gọn, tập trung vào một nhiệm vụ (*focused on one task*) và được đóng gói tốt (*encapsulated*), từ đó dễ quản lý hơn. Đổi lại, số lượng đối tượng tại *run-time* tăng lên và hành vi của hệ thống phụ thuộc nhiều vào sự tương tác giữa các đối tượng thay vì được định nghĩa tĩnh trong từng lớp [[1]](#ref-1). <!-- GoF Ch. 1, Sec. 1.6, p. 19 -->

#### 1.2.3. Quan hệ `HAS-A` (*HAS-A Relationship*)

Theo Scott Meyers (*Effective C++*, Chapter 6, Item 38), xét về mối quan hệ giữa các kiểu dữ liệu, `Composition` hình thành khi đối tượng thuộc kiểu này chứa đối tượng thuộc kiểu khác (Đoạn mã 2) [[2]](#ref-2).

```cpp
class Address { /* ... */ };
class PhoneNumber { /* ... */ };

class Person {
public:
    /* ... */
private:
    std::string name;
    Address address;
    PhoneNumber voiceNumber;
    PhoneNumber faxNumber;
};
```

*Đoạn mã 2: Minh họa quan hệ `HAS-A` thông qua việc lớp `Person` chứa các đối tượng thành phần thuộc kiểu khác [[2]](#ref-2).*

Trong ví dụ trên, đối tượng `Person` được tạo thành từ `std::string`, một đối tượng `Address` và hai đối tượng `PhoneNumber`. Ta có thể phát biểu rằng *"một `Person` có (`has-a`) `name`, `address`, `voiceNumber` và `faxNumber`"* — đây chính là quan hệ `HAS-A` giữa các đối tượng trong cơ chế `Composition` [[2]](#ref-2).

*Lưu ý:* Nếu `IS-A` là ngữ nghĩa thiết kế của `public inheritance`, thì `Composition` mang hai ngữ nghĩa khác nhau: `has-a` (như đã trình bày ở trên) và `is-implemented-in-terms-of` (được diễn giải chi tiết ở mục 1.2.4) [[2]](#ref-2).

#### 1.2.4. Cách `Composition` hỗ trợ tái sử dụng mã nguồn

`Composition` hỗ trợ tái sử dụng mã nguồn thông qua hai cơ chế chính:

1. **`Delegation` — tái sử dụng hành vi linh hoạt tại *run-time*:**
   `Composition` sở hữu cơ chế `Delegation`, đóng vai trò tương tự việc *subclass* chuyển giao *requests* cho *parent class* trong `Inheritance` [[1]](#ref-1). Với `Delegation`, có hai đối tượng tham gia xử lý một *request*: *receiver* (đối tượng nhận) tiếp nhận *request* và ủy quyền phần xử lý cho đối tượng thành phần đóng vai trò *delegate* (đối tượng đại diện), thay vì tự cài đặt lại hoặc kế thừa thông qua một `concrete class`. Ngoài ra, nếu *request* đòi hỏi ngữ cảnh của đối tượng hiện tại, *receiver* có thể truyền tham chiếu hoặc con trỏ tới chính nó (tương tự con trỏ `this`) khi ủy thác lời gọi xuống *delegate* [[1]](#ref-1). <!-- GoF Ch. 1, Sec. 1.6, p. 20 -->

   - *Ví dụ minh họa (`Window` và `Rectangle`):* Theo Gamma et al., để xây dựng một đối tượng cửa sổ hình chữ nhật, thay vì định nghĩa lớp `Window` làm *subclass* của lớp `Rectangle`, lớp `Window` có thể tái sử dụng các hành vi của `Rectangle` bằng cách lưu giữ một thể hiện (*instance*) `Rectangle` làm biến thành viên của chính nó và ủy quyền lời gọi các hành vi liên quan cho đối tượng đó [[1]](#ref-1). Lợi ích chính của cách tiếp cận này là khả năng phối hợp các hành vi khác nhau tại *run-time* và linh hoạt thay đổi cách điều phối chúng: ví dụ, cửa sổ có thể chuyển thành hình tròn chỉ bằng cách đổi đối tượng `Rectangle` mà `Window` đang giữ thành `Circle` (giả định cả `Rectangle` và `Circle` cùng hiện thực một *interface* / `abstract class` chung, và `Window` giữ thành phần thông qua con trỏ hoặc tham chiếu tới *interface* đó) [[1]](#ref-1).
   - *Đánh đổi:* Tương tự các kỹ thuật tăng tính linh hoạt khác dựa trên `object composition`, một phần mềm được tham số hóa càng sâu thì càng phức tạp trong việc đọc hiểu và truy vết luồng thực thi. Tuy vậy, `Delegation` vẫn là một cơ chế hữu dụng khi mức độ phức tạp hóa phát sinh là xứng đáng để đổi lấy sự tiện lợi mang lại, và việc đánh giá điều này phụ thuộc vào ngữ cảnh của từng bài toán cụ thể [[1]](#ref-1).

2. **`is-implemented-in-terms-of` — tái sử dụng có chọn lọc ở tầng cài đặt:**
   Ở *implementation domain*, `Composition` còn mang ngữ nghĩa `is-implemented-in-terms-of`, tức một lớp chứa đối tượng của lớp khác làm thành phần `private` để tận dụng phần cài đặt sẵn có [[2]](#ref-2).

   - *Ví dụ minh họa (`Set<T>` cài đặt dựa trên `std::list<T>`):* Một ví dụ do Scott Meyers đưa ra là việc cài đặt `Set` dựa trên `std::list` của C++ [[2]](#ref-2). Ta không thể sử dụng `public inheritance` vì `Set` và `std::list` vi phạm quan hệ `IS-A`: `std::list` cho phép các phần tử trùng lặp trong khi một đối tượng `Set` chỉ chứa các phần tử độc nhất. Thay vào đó, ta cài đặt lớp `Set` giữ một `std::list` bên trong ở phạm vi `private` và chỉ gọi lại các thao tác cần thiết của `std::list`, qua đó giúp giữ cho *interface* công khai được sạch sẽ (Đoạn mã 3) [[2]](#ref-2).

```cpp
template<class T>
class Set {
public:
    bool member(const T& item) const;
    void insert(const T& item);
    void remove(const T& item);
    std::size_t size() const;
private:
    std::list<T> rep;
};

template<typename T>
bool Set<T>::member(const T& item) const {
    return std::find(rep.begin(), rep.end(), item) != rep.end();
}

template<typename T>
void Set<T>::insert(const T& item) {
    if (!member(item)) rep.push_back(item);
}

template<typename T>
void Set<T>::remove(const T& item) {
    typename std::list<T>::iterator it = std::find(rep.begin(), rep.end(), item);
    if (it != rep.end()) rep.erase(it);
}

template<typename T>
std::size_t Set<T>::size() const {
    return rep.size();
}
```

*Đoạn mã 3: Cài đặt lớp `Set<T>` dựa trên thành phần `private` `std::list<T>` theo ngữ nghĩa `is-implemented-in-terms-of` [[2]](#ref-2).*

   - *Đánh đổi:* Nhược điểm của phương pháp này là lập trình viên phải viết các hàm chuyển tiếp tường minh thay vì được tự động thừa hưởng các phương thức như khi dùng `Inheritance` [[2]](#ref-2).

<a id="part-1-3"></a>
### 1.3. Composition vs. Inheritance

Trên cơ sở các đặc trưng kỹ thuật đã phân tích ở mục 1.1 và mục 1.2, Bảng 2 tổng hợp so sánh giữa `Composition` và `Inheritance` theo sáu tiêu chí thiết kế cốt lõi.

**Bảng 2.** So sánh tổng hợp giữa `Composition` và `Inheritance` theo 6 tiêu chí thiết kế [[1]](#ref-1), [[2]](#ref-2).

| Tiêu chí | `Composition` | `Inheritance` |
|---|---|---|
| **Code reuse** | Lợi thế lớn nhất là khả năng tái sử dụng có chọn lọc và tổ hợp nhiều thành phần độc lập thông qua *interface*, từ đó giúp *codebase* bảo toàn `Encapsulation`.<br><br>Tuy nhiên, việc phải viết thêm mã chuyển tiếp tường minh và phát sinh thêm tầng gián tiếp lại khiến luồng thực thi khó theo dõi hơn trong triển khai thực tiễn. | Khả năng tái sử dụng một cách tự động, nhanh và ít mã lặp lại tại *compile-time*; cây kế thừa trực quan, dễ hình dung.<br><br>Tuy vậy, việc *subclass* thừa hưởng tất cả những phần cài đặt và phụ thuộc không cần thiết từ *parent class* dẫn đến khó khăn khi cần tách ra dùng độc lập trong ngữ cảnh khác. |
| **Coupling** | Hạn chế rất tốt hiện tượng *tight coupling*. Đối tượng chứa chỉ phụ thuộc vào *interface* công khai của *component objects*, nên thay đổi trong cài đặt bên trong thành phần không kéo theo lỗi dây chuyền.<br><br>Tuy nhiên, lợi thế này chỉ thực sự đạt được khi tương tác qua một `abstract class` hoặc *interface* ổn định; nếu một lớp chứa kiểu `concrete class` cụ thể hoặc *interface* thành phần thay đổi chữ ký hàm thì sự phụ thuộc vẫn tồn tại (dù nhẹ hơn phụ thuộc vào chi tiết nội tại của `class inheritance`). | Về mặt lợi thế, `interface inheritance` giúp *client* chỉ phụ thuộc vào `abstract class` (tức *interface*), qua đó giảm *implementation dependencies* với các lớp cài đặt bên dưới.<br><br>Bù lại, hiện tượng *tight coupling* do `class inheritance` gây ra (mạnh nhất giữa *parent class* và *subclass*) xuất phát từ việc *subclass* phụ thuộc vào chi tiết cài đặt bên trong *parent class*, dẫn đến mọi thay đổi trong *parent class* đều có rủi ro làm hỏng *subclass* kế thừa nó. |
| **Flexibility** | Định nghĩa động tại *run-time*: có thể thay đổi đối tượng thành phần và phối hợp hành vi linh hoạt khi chương trình đang chạy miễn tuân thủ cùng *interface* (ví dụ: đổi `Attack` của `Hero` giữa `Sword`/`Bow`; đổi `Rectangle` sang `Circle` trong `Window`).<br><br>Tuy nhiên, ta chỉ đạt được tính linh hoạt này khi đã dự trù và thiết kế sẵn các *well-defined interfaces* tại đúng vị trí cần thay đổi. Việc dự trù sai hoặc tách chức năng quá nhỏ sẽ tạo ra những logic phức tạp không cần thiết, đồng thời hành vi thực tế của chương trình ở *run-time* phụ thuộc vào cấu hình đối tượng động nên mã nguồn kém tường minh hơn so với cấu trúc tĩnh. | Đối với những cấu trúc nghiệp vụ ổn định, không cần thay đổi hành vi trong lúc chạy, các ràng buộc tĩnh tại *compile-time* mang lại lợi thế giúp luồng thực thi minh bạch, dễ dự đoán và kiểm tra kiểu chặt ngay khi biên dịch. Đồng thời, ở phía *client*, `interface inheritance` kết hợp với `Polymorphism` vẫn mang lại một mức linh hoạt nhất định vì *client* có thể làm việc đồng nhất với nhiều *subtypes* khác nhau.<br><br>Tuy nhiên, do tính chất cố định tĩnh tại *compile-time* nên không thể thay đổi hành vi trực tiếp tại *run-time*; nếu việc thay đổi là bắt buộc, chương trình sẽ phải chạy một luồng gượng gạo gồm tạo đối tượng mới → sao chép trạng thái → xóa đối tượng cũ (ví dụ: `SwordHero`/`BowHero`). |
| **Extensibility** | Lợi thế lớn nhất là có thể mở rộng chức năng mới bằng cách kết hợp thêm thành phần tuân thủ *interface* chung và điều phối hành vi qua `Delegation` mà không cần sửa lớp hiện có, tránh hiện tượng *subclass explosion* khi bài toán có nhiều chiều biến thiên độc lập.<br><br>Đổi lại, nếu yêu cầu bài toán mới phát sinh nằm ngoài những gì *interface* hiện tại dự trù — tức buộc phải sửa *interface* chung — thì các lớp thành phần hiện thực *interface* đó cũng phải sửa theo; đồng thời việc mở rộng cũng sẽ tạo ra nhiều lớp nhỏ cần quản lý. Do đó, khi thiết kế chương trình cần cẩn trọng dự trù các trường hợp biên và hướng mở rộng khả thi cho tương lai. | Ưu thế là khả năng mở rộng nhanh nhờ sự hỗ trợ trong cú pháp của ngôn ngữ khi bài toán chỉ biến thiên theo trục phân loại `IS-A` rõ ràng và giữ trọn *interface* gốc của *parent class*.<br><br>Về mặt hạn chế, khi xử lý bài toán đòi hỏi phải tổ hợp nhiều chiều biến thiên độc lập thì số lượng *subclasses* sẽ tăng nhanh (theo tích Descartes) và cây kế thừa sâu, gây khó khăn cho việc mở rộng tiếp. |
| **Maintainability** | Các lớp được tổ chức nhỏ gọn, `Encapsulation` được thiết lập chặt chẽ và giữ cho *interface* công khai sạch sẽ, dễ quản lý đơn lẻ từng lớp; đồng thời, việc sửa đổi cục bộ trong từng thành phần cũng ít gây ra hiệu ứng dây chuyền.<br><br>Đổi lại, số lượng đối tượng tại *run-time* tăng nhiều, hành vi của chương trình phụ thuộc vào tương tác động giữa các đối tượng này; đồng thời chương trình càng được tham số hóa sâu càng khó đọc hiểu *codebase*, khiến việc truy vết luồng thực thi khó khăn hơn. | Đối với các chương trình tĩnh, ổn định có cây kế thừa nông, quan hệ `IS-A` mang lại lợi thế lớn là tính trực quan, dễ đọc hiểu và lần theo luồng thực thi.<br><br>Ngược lại, nguy cơ lỗi dây chuyền do *tight coupling* khi sửa *parent class*, việc thiết kế sai quan hệ `IS-A` do chủ quan trực giác cũng như sự phình to của cây kế thừa làm việc bảo trì hệ thống trở nên khó khăn hơn. |
| **Testing** [[3]](#ref-3), [[4]](#ref-4) | Nhờ việc *components* được đưa vào thông qua *interface*, bản thân `Composition` đã tạo ra `Object Seam` sạch sẽ giúp thay thành phần thật bằng các `Test Doubles` như `Stub`, `Fake`, `Mock` dễ và gọn.<br><br>Đổi lại, kiểm thử cô lập bằng `Test Doubles` chưa đảm bảo sự phối hợp thật giữa các thành phần tại *run-time* nên cần bổ sung *integration testing* (và lạm dụng `Mock` có thể làm bộ test phụ thuộc quá chặt vào chi tiết tương tác). | Với cây kế thừa nông mà *parent class* nhỏ, thuần logic (không chứa các phụ thuộc ngoại vi như I/O, mạng, cơ sở dữ liệu...), việc kiểm thử *subclass* đơn giản nhờ loại bỏ nhu cầu dựng thêm *interface* hay `Test Doubles` trung gian.<br><br>Tuy vậy, vì *subclass* bị khóa cứng với *parent class* tại *compile-time*, việc đưa `Test Doubles` vào để cô lập lớp con khó khăn hơn (thường phải chắp vá thông qua các *testing subclasses* và `override` các hàm ảo). |

Vì mỗi cơ chế đều có ưu và nhược điểm tương ứng trên từng tiêu chí, thực tiễn triển khai không nên cực đoan chọn một cơ chế đơn nhất mà nên phối hợp để đạt hiệu quả tối đa. Một ví dụ triển khai khả dĩ là sử dụng `interface inheritance` để định nghĩa các *communication contracts* và `object composition` để tối ưu *code reuse* cũng như dễ dàng hoán đổi cài đặt. Đối với OOP nói riêng và kỹ thuật phần mềm nói chung, việc linh hoạt phối hợp nhiều cơ chế, nguyên lý đem lại hiệu quả cao hơn đáng kể cho không chỉ sự vận hành của hệ thống mà còn cho quy trình phát triển, kiểm thử, bảo trì và mở rộng về sau so với việc tuân thủ cứng nhắc một cơ chế duy nhất.

<a id="part-1-4"></a>
### 1.4. Composition over Inheritance

Trong cuốn *Design Patterns: Elements of Reusable Object-Oriented Software*, nhóm tác giả GoF đã đúc kết một nguyên lý thiết kế phần mềm trong OOP: <!-- GoF Ch. 1, Sec. 1.6, p. 20 -->

> *"Favor **object composition** over **class inheritance**."* — Gamma et al., Chapter 1, Section 1.6, p. 20 [[1]](#ref-1)  
> *(Tạm dịch: "Ưu tiên **object composition** hơn **class inheritance**.")*

Về mặt ngữ nghĩa, nguyên lý cho rằng trong OOP, ta nên **ưu tiên thiết kế hệ thống theo hướng `object composition` hơn là `class inheritance`**. Nguyên lý này được đúc kết sau khi nhóm tác giả so sánh hai cơ chế tái sử dụng mã nguồn là `Inheritance` và `Composition`.

Cần nhận định rõ rằng, nguyên văn nguyên lý dùng từ *"favor"* mang nghĩa **ta ưu tiên chứ không cực đoan** sử dụng cơ chế `object composition` thay cho `class inheritance` bất cứ khi nào có thể. Đồng thời, nguyên lý cũng chỉ xét cụ thể `object composition` của `Composition` và `class inheritance` của `Inheritance`; cách gọi *"Composition over Inheritance"* (tức *"ưu tiên `Composition` hơn `Inheritance`"*) chỉ đơn thuần là bản rút gọn phổ biến cho nguyên lý gốc của GoF. Do đó, cần hiểu đúng phạm vi của nguyên lý chứ không thể hiểu máy móc thành ***loại bỏ mọi dạng `Inheritance`***.

Như đã trình bày trong **Bảng 2** so sánh chung giữa hai cơ chế `Composition` và `Inheritance`, phần lớn các nhược điểm của `Inheritance` (*phá vỡ `Encapsulation`, `tight coupling`, thiếu linh hoạt tại `run-time`...*) xảy ra do biến thể **`class inheritance`**; mặt khác, **`object composition` giải quyết đúng những bài toán mà `class inheritance` giải quyết trong khi không gây ra các nhược điểm tương tự**. Mặc dù vẫn tồn tại những đánh đổi riêng (đã nêu trong Bảng 2), song về mặt tối ưu mã nguồn thì những đánh đổi đó trong phần lớn ngữ cảnh là chấp nhận được khi so với hiệu quả mang lại của `object composition`. Do đó, nguyên lý này chính là **tư duy thiết kế để giải quyết những bài toán như vậy một cách tổng quát, chuẩn mực ở tầng thiết kế**.

Vẫn theo GoF, trong trường hợp lý tưởng, ta sẽ không cần tạo thêm các *components* mới để đạt được hiệu quả tái sử dụng mã nguồn, mà hoàn toàn có thể đạt được mọi tính năng bằng cách kết hợp những *components* cơ sở hiện có thông qua `object composition`. Tuy vậy, trường hợp lý tưởng luôn là trường hợp hiếm gặp: thông thường, số lượng các *components* sẵn có khá hạn chế để có thể đạt được mức tái sử dụng tối ưu, và việc sử dụng `Inheritance` lại đơn giản hơn trong việc tạo ra các *components* mới có thể phối hợp với những gì đã tồn tại.

Do đó, nhóm tác giả cũng suy ra rằng **`Inheritance` và `object composition` nên được sử dụng song song**. **Thứ nhất**, `interface inheritance` vẫn là nền tảng bắt buộc cho `Polymorphism` và cho chính `object composition`. **Thứ hai**, vì trong thực tiễn các *components* cơ sở hiếm khi tồn tại đủ sẵn, `class inheritance` khi này lại là một giải pháp đơn giản và dễ thực thi hơn so với việc cố gắng sinh đủ các *components* cơ sở cho mọi bài toán để áp dụng hoàn toàn `object composition`.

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

- <a id="ref-1"></a>**[1]** E. Gamma, R. Helm, R. Johnson, and J. Vlissides, *Design Patterns: Elements of Reusable Object-Oriented Software*, Addison-Wesley, 1994. ISBN: `0-201-63361-2`. *(Ch. 1, Sec. 1.1 p. 3; Sec. 1.6 pp. 15, 17–20.)*
- <a id="ref-2"></a>**[2]** S. Meyers, *Effective C++: 55 Specific Ways to Improve Your Programs and Designs*, 3rd ed., Addison-Wesley, 2005. ISBN: `0-321-33487-6`. *(Ch. 6, Item 32, p. 150; Item 38.)*
- <a id="ref-3"></a>**[3]** G. Meszaros, *xUnit Test Patterns: Refactoring Test Code*, Addison-Wesley Professional, 2007. ISBN-13: `978-0131495050`. *(Ch. 23, Test Double Patterns.)*
- <a id="ref-4"></a>**[4]** M. C. Feathers, *Working Effectively with Legacy Code*, Prentice Hall, 2004. ISBN-13: `978-0131177055`. *(Part I, Ch. 4, The Seam Model.)*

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
