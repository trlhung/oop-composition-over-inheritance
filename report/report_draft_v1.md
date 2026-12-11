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
- [Part 2 – Practical Examples](#part-2)
  - [2.1. Kịch bản 1: Game Character](#part-2-1)
  - [2.2. Kịch bản 2: File Storage](#part-2-2)
  - [2.3. Kịch bản 3: HCMC Public Transit Fare & Subsidy System](#part-2-3)
- [Part 3 – Design Problems and Refactoring](#part-3)
  - [3.1. Các vấn đề thiết kế thường gặp của Inheritance](#part-3-1)
  - [3.2. Nghiên cứu tình huống Refactoring: Fragile Base Class Problem (TransactionLedger)](#part-3-2)
- [Part 4 – Critical Thinking and Trade-offs](#part-4)
  - [4.1. Composition có luôn tốt hơn Inheritance không?](#part-4-1)
  - [4.2. Những nhược điểm của Composition](#part-4-2)
  - [4.3. Lạm dụng Composition có làm thiết kế phức tạp không cần thiết?](#part-4-3)
  - [4.4. Khi nào Inheritance là lựa chọn thiết kế phù hợp?](#part-4-4)
  - [4.5. Mối liên hệ giữa Composition với Strategy và Decorator](#part-4-5)
  - [4.6. Vai trò của Composition đối với OCP và DIP](#part-4-6)
- [Part 5 – Personal Conclusion](#part-5)
- [Tài liệu Tham khảo](#tai-lieu-tham-khao)
- [Phụ lục – Danh mục Thuật ngữ & Từ viết tắt (Glossary)](#glossary)
- [AI Use Statement](#ai-use-statement)

---

<a id="gioi-thieu"></a>
## Giới thiệu (Introduction)

Trong kỹ thuật lập trình hiện đại, lập trình hướng đối tượng — Object-Oriented Programming (OOP) — là một chuẩn mực cho kiến trúc hệ thống. Ở tầng thiết kế, *design patterns* là những mô hình tổ chức sự tương tác giữa các *objects* và các *classes* được tùy biến nhằm giải quyết một vấn đề thiết kế tổng quát có tính lặp lại trong một ngữ cảnh cụ thể:

> *"The design patterns in this book are descriptions of communicating objects and classes that are customized to solve a general design problem in a particular context."* — Gamma et al., Chapter 1, Section 1.1, p. 3 [[1]](#ref-1)

Các cơ chế nền tảng như `Inheritance` và `Composition` đóng vai trò cơ sở xây dựng nên các *design patterns* tổng quát cho hệ thống. Báo cáo này tập trung phân tích hai cơ chế nổi bật nhất của OOP là `Inheritance` và `Composition`, cùng các nguyên lý thiết kế kinh điển xoay quanh chúng. Các nguyên lý OOP và hệ thống ưu/nhược điểm phổ quát được tham khảo chủ yếu từ tài liệu *Design Patterns* của Gamma et al., do đó ngôn ngữ dùng cho mã nguồn minh họa trong báo cáo được lựa chọn là **C++**.

<!-- TODO: Bổ sung 1–2 câu nêu rõ phạm vi và cấu trúc 5 phần (Part 1 – Part 5) của báo cáo. -->

---

<a id="part-1"></a>
## Part 1 – Fundamental Concepts

Trong OOP, hai cơ chế nền tảng được sử dụng để hiện thực hóa các *design patterns* là `Inheritance` (gồm *class inheritance* và *interface inheritance*) và `Composition` (*object composition*). Trước khi đi sâu vào từng cơ chế, cần phân biệt hai cặp khái niệm cốt lõi sau (Bảng 1):

**Bảng 1.** Phân biệt các cặp khái niệm nền tảng giữa *Interface* và *Implementation* trong OOP [[1]](#ref-1).

| Cặp khái niệm | Thành phần thứ nhất | Thành phần thứ hai |
|---|---|---|
| **Type vs. Class** | **Type (`Interface`):** định nghĩa tập hợp các *operations* (hợp đồng giao tiếp) mà một đối tượng có thể đáp ứng. | **Class (`Implementation`):** định nghĩa cách đối tượng được cài đặt bên trong (*internal state* và phần *implementation* của các *operations*). |
| **Interface Inheritance vs. Class Inheritance** | **Interface Inheritance (`Subtyping`):** xác định *khi nào một đối tượng có thể được dùng thay thế cho đối tượng khác* (dựa trên việc chia sẻ chung *interface*, tạo nền tảng cho `Polymorphism`). | **Class Inheritance (`Implementation Inheritance`):** xác định *cách cài đặt của một lớp được xây dựng dựa trên cài đặt của lớp khác* (tái sử dụng mã nguồn và biểu diễn bên trong). |

*Lưu ý quan trọng:* Nhiều ngôn ngữ lập trình như C++ hay Java dùng chung một cú pháp kế thừa cho cả hai dạng trên nên rất dễ gây nhầm lẫn. Khi bàn về nguyên lý **"Composition over Inheritance"**, mục tiêu là hạn chế `class inheritance` (kế thừa cài đặt), chứ không phải loại bỏ `interface inheritance` — vốn rất cần thiết cho `Polymorphism` và cho chính `Composition`.

<a id="part-1-1"></a>
### 1.1. Inheritance

#### 1.1.1. Định nghĩa

Theo Gamma et al. [[1]](#ref-1), `Inheritance` gồm hai dạng là `class inheritance` và `interface inheritance`. Trong đó, **`class inheritance`** là phương thức định nghĩa các lớp mới (*subclasses*) từ những lớp đã tồn tại (*parent classes*): *subclass* kế thừa toàn bộ *data* và *operations* mà *parent class* định nghĩa, nhờ đó *object* được khởi tạo từ *subclass* sở hữu cả *data* và *operations* do bản thân *subclass* lẫn các *parent classes* của nó định nghĩa. Một cách tổng quát, `class inheritance` là cơ chế mở rộng chức năng của ứng dụng bằng cách tái sử dụng những chức năng sẵn có, cho phép định nghĩa các đối tượng mới một cách nhanh chóng. <!-- GoF Ch. 1, Sec. 1.6, pp. 15, 17 -->

Trong cây phân cấp kế thừa, cần phân biệt giữa **`abstract class`** và **`concrete class`**. `Abstract class` có chức năng chính là định nghĩa một *interface* chung cho các *subclasses*, trì hoãn (*defer*) một phần hoặc toàn bộ *implementation* của các *operations* xuống cho từng lớp con tự định nghĩa và không thể khởi tạo trực tiếp thành *object*. Ngược lại, `concrete class` là những lớp không phải `abstract class` — có phần cài đặt đầy đủ và có thể khởi tạo trực tiếp thành *object*.

#### 1.1.2. Những vấn đề `Inheritance` giải quyết

**Tái sử dụng mã nguồn (*Code reuse*):** `Inheritance` giúp tránh lặp lại mã nguồn (*code duplication*) giữa các lớp có chung *data* và *operations*, cho phép xây dựng lớp mới bằng cách chỉ viết phần khác biệt so với *parent class*.

**Định nghĩa họ đối tượng dùng chung *interface* và hỗ trợ `Polymorphism`:** Thông qua việc kế thừa cùng một `abstract class`, `Inheritance` cho phép định nghĩa một họ đối tượng có chung *interface*. Để dùng kế thừa đúng cách nhằm tạo `Subtype`, mọi lớp con phải giữ trọn *interface* của lớp cha — chỉ thêm (*add*) hoặc ghi đè (*override*), **không ẩn đi** (*not hide*) các *operations* của lớp cha — nhờ đó mọi lớp con đều đáp ứng được các *requests* của `abstract class` và thực sự là *subtype* thay thế được. Khi *client* chỉ thao tác qua *interface* của `abstract class`, hệ thống đạt hai lợi ích quan trọng: *client* không cần biết kiểu cụ thể (*specific types*) của đối tượng đang dùng miễn đối tượng tuân thủ đúng *interface* kỳ vọng, đồng thời không cần biết lớp cài đặt (*implementing classes*) bên dưới mà chỉ phụ thuộc vào `abstract class`. Từ đó, nhóm tác giả GoF rút ra nguyên lý thiết kế cốt lõi: ***"Program to an interface, not an implementation."*** [[1]](#ref-1) — giúp giảm mạnh *implementation dependencies* giữa các phân hệ và tạo nền tảng liên hệ trực tiếp tới Open/Closed Principle (OCP) và Dependency Inversion Principle (DIP) ở Part 4. <!-- GoF Ch. 1, Sec. 1.6, p. 18 -->

#### 1.1.3. Ưu điểm và Nhược điểm

Tổng hợp từ Gamma et al. [[1]](#ref-1), cơ chế `Inheritance` mang các ưu điểm và nhược điểm chính sau:

**Ưu điểm (*Advantages*):**

1. **Tái sử dụng và mở rộng nhanh (`class inheritance`):** nhờ được ngôn ngữ lập trình hỗ trợ trực tiếp, `class inheritance` được định nghĩa tĩnh tại *compile-time*, dễ dàng kế thừa *data*/*operations* và tùy biến thông qua `override`.
2. **Hỗ trợ `Polymorphism` (`interface inheritance`):** cho phép tạo họ đối tượng dùng chung *interface*, giúp *client* tương tác đồng nhất thông qua `abstract class` mà không cần thiết lập các cơ chế phân loại đối tượng thủ công.

**Nhược điểm (*Disadvantages*):**

1. **Phá vỡ `Encapsulation` (*white-box reuse*) và gây `Tight coupling`:** khái niệm *"white-box"* phản ánh việc thông qua `Inheritance`, các cơ chế được cài đặt trong *subclass* phụ thuộc vào chi tiết nội tại của *parent class*. Những thay đổi trong *parent class* dễ dẫn đến lỗi ở *subclass*, buộc *subclass* phải được rà soát và cập nhật mỗi khi *parent class* chỉnh sửa.
2. **Cố định tại *compile-time*:** quan hệ kế thừa và phần *implementation* được kế thừa bị khóa cứng từ lúc biên dịch, nên không thể thay đổi hành vi kế thừa của đối tượng một cách linh hoạt tại *runtime*. Khi đối tượng cần đổi hành vi trong quá trình chạy, `class inheritance` buộc phải tạo đối tượng mới từ lớp khác và sao chép lại trạng thái thay vì thay thế hành vi trực tiếp. <!-- GoF Ch. 1, Sec. 1.6, p. 19 -->
3. **Hạn chế tái sử dụng độc lập và dễ gây bùng nổ lớp con (`Subclass explosion`):** *subclass* buộc phải mang theo toàn bộ *data*, *operations* và các phụ thuộc từ *parent class*; nếu có phần cài đặt không phù hợp với ngữ cảnh mới thì rất khó tách *subclass* ra để tái sử dụng độc lập. Ngoài ra, khi đối tượng có nhiều chiều biến thiên độc lập nhưng lại dùng `Inheritance` để tổ hợp, số lượng *subclasses* sẽ tăng theo cấp số nhân (tích Descartes), làm cây phân cấp lớp phình to và khó bảo trì.

#### 1.1.4. Quan hệ `IS-A` (*IS-A Relationship*)

Theo Scott Meyers (*Effective C++*, Chapter 6, Item 32, p. 150) [[2]](#ref-2), **`IS-A` relationship** là mối liên hệ giữa *subclass* và *parent class* khi khai báo *subclass* thông qua `public inheritance`. Khi viết *subclass* `A` kế thừa công khai từ *parent class* `B`, ta đang khẳng định rằng mọi đối tượng kiểu `A` đều **là** (*"is-a"*) kiểu `B`, nhưng không có chiều ngược lại — tức `B` đại diện cho khái niệm tổng quát hơn, còn `A` đại diện cho khái niệm cụ thể hơn suy ra từ `B`.

**Ví dụ hợp lệ (`Student` `IS-A` `Person`):** Một `Student` chắc chắn là một `Person`; mọi đặc tính mà đối tượng `Person` có (*tên, tuổi, ngày sinh...*) thì `Student` đều có, đồng thời `Student` có thêm những đặc tính riêng (*mã học sinh, lớp...*) mà `Person` không có. Quan trọng hơn, mọi thao tác áp dụng được cho `Person` đều áp dụng được cho `Student`, còn chiều ngược lại thì không.

**Bẫy trực giác khi thiết kế `IS-A` (`Square` và `Rectangle`):** Một cách trực quan theo hình học, ta dễ nghĩ có thể định nghĩa lớp `Square` (hình vuông) là một *subclass* kế thừa công khai từ lớp `Rectangle` (hình chữ nhật), bởi mọi hình vuông đều là hình chữ nhật nhưng không phải hình chữ nhật nào cũng là hình vuông (Đoạn mã 1).

```cpp
class Rectangle { /* ... */ };
class Square : public Rectangle { /* ... */ };
```

*Đoạn mã 1: Thiết kế `Square` kế thừa `Rectangle` qua `public inheritance` dễ gây nhầm lẫn theo trực giác hình học [[2]](#ref-2).*

Tuy nhiên, trong OOP thiết kế này là **SAI** khi xét `Rectangle` là đối tượng **`mutable`** (có thể thay đổi trạng thái sau khi khởi tạo): với một `Rectangle`, ta có thể tùy ý thay đổi độc lập chiều dài và chiều rộng; nếu khai báo `Square` `IS-A` `Rectangle`, đối tượng `Square` cũng phải đáp ứng được điều đó. Trên thực tế, độ dài các cạnh của hình vuông phải luôn bằng nhau, nên không thể độc lập thay đổi riêng một cặp cạnh mà giữ nguyên cặp cạnh còn lại.

Như vậy, về bản chất, **`IS-A` relationship** trong OOP là **hợp đồng hành vi**: mọi điều đúng với *parent class* buộc phải đúng với *subclass*, do đó cần cẩn trọng và không thiết lập cây kế thừa `IS-A` chỉ dựa trên trực giác toán học hay ngôn ngữ đời thường.

<a id="part-1-2"></a>
### 1.2. Composition

#### 1.2.1. Định nghĩa

`Object composition` (gọi tắt là `Composition`) là một cơ chế thay thế cho `class inheritance` nhằm tái sử dụng mã nguồn, trong đó một chức năng mới phức tạp hơn được tạo thành bằng cách kết hợp nhiều đối tượng khác nhau [[1]](#ref-1). <!-- GoF Ch. 1, Sec. 1.6, p. 19 -->

Đối với `Composition`, các đối tượng được sử dụng làm thành phần cấu tạo bắt buộc phải có *well-defined interfaces* — tức *interface* của từng đối tượng phải được định nghĩa một cách chi tiết, chặt chẽ — và chúng chỉ tương tác với nhau thông qua các *interfaces* đó. Cách tái sử dụng mã nguồn này được gọi là *black-box reuse* (đối lập với *white-box reuse* của `Inheritance`), bởi không có bất kỳ chi tiết nội tại nào của các đối tượng thành phần (*component objects*) bị lộ ra hay có thể bị truy cập trực tiếp bởi đối tượng chứa, qua đó bảo toàn `Encapsulation`.

#### 1.2.2. Sự khác biệt so với `Inheritance`

So với `Inheritance`, `Composition` khác biệt trên ba phương diện cơ chế cốt lõi sau [[1]](#ref-1): <!-- GoF Ch. 1, Sec. 1.6, p. 19 -->

**Về cơ chế tái sử dụng:** *white-box reuse* của `class inheritance` phụ thuộc vào chi tiết cài đặt bên trong của *parent class*, trong khi *black-box reuse* của `Composition` chỉ phụ thuộc vào bản thân *interface* — hai cách tiếp cận này đối lập nhau.

**Về thời điểm ràng buộc (*Binding time*):** `Inheritance` được cố định tĩnh tại *compile-time*, trong khi `Composition` có thể thay đổi thành phần một cách linh hoạt xuyên suốt *run-time* (định nghĩa động), miễn là đối tượng mới tuân thủ cùng *interface*. Chẳng hạn, xét một đối tượng `Hero` có hai phương thức tấn công là `Sword` và `Bow`: nếu thiết kế bằng `Inheritance`, hệ thống sẽ hình thành hai nhánh cây kế thừa độc lập là `Hero` → `SwordHero` và `Hero` → `BowHero`; khi người chơi muốn đổi phương thức tấn công lúc đang chạy, chương trình buộc phải tạo đối tượng mới thuộc lớp tấn công tương ứng, sao chép trạng thái hiện tại rồi xóa bỏ đối tượng cũ một cách gượng gạo. Ngược lại, với `object composition`, `Hero` chứa một thành phần `Attack` thông qua một *interface* chung; miễn là cả `Sword` và `Bow` cùng hiện thực (*implement*) *interface* này, việc đổi phương thức tấn công trong lúc chạy chỉ đơn giản là thay thế đối tượng `Attack`, giữ nguyên thể hiện `Hero` hiện có.

**Về tác động lên kiến trúc hệ thống:** Khác với `Inheritance` dễ dẫn đến cây phân cấp lớp sâu và phình to, `Composition` giữ cho các lớp nhỏ gọn, tập trung vào một nhiệm vụ (*focused on one task*) và được đóng gói tốt (*encapsulated*), từ đó dễ quản lý hơn. Đổi lại, số lượng đối tượng tại *run-time* tăng lên và hành vi của hệ thống phụ thuộc nhiều vào sự tương tác giữa các đối tượng thay vì được định nghĩa tĩnh trong từng lớp.

#### 1.2.3. Quan hệ `HAS-A` (*HAS-A Relationship*)

Theo Scott Meyers (*Effective C++*, Chapter 6, Item 38) [[2]](#ref-2), xét về mối quan hệ giữa các kiểu dữ liệu, `Composition` hình thành khi đối tượng thuộc kiểu này chứa đối tượng thuộc kiểu khác (Đoạn mã 2).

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

Trong ví dụ trên, đối tượng `Person` được tạo thành từ `std::string`, một đối tượng `Address` và hai đối tượng `PhoneNumber`. Ta có thể phát biểu rằng *"một `Person` có (`has-a`) `name`, `address`, `voiceNumber` và `faxNumber`"* — đây chính là quan hệ `HAS-A` giữa các đối tượng trong cơ chế `Composition`.

*Lưu ý:* Nếu `IS-A` là ngữ nghĩa thiết kế của `public inheritance`, thì `Composition` mang hai ngữ nghĩa khác nhau: `has-a` (như đã trình bày ở trên) và `is-implemented-in-terms-of` (được diễn giải chi tiết ở mục 1.2.4).

#### 1.2.4. Cách `Composition` hỗ trợ tái sử dụng mã nguồn

`Composition` hỗ trợ tái sử dụng mã nguồn thông qua hai cơ chế chính là `Delegation` và `is-implemented-in-terms-of`.

**`Delegation` — tái sử dụng hành vi linh hoạt tại *run-time*:** `Composition` sở hữu cơ chế `Delegation`, đóng vai trò tương tự việc *subclass* chuyển giao *requests* cho *parent class* trong `Inheritance` [[1]](#ref-1). Với `Delegation`, có hai đối tượng tham gia xử lý một *request*: *receiver* (đối tượng nhận) tiếp nhận *request* và ủy quyền phần xử lý cho đối tượng thành phần đóng vai trò *delegate* (đối tượng đại diện), thay vì tự cài đặt lại hoặc kế thừa thông qua một `concrete class`. Ngoài ra, nếu *request* đòi hỏi ngữ cảnh của đối tượng hiện tại, *receiver* có thể truyền tham chiếu hoặc con trỏ tới chính nó (tương tự con trỏ `this`) khi ủy thác lời gọi xuống *delegate*. <!-- GoF Ch. 1, Sec. 1.6, p. 20 -->

*Ví dụ minh họa (`Window` và `Rectangle`):* Theo Gamma et al., để xây dựng một đối tượng cửa sổ hình chữ nhật, thay vì định nghĩa lớp `Window` làm *subclass* của lớp `Rectangle`, lớp `Window` có thể tái sử dụng các hành vi của `Rectangle` bằng cách lưu giữ một thể hiện (*instance*) `Rectangle` làm biến thành viên của chính nó và ủy quyền lời gọi các hành vi liên quan cho đối tượng đó. Lợi ích chính của cách tiếp cận này là khả năng phối hợp các hành vi khác nhau tại *run-time* và linh hoạt thay đổi cách điều phối chúng: ví dụ, cửa sổ có thể chuyển thành hình tròn chỉ bằng cách đổi đối tượng `Rectangle` mà `Window` đang giữ thành `Circle` (giả định cả `Rectangle` và `Circle` cùng hiện thực một *interface* / `abstract class` chung, và `Window` giữ thành phần thông qua con trỏ hoặc tham chiếu tới *interface* đó).

*Đánh đổi:* Tương tự các kỹ thuật tăng tính linh hoạt khác dựa trên `object composition`, một phần mềm được tham số hóa càng sâu thì càng phức tạp trong việc đọc hiểu và truy vết luồng thực thi. Tuy vậy, `Delegation` vẫn là một cơ chế hữu dụng khi mức độ phức tạp hóa phát sinh là xứng đáng để đổi lấy sự tiện lợi mang lại, và việc đánh giá điều này phụ thuộc vào ngữ cảnh của từng bài toán cụ thể.

**`is-implemented-in-terms-of` — tái sử dụng có chọn lọc ở tầng cài đặt:** Ở *implementation domain*, theo Scott Meyers [[2]](#ref-2), `Composition` còn mang ngữ nghĩa `is-implemented-in-terms-of`, tức một lớp chứa đối tượng của lớp khác làm thành phần `private` để tận dụng phần cài đặt sẵn có.

*Ví dụ minh họa (`Set<T>` cài đặt dựa trên `std::list<T>`):* Để cài đặt lớp `Set` dựa trên `std::list` của C++, ta không thể sử dụng `public inheritance` vì `Set` và `std::list` vi phạm quan hệ `IS-A`: `std::list` cho phép các phần tử trùng lặp trong khi một đối tượng `Set` chỉ chứa các phần tử độc nhất. Thay vào đó, ta cài đặt lớp `Set` giữ một `std::list` bên trong ở phạm vi `private` và chỉ gọi lại các thao tác cần thiết của `std::list`, qua đó giúp giữ cho *interface* công khai được sạch sẽ (Đoạn mã 3).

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

*Đánh đổi:* Nhược điểm của phương pháp này là lập trình viên phải viết các hàm chuyển tiếp tường minh thay vì được tự động thừa hưởng các phương thức như khi dùng `Inheritance`.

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

Nhằm đơn giản hóa và tập trung vào các vấn đề trọng tâm của OOP, các kịch bản dưới đây bỏ qua các vấn đề của các hệ thống ngoại vi như I/O, UI hoặc tương tự.

<a id="part-2-1"></a>
### 2.1. Kịch bản 1: Game Character (Lĩnh vực Phát triển Game)

#### 2.1.1. Bối cảnh

Lập trình và phát triển game là một trong những lĩnh vực mà OOP được ứng dụng rõ rệt nhất. Mỗi nhân vật trong game đều là một đối tượng cần có nhiều nhóm hành vi khác nhau (di chuyển, tấn công, phòng thủ…), đồng thời các hành vi này phải có nhiều biến thể thay đổi được thông qua tương tác qua lại với các đối tượng độc lập khác.

Giả sử nhân vật có 3 kiểu di chuyển, 2 kiểu tấn công và 2 kiểu phòng thủ.

#### 2.1.2. Thiết kế theo hướng `Inheritance` và các hạn chế

Thiết kế theo hướng `Inheritance-based`, ta thu được cây kế thừa như minh họa trong Hình 1.

```mermaid
---
config:
  layout: elk
---
classDiagram
    class Character {
        <<abstract>>
        +move()*
        +attack()*
        +defend()*
    }

    class WalkCharacter {
        +move()
    }
    class SprintCharacter {
        +move()
    }
    class DashCharacter {
        +move()
    }

    Character <|-- WalkCharacter
    Character <|-- SprintCharacter
    Character <|-- DashCharacter

    class WalkMeleeCharacter {
        +attack()
    }
    class WalkRangeCharacter {
        +attack()
    }

    WalkCharacter <|-- WalkMeleeCharacter
    WalkCharacter <|-- WalkRangeCharacter

    class WalkMeleeShieldCharacter {
        +defend()
    }
    class WalkMeleeMagicShieldCharacter {
        +defend()
    }
    class WalkRangeShieldCharacter {
        +defend()
    }
    class WalkRangeMagicShieldCharacter {
        +defend()
    }

    WalkMeleeCharacter <|-- WalkMeleeShieldCharacter
    WalkMeleeCharacter <|-- WalkMeleeMagicShieldCharacter
    WalkRangeCharacter <|-- WalkRangeShieldCharacter
    WalkRangeCharacter <|-- WalkRangeMagicShieldCharacter

    class SprintSubtree["... 4 leaf classes: Sprint + Melee/Range + Shield/MagicShield"]
    class DashSubtree["... 4 leaf classes: Dash + Melee/Range + Shield/MagicShield"]

    SprintCharacter <|-- SprintSubtree
    DashCharacter <|-- DashSubtree
```

*Hình 1. Sơ đồ lớp thiết kế `Game Character` theo hướng `Inheritance` với 12 lớp lá ở tầng đáy.*

Theo tích Descartes, tổng cộng ta thu được 12 lớp con cho tổ hợp các biến thể của 3 hành vi cơ bản của nhân vật. Giả sử nhân vật được mở rộng lên thêm một số hành vi với nhiều biến thể khác nhau của mỗi hành vi, vẫn theo nguyên lý kế thừa đó, ta dễ dàng khẳng định được cây kế thừa sẽ bùng nổ tầng đáy.

Một cách trực quan ở tầng thiết kế, cây kế thừa như trên vô cùng kém tối ưu với nhiều lớp con khác nhánh sử dụng những cơ chế trùng lặp nhau. Ngoài ra, khi nhân vật xuất hiện thêm nhiều hành vi khác, nhằm tránh lặp code và sự bùng nổ lớp con của cây kế thừa đơn, ta thường dễ có xu hướng chuyển sang `multiple inheritance` gây phức tạp cho tổng thể mã nguồn và mọi thao tác mở rộng, cập nhật đều ngày càng trở nên khó khăn.

Đồng thời, như đã trình bày bên trên về vấn đề cố định tĩnh tại *compile-time*, khi nhân vật thay đổi hành vi, một loạt các thao tác tạo mới, gán, xóa bỏ xảy ra sẽ khiến tổng thể chương trình vận hành chậm, tốn tài nguyên phần cứng cho những thao tác mang tính chắp vá không cần thiết. Nghiêm trọng hơn, mọi đối tượng khác đang chạy trong chương trình giữ con trỏ hoặc tham chiếu tới nhân vật hiện tại (camera, UI, địch…) đều bị hỏng tham chiếu hoặc phải có thêm một cơ chế cập nhật đồng loạt, càng làm tăng sự phức tạp và tốn kém.

#### 2.1.3. Thiết kế thay thế theo hướng `Composition` và so sánh

Một hướng thiết kế thay thế là ta thiết lập một lớp `Character` giữ các con trỏ mang kiểu của các `abstract class` đóng vai trò là *interface* đại diện cho từng hành vi tổng quát (`IMoveBehavior`, `IAttackBehavior`, `IDefenseBehavior`), trỏ tới các *concrete object* được khởi tạo từ các *concrete subclass* cài đặt hành vi cụ thể tương ứng như sơ đồ minh họa trong Hình 2.

```mermaid
---
config:
  layout: elk
---
classDiagram
    class Character {
        -moveBehavior : unique_ptr~IMoveBehavior~
        -attackBehavior : unique_ptr~IAttackBehavior~
        -defenseBehavior : unique_ptr~IDefenseBehavior~
        +move()
        +attack()
        +defend()
        +setMoveBehavior(move : unique_ptr~IMoveBehavior~)
        +setAttackBehavior(attack : unique_ptr~IAttackBehavior~)
        +setDefenseBehavior(defense : unique_ptr~IDefenseBehavior~)
    }

    class IMoveBehavior {
        <<interface>>
        +move()*
    }
    class IAttackBehavior {
        <<interface>>
        +attack()*
    }
    class IDefenseBehavior {
        <<interface>>
        +defend()*
    }

    Character *-- IMoveBehavior : delegates
    Character *-- IAttackBehavior : delegates
    Character *-- IDefenseBehavior : delegates

    class Walk {
        +move()
    }
    class Sprint {
        +move()
    }
    class Dash {
        +move()
    }

    IMoveBehavior <|.. Walk
    IMoveBehavior <|.. Sprint
    IMoveBehavior <|.. Dash

    class Melee {
        +attack()
    }
    class Range {
        +attack()
    }

    IAttackBehavior <|.. Melee
    IAttackBehavior <|.. Range

    class Shield {
        +defend()
    }
    class MagicShield {
        +defend()
    }

    IDefenseBehavior <|.. Shield
    IDefenseBehavior <|.. MagicShield
```

*Hình 2. Sơ đồ lớp thiết kế `Game Character` theo hướng `Composition` thông qua `Delegation` và các `interface` hành vi.*

Hướng thiết kế này dễ thấy đã giúp sơ đồ kiến trúc trở nên gọn gàng hơn rất nhiều so với `Inheritance-based`, đồng thời giải quyết các nhược điểm đã nêu trên cũng như mở ra nhiều lợi ích về luồng thực thi và cách mở rộng về sau.

Trở lại tình huống nhân vật cần thay đổi hành vi trong lúc trò chơi đang diễn ra, thông qua các *interface* là các `abstract class`, `Character` được tách biệt khỏi các cài đặt về hành vi cụ thể của mỗi trạng thái; khi được gọi `move()`, `attack()`, `defend()`, `Character` chỉ cần ủy quyền (`Delegation`) lời gọi xuống *concrete object* đang được giữ. Việc chuyển đổi trạng thái cũng diễn ra đơn giản là thay đổi *concrete object* cụ thể bên dưới, tránh một loạt các thao tác cứng nhắc không phù hợp và đảm bảo liên hệ giữa `Character` và các đối tượng khác hiện đang vận hành trong chương trình được bảo toàn.

Mặc dù gọi là `Composition-based design`, song sự tồn tại của cơ chế kế thừa (mà cụ thể là `interface inheritance`) trong thiết kế này là cần thiết như đã trình bày trong nội dung của Part 1. Bảng 3 tổng hợp so sánh hai thiết kế cho kịch bản `Game Character`.

**Bảng 3.** So sánh thiết kế `Inheritance-based` và `Composition-based` cho kịch bản `Game Character`.

| Tiêu chí | `Inheritance-based` | `Composition-based` |
|---|---|---|
| **Mức độ mở rộng của cấu trúc lớp khi thêm 1 biến thể hành vi mới** | Tăng theo tích Descartes (ví dụ: thêm 1 kiểu di chuyển kéo theo $2 \times 2 = 4$ lớp lá mới, từ 12 lên 16 lớp lá). | Tăng theo tổng (ví dụ: thêm 1 kiểu di chuyển chỉ cần thêm đúng 1 *concrete class* mới, từ 7 lên 8 lớp hành vi). |
| **Trade-off** | • Bùng nổ số lớp con ở tầng đáy và lặp cơ chế giữa các nhánh khác nhau.<br>• Dễ bị đẩy sang `multiple inheritance` làm phức tạp mã nguồn.<br>• Cố định tại *compile-time*: đổi hành vi lúc chạy tốn tài nguyên và làm hỏng tham chiếu từ các đối tượng khác (camera, UI, địch…). | • Buộc phải viết thêm các *interface*, hàm chuyển tiếp, hàm setter.<br>• Cần quản lý vòng đời con trỏ chặt chẽ.<br>• Hành vi thực tế chỉ xác định trong lúc *run-time* gây khó truy vết tĩnh. |

Trong thực tiễn, đặc thù một chương trình game hiện đại thường cần tổ hợp nhiều chiều và thay đổi hành vi liên tục mà vẫn giữ danh tính của mỗi đối tượng, do đó `Composition-based design` có ưu thế vượt trội. Tuy nhiên, trong ngữ cảnh một mini-game đơn giản kiểu xếp gạch hay sudoku, các đối tượng thường không cần thay đổi hành vi liên tục và cây kế thừa tương đối nông thì các nhược điểm của `Inheritance-based design` là có thể chấp nhận được so với khả năng triển khai tiện lợi của nó.

---

<a id="part-2-2"></a>
### 2.2. Kịch bản 2: File Storage (Lĩnh vực Hạ tầng và Lưu trữ Dữ liệu)

#### 2.2.1. Bối cảnh

Xét một ứng dụng quản lý tài liệu cần lưu, đọc, xử lý file qua nhiều hạ tầng khác nhau như `local`, `cloud` và `database`. Để có thể mở rộng thêm các chức năng khác như nén dữ liệu, mã hóa hay chuyển đổi hạ tầng lưu trữ, hoặc dễ dàng kiểm thử độc lập mà không cần phụ thuộc vào ổ đĩa cứng hay mạng thật, kiến trúc hệ thống ban đầu cần được xây dựng chặt chẽ.

Trong hệ thống, ta thành lập tầng nghiệp vụ có class `DocumentManager` thực hiện tiếp nhận và xử lý nghiệp vụ lưu hoặc tải lên của ứng dụng; tầng lưu trữ được chia thành 3 hạ tầng lần lượt là các class `LocalStorage`, `CloudStorage` và `DatabaseStorage` đảm nhận thao tác đọc/ghi thực tế. Ta muốn mở rộng hệ thống bằng cách tổ chức thêm các nghiệp vụ nén, mã hóa có thể được sử dụng riêng lẻ hoặc kết hợp.

#### 2.2.2. Thiết kế theo hướng `Inheritance` và các hạn chế

Xét class `FileStorage` là *parent class*: vì hệ thống có 3 hạ tầng lưu trữ là `Local`, `Cloud` và `Database`, theo định hướng `Inheritance-based`, ta phân cấp 3 *subclass* kế thừa là `LocalStorage`, `CloudStorage` và `DatabaseStorage`. Mỗi *subclass* này cùng sở hữu những nghiệp vụ xử lý chung là `save` và `load` thông qua khai báo *pure virtual function* trong *parent class*.

Vì 3 nghiệp vụ mới là nén (`Compressed`), mã hóa (`Encrypted`) và mã hóa nén (`EncryptedCompressed`) không phải các *pure virtual functions* của *parent class* như `save()` và `load()`, ta phải viết các *subclasses* riêng lẻ cho từng class hạ tầng lưu trữ như minh họa trong Hình 3. Ngoài ra, việc đưa 3 nghiệp vụ mới lên làm hàm thuần ảo như `save()` hay `load()` trong *parent class* sẽ làm phình to `FileStorage`, ép các *subclasses* bên dưới phải mang hành vi thừa và mỗi lần sửa `FileStorage` sẽ buộc phải sửa luôn cả những *subclasses* tương ứng.

```mermaid
---
config:
  layout: elk
---
classDiagram
    class FileStorage {
        <<abstract>>
        +save(id, data)*
        +load(id)*
    }

    class LocalStorage {
        +save(id, data)
        +load(id)
    }
    class CloudStorage {
        +save(id, data)
        +load(id)
    }
    class DatabaseStorage {
        +save(id, data)
        +load(id)
    }

    FileStorage <|-- LocalStorage
    FileStorage <|-- CloudStorage
    FileStorage <|-- DatabaseStorage

    class CompressedCloudStorage {
        +save(id, data)
        +load(id)
    }
    class EncryptedCloudStorage {
        +save(id, data)
        +load(id)
    }
    class EncryptedCompressedCloudStorage {
        +save(id, data)
        +load(id)
    }

    CloudStorage <|-- CompressedCloudStorage
    CloudStorage <|-- EncryptedCloudStorage
    CloudStorage <|-- EncryptedCompressedCloudStorage

    class LocalSubtree["... 3 variants: Compressed, Encrypted, EncryptedCompressed"]
    class DatabaseSubtree["... 3 variants: Compressed, Encrypted, EncryptedCompressed"]

    LocalStorage <|-- LocalSubtree
    DatabaseStorage <|-- DatabaseSubtree

    class DocumentManager {
        +saveDocument(id, data)
        +loadDocument(id)
    }

    EncryptedCompressedCloudStorage <|-- DocumentManager
```

*Hình 3. Sơ đồ lớp thiết kế `File Storage` theo hướng `Inheritance` gây bùng nổ biến thể và gắn cứng `DocumentManager` vào một nhánh cụ thể.*

Có thể thấy, với mỗi nghiệp vụ cụ thể được sử dụng chung giữa các hạ tầng cần thêm vào, ta sẽ buộc phải tạo ra đủ số *subclass* tương ứng. Việc này khiến cho số lượng class về sau sẽ bùng nổ rất nhanh, đặc biệt là khi muốn bổ sung thêm những nghiệp vụ nhỏ hơn, phụ thuộc sâu hơn nữa trong cây kế thừa. Thêm nữa, vì kế thừa đơn như sơ đồ trên không thể chia sẻ đồng đẳng, giả sử logic thuật toán mã hóa có thay đổi, ta buộc phải sửa rải rác tại nhiều *subclasses*.

Ngoài ra, `DocumentManager` — với vai trò là nơi tiếp nhận yêu cầu nghiệp vụ từ *client* — là một *subclass* riêng lẻ, nên nó chỉ có thể được kế thừa tại tầng cuối cùng từ một trong các nhánh của cây. Vì lý do đó, `DocumentManager` hoàn toàn không cung cấp khả năng thực thi nghiệp vụ trên những nhánh hạ tầng còn lại; trong trường hợp ta muốn đổi hạ tầng, ta buộc phải sửa lại khai báo kế thừa của `DocumentManager` và biên dịch lại. Hơn nữa, về bản chất, nghiệp vụ quản lý file không "là" (`IS-A`) một kho lưu trữ đám mây, nên sơ đồ trên hoàn toàn sai về quan hệ `IS-A`. Về tác vụ *Testing*, `DocumentManager` do bị khóa cứng với `EncryptedCompressedCloudStorage` tại *compile-time* nên ta không thể thay bằng `FakeStorage` hay `MockStorage` để chạy *unit test* độc lập mà không chạm vào mạng hay *Cloud* thật.

#### 2.2.3. Thiết kế thay thế theo hướng `Composition` và so sánh

Hình 4 trình bày sơ đồ kiến trúc thay thế cho kịch bản `File Storage` theo hướng `Composition`.

```mermaid
---
config:
  layout: elk
---
classDiagram
    class DocumentManager {
        -storage : unique_ptr~IStorage~
        +DocumentManager(storage : unique_ptr~IStorage~)
        +saveDocument(id, data)
        +loadDocument(id)
        +setStorage(storage : unique_ptr~IStorage~)
    }

    class IStorage {
        <<interface>>
        +save(id, data)*
        +load(id)*
    }

    DocumentManager *-- IStorage : delegates

    class LocalStorage {
        +save(id, data)
        +load(id)
    }
    class CloudStorage {
        +save(id, data)
        +load(id)
    }
    class DatabaseStorage {
        +save(id, data)
        +load(id)
    }
    class InMemoryFakeStorage {
        <<Test Double>>
        +save(id, data)
        +load(id)
    }

    IStorage <|.. LocalStorage
    IStorage <|.. CloudStorage
    IStorage <|.. DatabaseStorage
    IStorage <|.. InMemoryFakeStorage

    class StorageDecorator {
        <<abstract>>
        #wrapped : unique_ptr~IStorage~
        +save(id, data)
        +load(id)
    }

    IStorage <|.. StorageDecorator
    StorageDecorator *-- IStorage : wraps

    class CompressionStorage {
        +save(id, data)
        +load(id)
    }
    class EncryptionStorage {
        +save(id, data)
        +load(id)
    }

    StorageDecorator <|-- CompressionStorage
    StorageDecorator <|-- EncryptionStorage
```

*Hình 4. Sơ đồ lớp thiết kế `File Storage` theo hướng `Composition` kết hợp lớp bọc `StorageDecorator` và `Test Double`.*

Về mặt kiến trúc, thiết kế `Composition-based` bên trên đã thay đổi khá nhiều so với bản `Inheritance-based` với 5 class mới xuất hiện là `IStorage`, `InMemoryFakeStorage`, `StorageDecorator` và 2 *subclass* của nó là `CompressionStorage` và `EncryptionStorage`. Mặc dù vậy, tổng thể sơ đồ kiến trúc giờ đây lại gọn gàng và trực quan hơn đáng kể.

`DocumentManager` giờ đây không còn vi phạm quan hệ `IS-A` nữa khi mà giao diện duy nhất mà nó tương tác trực tiếp là `IStorage` — một `abstract class` có vai trò là *interface* được khai báo 2 hàm thuần ảo là `save()` và `load()` phục vụ đúng luồng nghiệp vụ tổng quát của hệ thống. Theo thiết kế đó, `DocumentManager` giữ con trỏ kiểu `IStorage` nhận từ bên ngoài thông qua *constructor* hoặc hàm `setStorage()`; tại *run-time*, con trỏ đó trỏ tới một trong các *concrete objects* và ủy quyền lời gọi mà `DocumentManager` tiếp nhận từ *client* qua cơ chế `Polymorphism`.

Nhờ đó, ta có thể đổi qua lại giữa 3 hạ tầng lưu trữ mà không cần sửa mã nguồn của `DocumentManager`; đồng thời cũng tạo ra một `Object Seam` sạch để truyền `InMemoryFakeStorage` với vai trò là `Test Double` phục vụ cho tác vụ kiểm thử độc lập với hệ thống thực [[3]](#ref-3), [[4]](#ref-4).

Có một điểm khác biệt đáng chú ý so với kịch bản trước là cơ chế bọc xếp chồng tạo nên `StorageDecorator`. Đây là một `abstract class` vừa kế thừa *interface* `IStorage` vừa giữ con trỏ `#wrapped` kiểu `IStorage` để 2 *subclasses* của nó có thể bọc bất kỳ hạ tầng nào hoặc bọc lồng nhau. Ví dụ, với luồng chạy `DocumentManager` → `CompressionStorage` → `EncryptionStorage` → `CloudStorage`, lệnh `save()` xử lý từ ngoài vào trong (nén → mã hóa → lưu lên *Cloud*) và `load()` sẽ xử lý ngược lại (tải → giải mã → giải nén). Nhờ cơ chế đó, logic nén hoặc mã hóa chỉ cần cài đặt đúng một lần thay vì phải lặp lại trên 3 nhánh hạ tầng riêng biệt. Bảng 4 đối chiếu các chỉ số giữa hai thiết kế cho kịch bản `File Storage`.

**Bảng 4.** So sánh thiết kế `Inheritance-based` và `Composition-based` cho kịch bản `File Storage`.

| Tiêu chí | `Inheritance-based` | `Composition-based` |
|---|---|---|
| **Số lớp và Tái sử dụng mã** | 12 lớp trùng lặp logic nén/mã hóa trên 3 nhánh. | Chỉ gồm 5 lớp cài đặt độc lập (3 hạ tầng, 2 lớp bọc). |
| **Đổi hạ tầng và Kiểm thử** | • Khóa cứng tại *compile-time*.<br>• Sai quan hệ `IS-A`.<br>• Không cô lập được *Test*. | • Khả năng đổi hạ tầng an toàn.<br>• Chèn `Test Double` cho tác vụ kiểm thử độc lập với hệ thống thực. |
| **Trade-off** | • Bùng nổ số lớp con ở tầng đáy và lặp cơ chế giữa các nhánh khác nhau.<br>• *Tight coupling*.<br>• Sai quan hệ `IS-A`. | • Chuỗi bọc dài dòng.<br>• Số đối tượng tăng thêm khi chạy.<br>• *Call stack* sâu hơn, khó *debug* khi xếp sai thứ tự xử lý.<br>• Khó truy vết tĩnh trên *codebase*. |

Đối với hệ thống nhiều hạ tầng, nhiều bước xử lý tùy chọn và cần có *unit test* tự động, ta thấy rằng các ưu thế mà `Composition-based design` mang lại vượt trội hoàn toàn kiến trúc `Inheritance-based`. Tuy vậy, nếu chương trình chỉ đóng vai trò như một bộ công cụ nhỏ lưu file cục bộ cố định, không cần nén/mã hóa hay thay đổi hạ tầng phức tạp, việc sử dụng trực tiếp một lớp lưu trữ cụ thể (hoặc cây kế thừa nông đơn giản) thay vì dựng thêm `IStorage` và chuỗi `StorageDecorator` lại tiết kiệm chi phí công sức, triển khai nhanh và dễ dàng hơn đáng kể.

Như vậy, một lần nữa ta thấy rằng mỗi nguyên lý thiết kế đều có mặt ưu và nhược riêng, và điều quan trọng là làm sao ta có thể phối hợp linh hoạt những nguyên lý đó cho từng bối cảnh cụ thể để tối đa hóa ưu điểm trong khi hạn chế được những nhược điểm của mỗi nguyên lý.

---

<a id="part-2-3"></a>
### 2.3. Kịch bản 3: HCMC Public Transit Fare & Subsidy System (Lĩnh vực Giao thông Công cộng — Kịch bản tự xây dựng)

#### 2.3.1. Bối cảnh và giả định phạm vi

Hiện nay Thành phố Hồ Chí Minh đang đẩy mạnh các chính sách khuyến khích công dân sử dụng phương tiện giao thông công cộng, đơn cử nổi bật là chính sách trợ giá vé xe buýt và tàu điện nội thành (MRT). Kịch bản này xét riêng cụ thể nghiệp vụ tính toán chi phí doanh nghiệp vận hành dịch vụ giao thông công cộng thu của người dân sử dụng dịch vụ và khoản phí quyết toán mà thành phố cần trả cho doanh nghiệp theo chính sách trợ giá. Trên thực tế các chính sách này có nhiều thành phần phức tạp khó có thể được triển khai hết trong phạm vi bài báo cáo, do đó kịch bản dựa trên các giả định phạm vi sau:

**Giả định 1 — Phân nhóm công dân:** Công dân thành phố khi sử dụng xe buýt hoặc MRT được chia thành 3 mức ưu tiên gồm nhóm `(i)` người già, trẻ em dưới 11 tuổi và đối tượng ưu tiên (người có công, người khuyết tật…), nhóm `(ii)` Học sinh - Sinh viên, và nhóm `(iii)` Người trưởng thành.

**Giả định 2 — Chính sách trợ giá theo loại hình:** Chính sách trợ giá được phân biệt với từng loại hình vận tải như sau:
- **Đối với xe buýt:** hành khách đi xe buýt được miễn phí hoàn toàn (0 đồng), còn biểu giá thành phố quyết toán cho doanh nghiệp theo từng mức ưu tiên lần lượt là 0, 3, 7 (nghìn đồng) không phụ thuộc độ dài chặng di chuyển tương ứng thứ tự liệt kê bên trên (nhóm `(i)` được doanh nghiệp miễn hoàn toàn nên mức quyết toán bằng 0). Quyết toán cuối cùng là tổng số lượt di chuyển của mỗi nhóm nhân cho biểu giá.
- **Đối với MRT:** thành phố trợ giá cho công dân theo phần trăm trên cước phí di chuyển, lần lượt là nhóm ưu tiên `(i)` hưởng chính sách trợ giá 100%, nhóm ưu tiên `(ii)` hưởng 50% và nhóm `(iii)` không được trợ giá.

**Giả định 3 — Xác thực và cước phí chặng:** Cơ chế xác thực công dân và tính cước phí theo chặng cho MRT là có sẵn và đáng tin cậy.

*Mã nguồn C++ minh họa:* lưu trữ tại [GitHub — src/](https://github.com/trlhung/oop-composition-over-inheritance/tree/main/src) (`src/part2_transit/inheritance/` và `src/part2_transit/composition/`).

#### 2.3.2. Thiết kế theo hướng `Inheritance` và các hạn chế

Xét thiết kế theo hướng `Inheritance-based`, vì bài toán hiện có 2 loại phương tiện công cộng nhưng để thuận tiện cho việc quyết toán của thành phố, ta gom nhóm cả `BusTrip` và `MrtTrip` vào dưới một gốc chung là `TransitTrip`, tận dụng cơ chế `Polymorphism` của `Inheritance` (Hình 5).

```mermaid
---
config:
  layout: elk
---
classDiagram
    class TransitTrip {
        <<abstract>>
        +calculatePassengerFare()* double
        +calculateCitySubsidy()* double
    }

    class BusTrip {
        <<abstract>>
        +calculatePassengerFare() double
    }
    class MrtTrip {
        <<abstract>>
        #fromStation : int
        #toStation : int
        #baseRouteFare : double
        +MrtTrip(from, to, baseRouteFare)
        +estimateRouteFare() double
    }

    TransitTrip <|-- BusTrip
    TransitTrip <|-- MrtTrip

    class BusPriorityTrip {
        +calculateCitySubsidy() double
    }
    class BusStudentTrip {
        +calculateCitySubsidy() double
    }
    class BusAdultTrip {
        +calculateCitySubsidy() double
    }

    BusTrip <|-- BusPriorityTrip
    BusTrip <|-- BusStudentTrip
    BusTrip <|-- BusAdultTrip

    class MrtPriorityTrip {
        +calculatePassengerFare() double
        +calculateCitySubsidy() double
    }
    class MrtStudentTrip {
        +calculatePassengerFare() double
        +calculateCitySubsidy() double
    }
    class MrtAdultTrip {
        +calculatePassengerFare() double
        +calculateCitySubsidy() double
    }

    MrtTrip <|-- MrtPriorityTrip
    MrtTrip <|-- MrtStudentTrip
    MrtTrip <|-- MrtAdultTrip
```

*Hình 5. Sơ đồ lớp thiết kế `HCMC Public Transit` theo hướng `Inheritance` với 6 concrete subclasses ở tầng đáy.*

Với mỗi loại phương tiện, khoản phí mà người sử dụng phải đóng và phí trợ giá mà thành phố cần quyết toán cho doanh nghiệp phụ thuộc vào xếp loại ưu tiên của công dân đó. Do đó, mỗi cặp (loại phương tiện, nhóm công dân) phải tạo thành một *concrete subclass* riêng biệt chứa cả hai nghiệp vụ trên (tổng cộng $2 \times 3 = 6$ *concrete subclasses* ở tầng đáy). Từ cách thiết kế đó, số lượng lớp con ở tầng đáy bùng nổ theo tích Descartes.

Vì chính sách trợ giá và cách thức phân nhóm công dân đã bị khóa cứng tại *compile-time*, giả sử thành phố có bất kỳ thay đổi nào về chính sách so với hiện tại, việc cập nhật hệ thống là phức tạp và tốn kém (*sửa cài đặt chi tiết của nghiệp vụ rải rác, nguy cơ cập nhật không đồng bộ…*); đồng thời, khi công dân chuyển nhóm ưu tiên theo thời gian hoặc cùng một công dân sử dụng nhiều loại phương tiện khác nhau, thiết kế này cũng không bảo toàn được danh tính công dân gốc. Ngoài ra, trong tương lai với mỗi loại phương tiện giao thông công cộng mới được thêm vào hệ thống, số lượng *subclasses* nằm ở tầng đáy sẽ tăng nhanh chóng với những phương thức nghiệp vụ trùng lặp.

#### 2.3.3. Thiết kế thay thế theo hướng `Composition` và so sánh

Với thiết kế `Composition-based`, ta chia bài toán thành 3 chủ thể chính: Doanh nghiệp, Chính quyền và Công dân được điều phối thông qua class `TransitTrip` (Hình 6). Khác với Kịch bản 1 (`Game Character`), 3 chủ thể trên có tương tác chéo với nhau dưới công thức thống nhất: `passengerFare = baseFare` (Doanh nghiệp cung cấp) ` - citySubsidy` (chính sách của Chính quyền), trong đó chữ ký *interface* tổng quát cho phép truyền ngữ cảnh `citizen` vào cả `ITransitOperator` và `ICitySubsidyPolicy`. Như vậy, ta đã phủ hết mọi trường hợp rẽ nhánh nghiệp vụ phụ thuộc phương tiện và nhóm công dân.

```mermaid
---
config:
  layout: elk
---
classDiagram
    class CitizenGroup {
        <<enumeration>>
        Priority
        Student
        Adult
    }

    class Citizen {
        #id : string
        #name : string
        #group : CitizenGroup
        +Citizen(id, name, group)
        +getGroup() CitizenGroup
        +setGroup(group : CitizenGroup)
        +getName() string
    }

    Citizen --> CitizenGroup

    class FareResult {
        <<struct>>
        +passengerFare : double
        +citySubsidy : double
    }

    class ITransitOperator {
        <<interface>>
        +getModeName()* string
        +getBaseFare(citizen : Citizen)* double
    }

    class BusOperator {
        +getModeName() string
        +getBaseFare(citizen : Citizen) double
    }
    class MrtOperator {
        #fromStation : int
        #toStation : int
        #baseRouteFare : double
        -estimateRouteFare() double
        +MrtOperator(from, to, baseFare)
        +getModeName() string
        +getBaseFare(citizen : Citizen) double
    }

    ITransitOperator <|.. BusOperator
    ITransitOperator <|.. MrtOperator

    class ICitySubsidyPolicy {
        <<interface>>
        +getPolicyName()* string
        +calculateSubsidy(citizen : Citizen, baseFare : double)* double
    }

    class BusFullSubsidyPolicy {
        +getPolicyName() string
        +calculateSubsidy(citizen : Citizen, baseFare : double) double
    }
    class MrtPercentSubsidyPolicy {
        +getPolicyName() string
        +calculateSubsidy(citizen : Citizen, baseFare : double) double
    }

    ICitySubsidyPolicy <|.. BusFullSubsidyPolicy
    ICitySubsidyPolicy <|.. MrtPercentSubsidyPolicy

    class TransitTrip {
        #citizen : shared_ptr~Citizen~
        #transitOperator : shared_ptr~ITransitOperator~
        #subsidyPolicy : shared_ptr~ICitySubsidyPolicy~
        +TransitTrip(citizen, transit, policy)
        +setSubsidyPolicy(policy : shared_ptr~ICitySubsidyPolicy~)
        +calculateFare() FareResult
    }

    TransitTrip o-- Citizen
    TransitTrip o-- ITransitOperator : delegates
    TransitTrip o-- ICitySubsidyPolicy : delegates
    TransitTrip ..> FareResult : returns
```

*Hình 6. Sơ đồ lớp thiết kế `HCMC Public Transit` theo hướng `Composition` tách 3 chủ thể `Citizen`, `ITransitOperator` và `ICitySubsidyPolicy`.*

Một cách trực quan, sơ đồ thiết kế của `Composition-based` có vẻ phức tạp và rối rắm hơn luồng kế thừa đơn của `Inheritance-based design`. Điều đó xảy ra là vì nhược điểm của `Composition` đòi hỏi ta phải viết thêm các *interfaces* hoặc các tầng gián tiếp; đồng thời cài đặt chi tiết của mỗi class cũng trở nên phức tạp hơn vì phải quản lý thêm các đặc tính của chính nó.

Tuy vậy, sự phức tạp ban đầu đó đổi lại cho hệ thống sự linh hoạt vượt trội. Một công dân bây giờ chỉ cần định danh (được xác định dưới 1 đối tượng) một lần duy nhất trong hệ thống là có thể linh hoạt sử dụng cả hai loại phương tiện với chính sách tương ứng quy định theo thời gian thực (giả định hệ thống luôn được cập nhật đồng bộ với thực tế). Hơn nữa, giả sử thành phố phát triển thêm các loại hình giao thông công cộng khác bổ sung vào hệ thống hoặc có sự thay đổi trong chính sách, quá trình cập nhật, sửa đổi hệ thống diễn ra đơn giản hơn đáng kể nhờ mã nguồn xử lý một nghiệp vụ cụ thể được gom nhóm chuyên biệt chứ không nằm rải rác trùng lặp như `Inheritance-based design`.

Bảng 5 tổng hợp so sánh hai thiết kế cho kịch bản `HCMC Public Transit Fare & Subsidy System`.

**Bảng 5.** So sánh thiết kế `Inheritance-based` và `Composition-based` cho kịch bản `HCMC Public Transit Fare & Subsidy System`.

| Tiêu chí | `Inheritance-based` | `Composition-based` |
|---|---|---|
| **Số lớp và Khả năng mở rộng** | • 6 *concrete subclasses* ở tầng đáy ($2 \times 3$), tăng theo tích Descartes.<br>• Thêm phương tiện mới làm số lớp tầng đáy tăng nhanh kèm lặp phương thức nghiệp vụ. | • Tách theo 3 chủ thể: 2 lớp vận hành, 2 lớp chính sách, 1 lớp `Citizen` + `enum` `CitizenGroup`.<br>• Mã nguồn gom nhóm chuyên biệt, dễ bổ sung phương tiện/chính sách mới không lặp mã. |
| **Cập nhật chính sách và Danh tính công dân** | • Chính sách trợ giá và phân nhóm bị khóa cứng tại *compile-time*; đổi chính sách phải sửa rải rác, dễ mất đồng bộ.<br>• Không bảo toàn danh tính công dân gốc khi đổi nhóm ưu tiên hoặc đi nhiều phương tiện. | • Công dân định danh 1 lần duy nhất, dùng chung cho nhiều phương tiện và bảo toàn danh tính khi đổi nhóm ưu tiên.<br>• Đổi chính sách trợ giá linh hoạt tại *run-time* qua `setSubsidyPolicy()`. |
| **Trade-off** | • Bùng nổ lớp con ở tầng đáy và lặp nghiệp vụ khi mở rộng.<br>• Khó cập nhật chính sách đồng bộ, mất danh tính công dân gốc. | • Kiến trúc phức tạp hơn kế thừa đơn, phải viết thêm *interfaces* và tầng gián tiếp.<br>• Nguy cơ ghép lệch cặp Doanh nghiệp – Chính sách nếu không kiểm soát lúc lắp ráp.<br>• Chữ ký *interface* tổng quát làm một số lớp (như `MrtOperator`) nhận tham số ngữ cảnh `citizen` không dùng tới. |

Dù có độ phức tạp khởi tạo ban đầu cao, hướng thiết kế `Composition` với 3 chủ thể chính vẫn đáng thực hiện hơn `Inheritance` vì hạ tầng giao thông có thể mở rộng thêm loại hình mới trong tương lai cũng như chính sách trợ giá có thể thay đổi tùy theo giai đoạn ngân sách. Chỉ khi bài toán thu hẹp lại thành hệ thống tính vé cố định cho 1–2 tuyến khép kín với biểu giá hiếm khi thay đổi thì cây kế thừa nông 6 lớp ngược lại sẽ gọn gàng và tránh được rủi ro ghép lệch cặp chính sách.

Ngoài ra, cách xây dựng hệ thống như trên cũng là một ví dụ đắt giá cho việc dự trù những giải pháp mở rộng trong tương lai khi thiết kế. Dự trù tốt, đủ và đúng đắn sẽ giúp ta lựa chọn đúng định hướng thiết kế, chấp nhận những nhược điểm phải đánh đổi để đạt được hiệu quả triển khai và vận hành tốt hơn về lâu dài.

#### 2.3.4. Triển khai mã nguồn C++ và kết quả thực thi thực tế

Toàn bộ mã nguồn C++ cài đặt cho Kịch bản 3 được tổ chức trong hai thư mục `src/part2_transit/inheritance/` và `src/part2_transit/composition/`, trong đó mọi tệp đều có chú thích Họ tên + MSSV ở đầu tệp; phần cài đặt chi tiết (`.cpp`) và chương trình điều phối (`main.cpp`) được lưu trữ đầy đủ trong kho mã nguồn nộp kèm. Dưới đây là khai báo cấu trúc lớp cốt lõi của hai thiết kế (Đoạn mã 4, Đoạn mã 5 và Đoạn mã 6).

```cpp
// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 2 - Scenario 3: HCMC Public Transit Fare & Subsidy System (Inheritance-based Design)

#pragma once

class TransitTrip {
    public:
        virtual double calculatePassengerFare() = 0;
        virtual double calculateCitySubsidy() = 0;

        virtual ~TransitTrip() = default;
};

class BusTrip : public TransitTrip {
    public:
        double calculatePassengerFare() override;
};

class MrtTrip : public TransitTrip {
    protected:
        int fromStation;
        int toStation;

        double baseRouteFare;
    public:
        MrtTrip(int from, int to, double baseRouteFare);

        double estimateRouteFare();
};

class BusPriorityTrip : public BusTrip {
    public:
        double calculateCitySubsidy() override;
};

class BusStudentTrip : public BusTrip {
    public:
        double calculateCitySubsidy() override;
};

class BusAdultTrip : public BusTrip {
    public:
        double calculateCitySubsidy() override;
};

class MrtPriorityTrip : public MrtTrip {
    public:
        using MrtTrip::MrtTrip;

        double calculatePassengerFare() override;
        double calculateCitySubsidy() override;
};

class MrtStudentTrip : public MrtTrip {
    public:
        using MrtTrip::MrtTrip;
        
        double calculatePassengerFare() override;
        double calculateCitySubsidy() override;
};

class MrtAdultTrip : public MrtTrip {
    public:
        using MrtTrip::MrtTrip;
        
        double calculatePassengerFare() override;
        double calculateCitySubsidy() override;
};
```

*Đoạn mã 4: Khai báo phân cấp lớp thiết kế `Inheritance-based` trong `src/part2_transit/inheritance/inheritance_design.hpp`.*

```cpp
// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 2 - Scenario 3: HCMC Public Transit Fare & Subsidy System (Composition-based Design)

#pragma once
#include <string>

using namespace std;

// ===================
// CITIZEN
// ===================
enum class CitizenGroup {
    Priority,
    Student,
    Adult,
};

class Citizen {
    protected:
        string id;
        string name;
        CitizenGroup group;
    public:
        Citizen(string id, string name, CitizenGroup group);

        CitizenGroup getGroup() const;
        void setGroup(CitizenGroup group);

        string getName() const;
};

// ==================
// OPERATOR
// ==================
class ITransitOperator {
    public:
        virtual string getModeName() = 0;
        virtual double getBaseFare(const Citizen& citizen) = 0;

        virtual ~ITransitOperator() = default;
};

class BusOperator : public ITransitOperator {
    public:
        string getModeName() override;
        double getBaseFare(const Citizen& citizen) override;
};

class MrtOperator : public ITransitOperator {
    protected:
        int fromStation, toStation;
        double baseRouteFare;
    private:
        double estimateRouteFare();
    public:
        MrtOperator(int from, int to, double baseFare);
        string getModeName() override;
        double getBaseFare(const Citizen& citizen) override;
};

// =============
// SUBSIDY
// =============
class ICitySubsidyPolicy {
    public:
        virtual string getPolicyName() = 0;
        virtual double calculateSubsidy(const Citizen& citizen, double baseFare) = 0;

        virtual ~ICitySubsidyPolicy() = default;
};

class BusFullSubsidyPolicy : public ICitySubsidyPolicy {
    public:
        string getPolicyName() override;
        double calculateSubsidy(const Citizen& citizen, double baseFare) override;
};

class MrtPercentSubsidyPolicy : public ICitySubsidyPolicy {
    public:
        string getPolicyName() override;
        double calculateSubsidy(const Citizen& citizen, double baseFare) override;
};

struct FareResult {
    double passengerFare;
    double citySubsidy;
};
```

*Đoạn mã 5: Khai báo các thành phần độc lập (`Citizen`, `ITransitOperator`, `ICitySubsidyPolicy`) trong `src/part2_transit/composition/components.hpp`.*

```cpp
// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 2 - Scenario 3: HCMC Public Transit Fare & Subsidy System (Composition-based Design)
#pragma once

#include "components.hpp"
#include <memory>

using namespace std;

class TransitTrip {
    protected:
        shared_ptr<Citizen> citizen;
        shared_ptr<ITransitOperator> transitOperator;
        shared_ptr<ICitySubsidyPolicy> subsidyPolicy;
    public:
        TransitTrip(
            shared_ptr<Citizen> citizen,
            shared_ptr<ITransitOperator> transit,
            shared_ptr<ICitySubsidyPolicy> policy
        ) :
        citizen(citizen), transitOperator(transit), subsidyPolicy(policy) {}

        void setSubsidyPolicy(shared_ptr<ICitySubsidyPolicy> policy) {
            subsidyPolicy = policy;
        }

        FareResult calculateFare() {
            if (!citizen || !transitOperator || !subsidyPolicy) return {0, 0};

            FareResult res;

            double baseFare = transitOperator->getBaseFare(*citizen);

            res.citySubsidy = subsidyPolicy->calculateSubsidy(*citizen, baseFare);
            res.passengerFare = baseFare - res.citySubsidy;

            return res;
        }
};
```

*Đoạn mã 6: Lớp điều phối `TransitTrip` ủy quyền xử lý sang `ITransitOperator` và `ICitySubsidyPolicy` trong `src/part2_transit/composition/TransitTrip.hpp`.*

Sau khi biên dịch và thực thi thực tế cả hai chương trình với trình biên dịch `g++` (`-std=c++17 -Wall -Wextra`), kết quả đầu ra trên console được ghi nhận tại Hình 7 và Hình 8.

![Console output thật của thiết kế Inheritance cho HCMC Public Transit](./Ảnh/Console_output_P2_Inheritance.png)

*Hình 7. Kết quả thực thi thực tế của chương trình minh họa thiết kế `Inheritance-based` (`inheritance_demo.exe`).*

![Console output thật của thiết kế Composition cho HCMC Public Transit](./Ảnh/Console_output_P2_Composition.png)

*Hình 8. Kết quả thực thi thực tế của chương trình minh họa thiết kế `Composition-based` (`composition_demo.exe`).*

Kết quả thực thi cho thấy cả hai thiết kế đều cho cùng tổng quyết toán cơ sở (`TOTAL SETTLEMENT`: hành khách trả `25000` VND, thành phố trợ giá `35000` VND trên 6 lượt đi chuẩn), đồng thời bản `Composition` minh họa thêm được việc cập nhật hạng công dân của `Tran Thi B` từ `Student` (`10000` / `10000` VND) sang `Adult` (`20000` / `0` VND) ngay trên cùng đối tượng `Citizen` và hoán đổi chính sách trợ giá xe buýt tại *run-time* từ `[BUS] Full subsidy` (`0` / `7000` VND) sang `[MRT] Percent subsidy` (`7000` / `0` VND).

---

Nhìn xuyên suốt cả 3 kịch bản trải trên 3 lĩnh vực khác nhau — từ hành vi độc lập đổi liên tục (`Game Character`), bọc tính năng và tách hạ tầng kiểm thử (`File Storage`), đến 3 chủ thể tương tác chéo có kiểm chứng C++ (`HCMC Public Transit`) — quyết định chọn `Composition` hay `Inheritance` phụ thuộc trực tiếp vào chiều biến thiên và mức độ thay đổi của nghiệp vụ.

---

<a id="part-3"></a>
## Part 3 – Design Problems and Refactoring

<a id="part-3-1"></a>
### 3.1. Các vấn đề thiết kế thường gặp của `Inheritance`

#### 3.1.1. Vi phạm nguyên lý thay thế Liskov (`LSP` Violations)

`Liskov Substitution Principle (LSP)` là một trong những nguyên lý nền tảng để xây dựng thiết kế hướng đối tượng bền vững, do Barbara Liskov đề xuất (hình thức hóa cùng Jeannette Wing năm 1994) [[8]](#ref-8) và được Robert C. Martin tổng hợp, phổ biến trong bộ nguyên lý SOLID [[5]](#ref-5). Theo `LSP`, ta luôn có thể thay thế đối tượng của `parent class` (`base type`) bằng đối tượng của một trong các `subclasses` (`subtypes`) của nó mà không làm sai lệch tính đúng đắn của chương trình. Chẳng hạn, một đoạn mã được thiết kế để điều khiển mọi loại xe cơ giới tự lái sẽ vi phạm `LSP` nếu khi thay đối tượng `Vehicle` bằng đối tượng `Truck` kế thừa từ nó, chương trình không còn vận hành đúng hoặc phát sinh hành vi sai lệch.

Một hệ thống phân cấp kế thừa chỉ đảm bảo `LSP` khi `subclass` tuân thủ đồng thời hai ràng buộc hợp đồng hành vi đối với `parent class`:

- **`Preconditions`:** là những điều kiện cần phải đúng trước khi các phương thức nghiệp vụ được thực thi. Theo `LSP`, `subclass` không được đòi hỏi nhiều hơn những gì `parent class` đã quy định — tức không được đặt điều kiện đầu vào chặt hơn phạm vi mà lớp cha chấp nhận.
- **`Postconditions`:** là những kết quả và trạng thái đầu ra mà đối tượng cam kết đảm bảo sau khi hoàn tất phương thức. Tuân thủ `LSP` đòi hỏi `subclass` không được trả về hoặc đảm bảo ít hơn những gì `parent class` đã hứa với *client* (phải đáp ứng đủ hoặc chặt hơn cam kết đầu ra).

Quay lại ví dụ `Square : public Rectangle` đã đặt vấn đề ở mục 1.1.4 [[2]](#ref-2), [[5]](#ref-5): trong toán học, một hình vuông chắc chắn là hình chữ nhật, nhưng với đối tượng có trạng thái thay đổi được (`mutable`), phương thức `Rectangle::setWidth(w)` cam kết `Postcondition` là chỉ cập nhật chiều rộng và giữ nguyên chiều cao. Khi `Square` ghi đè `setWidth(w)` để thay đổi đồng thời cả chiều cao nhằm duy trì bất biến 4 cạnh bằng nhau, lớp con này đã phá vỡ `Postcondition` mà lớp cha hứa với *client* (ví dụ, *client* gọi `setWidth(5)` rồi `setHeight(4)` với kỳ vọng diện tích bằng `20`, nhưng đối với `Square` kết quả lại bằng `16`). Đây là bẫy nhầm lẫn phổ biến giữa quan hệ `IS-A` theo trực giác toán học và quan hệ `IS-A` theo hành vi trong `public inheritance`; hướng khắc phục là không ép `Square` kế thừa cài đặt từ `Rectangle`, thay vào đó tách chung một `interface` (như `IShape`) hoặc thiết kế đối tượng bất biến (`immutable`).

#### 3.1.2. Vấn đề lớp cơ sở dễ vỡ (`Fragile Base Class Problem`)

`Fragile Base Class Problem` là hiện tượng một thay đổi tưởng chừng an toàn và hợp lệ bên trong `parent class` — chẳng hạn như tối ưu hóa thuật toán hay tái cấu trúc mã nguồn mà không hề làm thay đổi `public interface` — lại vô tình làm hỏng hành vi của các `subclasses` đã được biên dịch và kiểm thử trước đó, dù không sửa bất kỳ dòng mã nào ở lớp con [[6]](#ref-6)], [[7]](#ref-7). Hệ quả là `subclass` bị buộc phải tiến hóa song song với `parent class` qua từng phiên bản phát hành, trừ khi lớp cha được thiết kế và tài liệu hóa chuyên biệt cho mục đích mở rộng.

Nguyên nhân gốc rễ của vấn đề này bắt nguồn từ cơ chế `white-box reuse` và `tight coupling` của `Inheritance`: khác với lời gọi phương thức thông thường qua giao diện công khai, `Inheritance` phá vỡ `Encapsulation` của lớp cha [[1]](#ref-1). Sự "dễ vỡ" này phát sinh chủ yếu qua ba cơ chế sau:

- **`Self-use`:** Xảy ra khi một phương thức `B()` của `parent class` gọi nội bộ phương thức `virtual` (có thể ghi đè) `this->A()` của chính nó [[6]](#ref-6). Nếu `subclass` ghi đè (`override`) cả `A()` lẫn `B()` (và trong `B()` gọi lại `Base::B()`), lời gọi `B()` trên lớp con sẽ vô tình kích hoạt cả logic của lớp con lẫn lời gọi ngầm `A()` đã bị ghi đè, làm sai lệch kết quả. Nguy hiểm hơn, nếu `parent class` ban đầu không gọi `A()` nhưng đến phiên bản sau lại tái cấu trúc thành có gọi `A()` (hoặc ngược lại), lớp con sẽ lập tức phát sinh lỗi dù mã nguồn của nó không hề thay đổi.
- **Rủi ro khi `parent class` bổ sung phương thức mới:** Ở các bản cập nhật sau, lớp cha có thể thêm phương thức mới tác động trực tiếp lên dữ liệu nội bộ (ví dụ một phương thức mới để chèn phần tử) [[6]](#ref-6). Nếu `subclass` đang dựa vào việc ghi đè toàn bộ các phương thức hiện có để kiểm soát điều kiện hoặc bảo mật, phương thức mới bổ sung ở lớp cha sẽ trở thành lỗ hổng vì không bị lớp con chặn lại — điển hình là sự cố từng xảy ra khi `Hashtable` và `Vector` được tích hợp vào Java Collections Framework.
- **Xung đột chữ ký và thay đổi nội bộ:** Ngay cả khi `subclass` không ghi đè mà chỉ định nghĩa thêm phương thức mới, rủi ro vẫn xảy ra nếu phiên bản mới của `parent class` tình cờ bổ sung một phương thức trùng tên và danh sách tham số: nếu khác kiểu trả về thì lớp con gặp lỗi biên dịch; nếu trùng cả kiểu trả về thì lớp con vô tình ghi đè phương thức mới mà không đáp ứng đúng hợp đồng của nó [[7]](#ref-7). Ngoài ra, việc lớp cha thay đổi thứ tự gọi hàm nội bộ hoặc thay đổi trạng thái các biến `protected` cũng dễ dàng phá vỡ các giả định ngầm mà lớp con đang dựa vào.

**Rủi ro vượt ranh giới module/thư viện và hướng xử lý:** Kế thừa chỉ tương đối an toàn trong phạm vi nội bộ một *package* hoặc *module*, nơi cả `parent class` lẫn `subclass` đều do cùng một nhóm phát triển kiểm soát [[6]](#ref-6). Khi kế thừa vượt qua ranh giới thư viện hoặc *framework* (người viết lớp cha và người viết lớp con khác nhau), mọi bản cập nhật thư viện đều tiềm ẩn nguy cơ làm hỏng hệ thống phía người dùng. Hướng xử lý tổng quát là ưu tiên `Composition` kết hợp `Forwarding` thay cho `Inheritance`: đặt một thực thể của lớp nền làm thành phần `private` bên trong lớp mới và chỉ tương tác qua `public interface` của nó, giúp lớp mới hoàn toàn miễn nhiễm trước mọi thay đổi cài đặt nội bộ của lớp gốc. Chi tiết kiểm chứng thực nghiệm và quá trình refactor cho vấn đề này được trình bày tại mục 3.2.

#### 3.1.3. Bùng nổ lớp con (`Subclass Explosion`)

`Subclass Explosion` xảy ra khi một đối tượng có nhiều chiều biến thiên độc lập nhưng lại dùng `class inheritance` để tổ hợp các biến thể [[1]](#ref-1). Theo cơ chế `class inheritance`, số lượng `subclasses` cần thiết để bao phủ toàn bộ tổ hợp giữa các chiều biến thiên độc lập tăng theo tích Descartes, khiến cây phân cấp lớp phình to nhanh chóng mỗi khi bổ sung chiều thay đổi hoặc biến thể mới — như đã quan sát ở hai ví dụ `Game Character` (12 lớp lá) và `HCMC Public Transit` (6 lớp lá) trong Part 2.

Không chỉ làm gia tăng số lượng lớp, `Subclass Explosion` còn kéo theo nhiều hệ lụy dây chuyền lên khả năng bảo trì mã nguồn:

- **Trùng lặp mã nguồn chéo nhánh:** cùng một đoạn logic nghiệp vụ bị sao chép ở nhiều lớp lá thuộc các nhánh khác nhau; khi cần sửa lỗi hoặc cập nhật quy tắc, lập trình viên phải chỉnh sửa lặp lại ở nhiều nơi với nguy cơ bỏ sót cao (hiện tượng *shotgun surgery*).
- **Hệ lụy từ `multiple inheritance`:** để tránh cây kế thừa đơn phình to, người thiết kế thường có xu hướng chuyển sang `multiple inheritance`, nhưng cách làm này lại dễ kéo theo *diamond problem* (mơ hồ thuộc tính hoặc phương thức, buộc phải xử lý phức tạp bằng `virtual inheritance`), làm cấu trúc phân cấp càng khó bảo trì.
- **Cứng nhắc tại *run-time*:** mọi biến thể và tổ hợp bị khóa cứng tại *compile-time*, nên chỉ cần bổ sung thêm một tính năng tùy chọn phục vụ *run-time* cũng có thể khiến tổng số lớp lá bị nhân đôi ngay lập tức.

Để phòng tránh `Subclass Explosion`, cần nhận diện sớm các trục thay đổi độc lập của bài toán, tách mỗi trục thành một `abstract interface` riêng biệt và lắp nối linh hoạt với nhau thông qua cơ chế `Composition`.

<a id="part-3-2"></a>
### 3.2. Nghiên cứu tình huống Refactoring: `Fragile Base Class Problem` (`TransactionLedger`)

#### 3.2.1. Bối cảnh và thiết kế ban đầu theo hướng `Inheritance`

Xét một phân hệ tài chính quản lý sổ cái giao dịch lưu trữ các bản ghi `Transaction` gồm mã định danh `id` và số tiền `amount`. Sổ cái gốc cung cấp 5 thao tác cơ bản gồm `addEntry`, `addBatch`, `getCount`, `getTotalAmount` và `clear`. Bộ phận kiểm toán cần bổ sung thành phần `AuditedLedger` giữ đầy đủ chức năng của sổ cái, đồng thời theo dõi độc lập hai chỉ số lũy kế là tổng số giao dịch (`auditedCount`) và tổng giá trị giao dịch (`auditedVolume`) đã được ghi nhận.

Theo hướng tiếp cận `Inheritance`, thiết kế ban đầu cho `AuditedLedger` kế thừa công khai (`public inheritance`) từ lớp sổ cái gốc (`BaseLedger`) và ghi đè (`override`) hai phương thức thêm dữ liệu `addEntry` và `addBatch` để tự cộng dồn `auditedCount` và `auditedVolume` trước khi gọi lại phương thức tương ứng của lớp cha, như sơ đồ lớp giản lược tại Hình 9. Ở phiên bản `v1`, hệ thống hoạt động đúng như kỳ vọng.

```mermaid
---
config:
  layout: elk
---
classDiagram
    class Transaction {
        <<struct>>
        +id : string
        +amount : double
    }

    class BaseLedger {
        #entries : vector~Transaction~
        +addEntry(tx : Transaction)
        +addBatch(batch : vector~Transaction~)
        +getCount() size_t
        +getTotalAmount() double
        +clear()
    }

    class AuditedLedger {
        -auditedCount : size_t
        -auditedVolume : double
        +addEntry(tx : Transaction)
        +addBatch(batch : vector~Transaction~)
        +getAuditedCount() size_t
        +getAuditedVolume() double
    }

    BaseLedger <|-- AuditedLedger
    BaseLedger ..> Transaction : stores
    note for BaseLedger "V1: addBatch() inserts directly | V2: addBatch() calls this->addEntry(tx)"
```

*Hình 9. Sơ đồ lớp thiết kế `TransactionLedger` theo hướng `Inheritance` minh họa hai phiên bản `BaseLedger`.*

#### 3.2.2. Bằng chứng lỗi khi lớp cơ sở thay đổi nội bộ

Sau một thời gian vận hành, sổ cái gốc được nâng cấp lên phiên bản `v2` mà không hề thay đổi `public interface` cũng như không chỉnh sửa bất kỳ dòng mã nào trong `AuditedLedger`. Nhằm gom logic kiểm tra và lưu trữ giao dịch về một mối duy nhất, tác giả lớp cha sửa cài đặt nội bộ của `BaseLedgerV2::addBatch` thành vòng lặp gọi `this->addEntry(tx)` (*self-use*), thay vì tự đẩy phần tử trực tiếp vào `entries` như ở `BaseLedgerV1::addBatch` (Đoạn mã 7; mã nguồn đầy đủ tại `src/part3_transaction/inheritance/`).

```cpp
// BaseLedgerV1: chen truc tiep vao vector noi bo
void BaseLedgerV1::addBatch(const vector<Transaction>& batch) {
    for (const auto& tx : batch) {
        if (tx.amount > 0)
            this->entries.push_back(tx);
    }
}

// BaseLedgerV2: tai su dung noi bo bang self-use this->addEntry(tx)
void BaseLedgerV2::addBatch(const vector<Transaction>& batch) {
    for (const auto& tx : batch) {
        this->addEntry(tx);
    }
}

// AuditedLedgerV2 giu nguyen logic nhu AuditedLedgerV1
void AuditedLedgerV2::addEntry(const Transaction& tx) {
    if (tx.amount > 0) {
        auditedCount++;
        auditedVolume += tx.amount;
        BaseLedgerV2::addEntry(tx);
    }
}

void AuditedLedgerV2::addBatch(const vector<Transaction>& batch) {
    for (const auto& tx : batch) {
        if (tx.amount > 0) {
            auditedCount++;
            auditedVolume += tx.amount;
        }
    }
    BaseLedgerV2::addBatch(batch);
}
```

*Đoạn mã 7: So sánh cài đặt `addBatch` giữa `BaseLedgerV1` và `BaseLedgerV2` cùng phần ghi đè không đổi của `AuditedLedgerV2` trong `src/part3_transaction/inheritance/transaction_inheritance.cpp`.*

Khi nạp một lô gồm 3 giao dịch hợp lệ (`TX01: 100.00`, `TX02: 200.00`, `TX03: 300.00`; kỳ vọng `Count = 3`, `Volume = 600.00`), thiết kế `Inheritance` đạt `[PASS]` với `BaseLedgerV1` nhưng lập tức `[FAIL]` với `BaseLedgerV2` do cơ chế `virtual` (*dynamic dispatch*) khiến `BaseLedgerV2::addBatch` gọi ngược về `AuditedLedgerV2::addEntry`, dẫn tới lỗi ghi nhận kiểm toán gấp đôi (`Audited# = 6`, `AuditedVol = 1200.00`, trong khi số phần tử thực lưu trong sổ cái vẫn là `Stored# = 3`, `StoredVol = 600.00`). Kết quả thực thi thực tế của `inheritance_ledger.exe` được ghi nhận tại Hình 10.

![Console output thật của thiết kế Inheritance cho TransactionLedger](./Ảnh/Console_output_P3_Inheritance.png)

*Hình 10. Kết quả thực thi thực tế chứng minh lỗi ghi nhận gấp đôi trên `BaseLedgerV2` của thiết kế `Inheritance` (`inheritance_ledger.exe`).*

#### 3.2.3. Thiết kế Refactor theo hướng `Composition`

Để loại bỏ phụ thuộc *self-use*, thiết kế được tái cấu trúc bằng cách tách một *interface* thuần ảo (`pure abstract class`) là `ILedger` khai báo 5 thao tác chuẩn của sổ cái. Cả hai phiên bản sổ cái nền (`LedgerV1`, `LedgerV2`) lẫn `AuditedLedger` đều cài đặt `ILedger`, nhưng thay vì kế thừa triển khai, `AuditedLedger` chứa một thành phần `private` kiểu `std::unique_ptr<ILedger> inner` và chuyển tiếp (`Forwarding`) mọi thao tác xuống đối tượng bên trong (Hình 11).

```mermaid
---
config:
  layout: elk
---
classDiagram
    class Transaction {
        <<struct>>
        +id : string
        +amount : double
    }

    class ILedger {
        <<interface>>
        +addEntry(tx : Transaction)*
        +addBatch(batch : vector~Transaction~)*
        +getCount()* size_t
        +getTotalAmount()* double
        +clear()*
    }

    class LedgerV1 {
        -entries : vector~Transaction~
        +addEntry(tx : Transaction)
        +addBatch(batch : vector~Transaction~)
        +getCount() size_t
        +getTotalAmount() double
        +clear()
    }

    class LedgerV2 {
        -entries : vector~Transaction~
        +addEntry(tx : Transaction)
        +addBatch(batch : vector~Transaction~)
        +getCount() size_t
        +getTotalAmount() double
        +clear()
    }

    class AuditedLedger {
        -inner : unique_ptr~ILedger~
        -auditedCount : size_t
        -auditedVolume : double
        +AuditedLedger(ledger : unique_ptr~ILedger~)
        +addEntry(tx : Transaction)
        +addBatch(batch : vector~Transaction~)
        +getCount() size_t
        +getTotalAmount() double
        +clear()
        +getAuditedCount() size_t
        +getAuditedVolume() double
    }

    ILedger <|.. LedgerV1
    ILedger <|.. LedgerV2
    ILedger <|.. AuditedLedger
    AuditedLedger *-- ILedger : forwards
    ILedger ..> Transaction : stores
```

*Hình 11. Sơ đồ lớp thiết kế `TransactionLedger` sau khi refactor sang `Composition` và `Forwarding`.*

Trong thiết kế mới, khi `AuditedLedger::addBatch` cộng dồn `auditedCount`/`auditedVolume` rồi gọi `inner->addBatch(batch)`, dù `LedgerV2::addBatch` bên trong có gọi `this->addEntry(tx)` thì con trỏ `this` lúc này hoàn toàn thuộc về `LedgerV2`, không quay ngược lại `AuditedLedger::addEntry` (Đoạn mã 8; mã nguồn đầy đủ tại `src/part3_transaction/composition/`).

```cpp
AuditedLedger::AuditedLedger(unique_ptr<ILedger> ledger)
    : inner(move(ledger)) {
}

void AuditedLedger::addEntry(const Transaction& tx) {
    if (inner && tx.amount > 0) {
        auditedCount++;
        auditedVolume += tx.amount;
        inner->addEntry(tx);
    }
}

void AuditedLedger::addBatch(const vector<Transaction>& batch) {
    if (inner) {
        double total = 0;
        for (const auto& tx : batch) {
            if (tx.amount > 0) {
                auditedCount++;
                total += tx.amount;
            }
        }
        auditedVolume += total;
        inner->addBatch(batch);
    }
}

size_t AuditedLedger::getCount() const {
    return inner ? inner->getCount() : 0;
}

double AuditedLedger::getTotalAmount() const {
    return inner ? inner->getTotalAmount() : 0.0;
}

void AuditedLedger::clear() {
    if (inner) {
        inner->clear();
    }
    auditedCount = 0;
    auditedVolume = 0.0;
}
```

*Đoạn mã 8: Cài đặt `AuditedLedger` dựa trên `Composition` và các phương thức `Forwarding` trong `src/part3_transaction/composition/transaction_composition.cpp`.*

Chạy lại đúng cùng bộ kiểm thử với lô 3 giao dịch (`100.00 + 200.00 + 300.00`), thiết kế `Composition` đạt `[PASS]` (`Stored# = 3`, `StoredVol = 600.00`, `Audited# = 3`, `AuditedVol = 600.00`) trên cả `LedgerV1` lẫn `LedgerV2` (Hình 12).

![Console output thật của thiết kế Composition cho TransactionLedger](./Ảnh/Console_output_P3_Composition.png)

*Hình 12. Kết quả thực thi thực tế xác nhận thiết kế `Composition` vượt qua kiểm thử trên cả `LedgerV1` lẫn `LedgerV2` (`composition_ledger.exe`).*

#### 3.2.4. Đánh giá cải thiện và đánh đổi của thiết kế mới

**Những điểm cải thiện:** Thiết kế refactor giúp `AuditedLedger` hoàn toàn miễn nhiễm trước các thay đổi *self-use* bên trong sổ cái nền, tách biệt rạch ròi trách nhiệm kiểm toán khỏi cơ chế lưu trữ. Đồng thời, nhờ phụ thuộc vào *interface* `ILedger`, `AuditedLedger` có thể bọc thêm bất kỳ cài đặt `ILedger` nào bổ sung trong tương lai cũng như dễ dàng thay bằng `Test Doubles` phục vụ kiểm thử đơn vị [[3]](#ref-3).

**Những điểm trở nên phức tạp và dài dòng hơn:** Đổi lại sự an toàn đó, quá trình cài đặt mã nguồn ban đầu trở nên dài dòng hơn do phải viết tay các phương thức chuyển tiếp (`Forwarding`) cho những thao tác nằm ngoài phạm vi nghiệp vụ kiểm toán như `getCount()`, `getTotalAmount()` và `clear()`. Bên cạnh đó, cấu trúc chương trình phải tách thêm *abstract interface* `ILedger`, quản lý truyền quyền sở hữu đối tượng qua `std::unique_ptr<ILedger>` kết hợp `std::move(...)`, và phải kiểm tra điều kiện `if (inner)` ở từng phương thức để phòng tránh lỗi truy cập `nullptr`.

---

<a id="part-4"></a>
## Part 4 – Critical Thinking and Trade-offs

<a id="part-4-1"></a>
### 4.1. `Composition` có luôn tốt hơn `Inheritance` không?

Trong xuyên suốt báo cáo này, phần lớn các ví dụ đối chiếu giữa thiết kế `Inheritance-based` và `Composition-based` đều đi theo hướng dùng `Composition` để khắc phục các hạn chế của `Inheritance`. Tuy nhiên, sau mỗi lần tái cấu trúc thiết kế, dễ thấy việc giải quyết các nhược điểm của `Inheritance` luôn đòi hỏi `Composition` phải trả giá bằng những đánh đổi nhất định.

Vì vậy, dù nguyên lý là *Composition over Inheritance*, quan điểm cho rằng **`Composition` luôn tốt hơn `Inheritance`** là hoàn toàn sai lệch. Mọi phương pháp và nguyên lý thiết kế đều gắn với điều kiện áp dụng cụ thể; tùy vào ràng buộc bài toán, đặc thù dữ liệu đầu vào và mức độ biến động của logic nghiệp vụ mà một hướng tiếp cận sẽ phù hợp hơn hướng còn lại. Trong các hệ thống phần mềm thực tế gồm nhiều phân hệ nghiệp vụ độc lập, lập trình viên thường phối hợp đồng thời nhiều cơ chế và nguyên lý để đạt cân bằng tốt nhất. Chẳng hạn, với trò chơi nhập vai (RPG) nơi nhân vật thay đổi hành vi liên tục trong thời gian ngắn, `Composition` mang lại ưu thế rõ rệt; ngược lại, với các mini-game (như cờ caro, trò chơi bài) có quy tắc nhất quán và cố định, việc tổ chức qua một cây `Inheritance` nông lại thuận tiện, đơn giản và trực quan hơn.

<a id="part-4-2"></a>
### 4.2. Những nhược điểm của `Composition`

Khi lựa chọn thiết kế dựa trên `Composition`, hệ thống cần chấp nhận bốn nhóm hạn chế chính sau:

- **`Forwarding` boilerplate:** Đặc thù của `Composition` đòi hỏi phải dự trù và cài đặt các `interface` cùng nhiều phương thức chuyển tiếp không trực tiếp thuộc về logic nghiệp vụ chính, làm tăng chi phí thiết kế và độ dài mã nguồn ban đầu (ví dụ: lớp `AuditedLedger` ở mục 3.2 phải viết tay các hàm chuyển tiếp `getCount()`, `getTotalAmount()` và `clear()` sang `inner`).
- **Khó đọc luồng thực thi tĩnh:** Hệ thống gồm nhiều đối tượng nhỏ kết nối qua `interface`, nên hành vi thực tế chỉ được xác định tại *run-time*, gây khó khăn khi truy vết mã nguồn tĩnh và làm *call stack* sâu hơn lúc gỡ lỗi [[1]](#ref-1). Điều này thể hiện rõ khi truy vết chuỗi bọc `DocumentManager` → `CompressionStorage` → `EncryptionStorage` → `CloudStorage` ở mục 2.2: trên mã nguồn tĩnh chỉ thấy lời gọi `IStorage::save()`, phải kiểm tra cách lắp ráp tại *run-time* mới xác định được thứ tự bọc thực sự.
- **Chi phí *indirection* và quản lý vòng đời trong C++:** Việc tách thành phần kéo theo nhu cầu dùng con trỏ thông minh (`std::unique_ptr`, `std::shared_ptr`), truyền quyền sở hữu bằng `std::move`, kiểm tra `nullptr` (như `unique_ptr<ILedger> inner` và điều kiện `if (inner)` trong `AuditedLedger` ở mục 3.2), cùng chi phí cấp phát bộ nhớ và gọi hàm gián tiếp.
- **Vấn đề `self` (*SELF problem* trong `Delegation`):** Khi đối tượng được bọc bên trong cần truyền chính đối tượng bao ngoài làm *callback* hoặc tham chiếu ngược (`this`), cơ chế *wrapper* thuần túy không tự nhận biết được lớp vỏ đang bọc nó [[6]](#ref-6)].

<a id="part-4-3"></a>
### 4.3. Lạm dụng `Composition` có làm thiết kế phức tạp không cần thiết?

Việc lạm dụng `Composition` hoàn toàn có thể khiến kiến trúc trở nên cồng kềnh một cách không cần thiết — hiện tượng thường được gọi là *over-engineering* hoặc *over-abstraction*. Dấu hiệu điển hình là áp dụng `Composition` một cách máy móc: tách `interface` cho những hành vi vốn cố định không bao giờ thay đổi, hoặc tạo ra các lớp con, lớp bọc gần như rỗng chỉ để chuyển tiếp lời gọi qua nhiều tầng. Cách làm này vừa đội chi phí xây dựng ban đầu, vừa cản trở việc bảo trì, sửa chữa và nâng cấp về sau — đi ngược lại chính mục tiêu linh hoạt mà `Composition` hướng tới.

Trong thực tế, một hệ thống phần mềm thường được phát triển, duy trì và nâng cấp qua nhiều nhóm kỹ sư khác nhau theo thời gian; một thiết kế trừu tượng hóa quá mức sẽ làm tăng chi phí đọc hiểu và nâng cao rủi ro phát sinh lỗi cho các đội ngũ kế thừa. Trong kịch bản `HCMC Public Transit` ở mục 2.3, nếu tách thực thể `Citizen` thành một `abstract interface` `ICitizen` với 3 lớp con gần như rỗng chỉ để phân loại nhóm ưu tiên thay vì lưu bằng thuộc tính `enum class CitizenGroup`, thiết kế sẽ rơi đúng vào lỗi *over-engineering* này. Do đó, cần dự trù đúng mức độ biến thiên thực tế trước khi quyết định tách lớp trừu tượng.

<a id="part-4-4"></a>
### 4.4. Khi nào `Inheritance` là lựa chọn thiết kế phù hợp?

Cần phân biệt hai vai trò của `Inheritance` để đánh giá đúng phạm vi áp dụng: thứ nhất, **`interface inheritance`** gần như luôn cần thiết nhằm hiện thực hóa `Polymorphism` và đóng vai trò nền tảng cho chính `Composition` [[1]](#ref-1)]. Thứ hai, **`class inheritance`** (`implementation inheritance`) vẫn là lựa chọn hợp lý và gọn nhẹ khi bài toán thỏa đồng thời các điều kiện sau:

- **Quan hệ `IS-A` hành vi bền vững:** Tồn tại quan hệ `IS-A` thật sự về mặt hành vi và tuân thủ chặt chẽ `LSP` [[5]](#ref-5)], tránh bẫy trực giác hình học như `Square : public Rectangle`.
- **Phân cấp nông và nằm trong cùng phạm vi kiểm soát:** Cây kế thừa có độ sâu nhỏ, các lớp nằm trong cùng một *module* hoặc cùng nhóm phát triển quản lý, và `parent class` được thiết kế, tài liệu hóa chủ đích cho việc mở rộng [[6]](#ref-6)].
- **Áp dụng cho mẫu `Template Method`:** Lớp cha cố định khung thuật toán tổng quát còn lớp con chỉ ghi đè 1–2 bước biến thiên nhỏ (ví dụ: trình phân tích tệp theo khung đọc *header* → phân tích thân → đóng tệp, hoặc hệ thống phân cấp ngoại lệ `std::exception` trong C++) [[1]](#ref-1)].

<a id="part-4-5"></a>
### 4.5. Mối liên hệ giữa `Composition` với `Strategy` và `Decorator`

Theo Gamma et al. [[1]](#ref-1)], **`Decorator`** (*Wrapper*) có mục đích gắn thêm các trách nhiệm bổ trợ cho một đối tượng một cách linh động, đóng vai trò giải pháp thay thế linh hoạt cho việc tạo `subclass` nhằm mở rộng tính năng. Trong khi đó, **`Strategy`** (*Policy*) định nghĩa một họ các thuật toán, đóng gói từng thuật toán riêng biệt và cho phép chúng hoán đổi linh hoạt cho nhau (*interchangeable*) một cách độc lập với *client* sử dụng nó.

Về mặt cấu trúc, cả hai *design patterns* này đều kết hợp **`interface inheritance` và `object composition`** để tránh `Subclass Explosion` và cho phép thay đổi hành vi tại *run-time*. Tuy nhiên, chúng khác nhau rõ rệt về mục đích tổ chức và đi kèm các đánh đổi riêng:

- **`Strategy`:** Thiết lập quan hệ 1–1 giữa lớp ngữ cảnh (*Context*) và `IStrategy` nhằm **thay thế trọn vẹn** một thuật toán hoặc hành vi bên trong (ví dụ: `Character` đổi `IMoveBehavior` hoặc `TransitTrip` đổi `ICitySubsidyPolicy` ở Part 2). Đánh đổi của mẫu này là làm tăng số lượng lớp chiến lược và buộc *client* phải hiểu sự khác biệt giữa các chiến lược để chọn đúng đối tượng phù hợp [[1]](#ref-1)].
- **`Decorator`:** Áp dụng *recursive composition* — lớp bọc vừa cài đặt chung `interface` với đối tượng gốc, vừa giữ một tham chiếu tới chính `interface` đó để **cộng dồn trách nhiệm theo nhiều lớp** (ví dụ: `StorageDecorator` bọc nén và mã hóa quanh `CloudStorage` ở mục 2.2, hoặc `AuditedLedger` bọc quanh `ILedger` ở mục 3.2). Đánh đổi đi kèm là phát sinh nhiều đối tượng nhỏ có hình thức tương tự nhau tại *run-time* và hành vi hệ thống nhạy cảm với thứ tự bọc lớp [[1]](#ref-1)].

<a id="part-4-6"></a>
### 4.6. Vai trò của `Composition` đối với `OCP` và `DIP`

Theo Robert C. Martin [[5]](#ref-5)], **`Open/Closed Principle (OCP)`** quy định các thực thể phần mềm (*classes*, *modules*, *functions*...) nên mở cho việc mở rộng (*open for extension*) nhưng đóng đối với sửa đổi (*closed for modification*), tức hạn chế chỉnh sửa mã nguồn nội tại đã ổn định. Còn **`Dependency Inversion Principle (DIP)`** nêu hai quy tắc: (1) các mô-đun cấp cao không nên phụ thuộc vào các mô-đun cấp thấp mà cả hai đều nên phụ thuộc vào *abstractions*; (2) *abstractions* không nên phụ thuộc vào chi tiết cài đặt (*details*), mà chi tiết phải phụ thuộc vào *abstractions*.

Cơ chế `Composition` hỗ trợ trực tiếp cho việc tuân thủ cả hai nguyên lý này:

- **Đối với `OCP`:** Mô-đun điều phối trở nên đóng đối với sửa đổi vì các phần nghiệp vụ dễ biến thiên đã được tách rời sang các thành phần *composed*; khi cần bổ sung biến thể mới, lập trình viên chỉ cần thêm lớp mới cài đặt đúng `interface` hiện có. Chẳng hạn, trong kịch bản `HCMC Public Transit` (mục 2.3), việc bổ sung `WaterBusOperator` hay `HolidaySubsidyPolicy` hoàn toàn không đòi hỏi sửa đổi hàm `TransitTrip::calculateFare()`.
- **Đối với `DIP`:** Cả mô-đun cấp cao lẫn mô-đun cấp thấp đều cùng phụ thuộc vào một tầng trừu tượng chung (`pure abstract class`), loại bỏ sự phụ thuộc trực tiếp vào lớp cài đặt cụ thể. Khi kết hợp `Composition` với tiêm phụ thuộc (*Dependency Injection* thông qua *constructor* hoặc *setter*), nguyên lý `DIP` được chuyển hóa thành cấu trúc mã nguồn thực thi được — như `DocumentManager` và `CloudStorage` cùng phụ thuộc vào `IStorage` (mục 2.2), hay `AuditedLedger` và `LedgerV2` cùng phụ thuộc vào `ILedger` (mục 3.2).

---

<!-- Part 5 được sao chép nguyên văn 100% từ bài viết của sinh viên trên Notion, không biên tập bằng AI -->
<a id="part-5"></a>
## Part 5 – Personal Conclusion

### What are the most important lessons you learned?

Qua quá trình research, xây dựng nội dung và biên tập bài báo cáo này, em học được thêm các kiến thức về hai cơ chế quan trọng của OOP là Inheritance và Composition, không chỉ về lý thuyết (các khái niệm, định nghĩa…) mà còn là những dẫn chứng, minh họa và các cơ chế nhỏ bên trong mỗi hướng thiết kế (syntax, cấu trúc…). Quá trình tìm hiểu để xây dựng nội dung cũng giúp em tiếp cận nhiều đầu sách hay mà nếu không có bài báo cáo này, có thể em đã không bao giờ tìm đọc đến; trong đó 2 nguồn mà em thích là cuốn Design Patterns của GoF và cuốn Working Effectively with Legacy Code của Michael Feathers, đồng thời em còn tìm hiểu được thêm các nội dung về quy trình kiểm thử phần mềm qua quyển xUnit Test Patterns của Gerard Meszaros.

Trong đó, điều đắt giá nhất mà em đúc kết được là *không một nguyên lý thiết kế nào là toàn diện*, đối với đặc thù của từng bài toán, việc chọn đúng nguyên lý thiết kế phù hợp chính là bước đầu để có thể xây dựng được một hệ thống không chỉ cho ra được kết quả mong đợi, mà còn đảm bảo tính bền vững, dễ bảo trì / cập nhật. Hiểu thêm về các nguyên lý, ưu và nhược điểm, các lợi ích và đánh đổi cần thiết của mỗi phương pháp là chìa khóa giúp em hiểu rõ hơn cách một chương trình được xây dựng từ một bài toán thực tiễn tổng quát.

### What signs would make you reconsider an inheritance-based design?

Em sẽ cân nhắc lại hoặc chuyển đổi một thiết kế hướng inheritance sang hướng khác khi nhận thấy các dấu hiệu cảnh báo sau:

- **Bùng nổ lớp con (*Class Explosion*):** Khi bài toán phát sinh nhiều chiều biến thiên độc lập cần kết hợp chéo, số lượng lớp con ở các tầng dưới của cây kế thừa tăng theo cấp số nhân, gây khó khăn cho việc mở rộng và bảo trì.
- **Vi phạm nguyên lý LSP:** Khi lớp con buộc phải *override* các phương thức kế thừa chỉ để để trống hoặc ném ra ngoại lệ vì không phù hợp. Đây là dấu hiệu rõ ràng nhất cho thấy các thành phần không thực sự có quan hệ *IS-A* về mặt hành vi.
- **Xuất hiện dấu hiệu *Fragile Base Class*:** Khi một thay đổi nhỏ trong chi tiết cài đặt nội bộ của parent class (dù không đổi *public signature*) lại vô tình làm sai lệch hành vi hoặc gây lỗi ở các lớp con dù mã nguồn của lớp con không hề bị đụng tới.
- **Nhu cầu thay đổi hành vi linh hoạt tại *run-time*:** Khi một đối tượng cần chuyển đổi vai trò hoặc trạng thái trong suốt vòng đời của nó. Vì kế thừa cố định mối quan hệ ngay từ *compile-time*, thiết kế này sẽ trở nên cứng nhắc nếu bài toán đòi hỏi sự linh hoạt lúc chạy.
- **Kế thừa chỉ để tận dụng mã nguồn hoặc sinh ra lớp con rỗng:** Khi việc kế thừa chỉ nhằm tái sử dụng lại một vài hàm tiện ích của lớp cha mà không có mối liên hệ bản chất, hoặc khi các lớp con được tách ra gần như không có hành vi đặc thù nào (chỉ đóng vai trò phân loại), dễ dẫn đến tình trạng *over-engineering*.

### What guidelines would you follow when deciding between inheritance and composition?

Một cách tổng quát, cả inheritance và composition đều bắt nguồn từ nhu cầu tái sử dụng mã nguồn. Do đó, bước đầu tiên và quan trọng nhất là xác định xem mục đích tái sử dụng là chia sẻ hay đa hình. Trong trường hợp để xử lý bài toán đề ra em chỉ cần tái sử dụng logic/code của một lớp khác mà không cần quan tâm quan hệ subtyping, lựa chọn composition sẽ được ưu tiên.

Đối với những bài toán đòi hỏi đa hình, bước tiếp theo là phải kiểm tra quan hệ ngữ nghĩa giữa các thành phần của mã nguồn và nguyên lý LSP. Lựa chọn sử dụng inheritance chỉ xứng đáng khi quan hệ giữa các thành phần thực sự là IS-A về mặt hành vi và subclassing không vi phạm LSP, nếu ngược lại, composition vẫn là lựa chọn đáng triển khai hơn.

Về ranh giới kiểm soát, nếu parent class và subclasses khác ranh giới hoặc do các nhóm phát triển khác nhau quản lý (kế thừa thư viện/framework), rủi ro dính Fragile Base Class Problem cao thì composition kết hợp với forwarding là lựa chọn an toàn hơn cho hệ thống.

Nếu có thể xác định được rằng parent class được thiết kế và tài liệu hóa rõ ràng cho mục đích mở rộng thì có thể sử dụng inheritance, ngược lại nếu nó là một concrete class và không hề có cam kết về chi tiết cài đặt nội bộ (tức có thể thay đổi về sau) thì lựa chọn composition.

Một tiêu chí quan trọng khác để lựa chọn chính là tính linh hoạt tại run-time. Nếu chương trình đòi hỏi việc thay đổi hành vi linh hoạt thì chọn composition. Ngược lại nếu quan hệ giữa các thành phần được xác định tĩnh, không cần thay đổi thì inheritance sẽ dễ triển khai và cũng trực quan hơn.

Thực tế trong quá trình viết bài báo cáo này, em đã gặp phải một trường hợp cần so sánh các đánh đổi giữa việc nên lựa chọn inheritance hay composition tại kịch bản HCMC Public Transit Fare & Subsidy System của Part 2. Cụ thể:

> Thực chất đối tượng Citizen có 2 cách triển khai khác nhau là (1) kết hợp class Citizen và enum class CitizenGroup để phân loại hoặc (2) dùng abstract class ICitizen làm interface với 3 subclasses tương ứng phân nhóm ưu tiên. Việc hệ thống được triển khai theo hướng nào dựa trên suy luận về đánh đổi thực tế như sau.
>
> Dù vẫn vận hành theo thời gian thực, song, đặc thù hệ thống công không thường tiếp nhận các thay đổi trạng thái diễn ra liên tục theo từng mili-giây như game; trong bài toán này, phạm vi ta xét là từng lượt đi đã được xác định danh tính từ trước (theo giả định 3), không thể có chuyện 1 hành khách vừa lên xe buýt là sinh viên, 20 phút sau lên metro đã trở thành người lớn tuổi. Theo hướng suy luận đó, triển khai cách (2) thể hiện rõ ràng sự phân nhóm của công dân.
>
> Thế nhưng hệ thống vẫn được triển khai theo cách (1) là bởi hệ thống công là một hệ thống vận hành liên tục dài hạn và với khoảng thời gian đủ dài, một công dân sẽ dần thay đổi nhóm ưu tiên mà người đó thuộc về. Việc lưu nhóm ưu tiên thành một thuộc tính như cách (1) ngược lại giúp bảo toàn tối đa danh tính của công dân, giảm thiểu chi phí quản lý. Hơn nữa, cách tách lớp của (2) sẽ tạo ra 3 subclasses gần như rỗng, chỉ đóng vai trò xác định đối tượng ưu tiên, phạm phải lỗi over-engineering thường thấy khi ta cố gắng tối ưu hóa một hệ thống quá mức.

---

<a id="tai-lieu-tham-khao"></a>
## Tài liệu Tham khảo

- <a id="ref-1"></a>**[1]** E. Gamma, R. Helm, R. Johnson, and J. Vlissides, *Design Patterns: Elements of Reusable Object-Oriented Software*, Addison-Wesley, 1994. ISBN: `0-201-63361-2`. *(Ch. 1, Sec. 1.1 p. 3; Sec. 1.6 pp. 15, 17–20.)*
- <a id="ref-2"></a>**[2]** S. Meyers, *Effective C++: 55 Specific Ways to Improve Your Programs and Designs*, 3rd ed., Addison-Wesley, 2005. ISBN: `0-321-33487-6`. *(Ch. 6, Item 32, p. 150; Item 38.)*
- <a id="ref-3"></a>**[3]** G. Meszaros, *xUnit Test Patterns: Refactoring Test Code*, Addison-Wesley Professional, 2007. ISBN-13: `978-0131495050`. *(Ch. 23, Test Double Patterns.)*
- <a id="ref-4"></a>**[4]** M. C. Feathers, *Working Effectively with Legacy Code*, Prentice Hall, 2004. ISBN-13: `978-0131177055`. *(Part I, Ch. 4, The Seam Model.)*
- <a id="ref-5"></a>**[5]** R. C. Martin, *Agile Software Development, Principles, Patterns, and Practices*, Prentice Hall, 2002. ISBN-13: `978-0135974445`. *(LSP, OCP, DIP.)*
- <a id="ref-6"></a>**[6]** J. Bloch, *Effective Java*, 3rd ed., Addison-Wesley, 2017/2018. ISBN-13: `978-0-13-468599-1`. *(Item 18: Favor composition over inheritance.)*
- <a id="ref-7"></a>**[7]** L. Mikhajlov and E. Sekerinski, "A Study of the Fragile Base Class Problem," *ECOOP '98 — Object-Oriented Programming*, Springer LNCS Vol. 1445, pp. 355–382, 1998. DOI: `10.1007/BFb0054099`.
- <a id="ref-8"></a>**[8]** B. H. Liskov and J. M. Wing, "A Behavioral Notion of Subtyping," *ACM Transactions on Programming Languages and Systems (TOPLAS)*, Vol. 16, No. 6, pp. 1811–1841, 1994. DOI: `10.1145/197320.197383`.

---

<a id="glossary"></a>
## Phụ lục – Danh mục Thuật ngữ & Từ viết tắt (Glossary)

| Thuật ngữ / Viết tắt | Nghĩa đầy đủ / Giải thích ngắn |
|---|---|
| `OOP` | Object-Oriented Programming (Lập trình hướng đối tượng) |
| `LSP` | Liskov Substitution Principle (Nguyên lý thay thế Liskov: đối tượng lớp con thay thế được lớp cha mà không làm sai lệch chương trình) |
| `OCP` | Open/Closed Principle (Nguyên lý đóng/mở: mở cho mở rộng, đóng với sửa đổi) |
| `DIP` | Dependency Inversion Principle (Nguyên lý đảo ngược phụ thuộc: mô-đun cấp cao và cấp thấp cùng phụ thuộc vào abstraction) |
| `Inheritance` | Cơ chế kế thừa giữa lớp cha và lớp con, gồm `class inheritance` (kế thừa cài đặt) và `interface inheritance` (kế thừa giao diện/subtyping) |
| `Composition` | Cơ chế lắp ghép đối tượng (`object composition`, quan hệ `HAS-A`) bằng cách chứa tham chiếu/đối tượng thành phần |
| `Encapsulation` | Tính đóng gói: che giấu trạng thái và chi tiết cài đặt nội bộ, chỉ giao tiếp qua `public interface` |
| `Polymorphism` | Tính đa hình: cho phép tương tác đồng nhất nhiều kiểu cụ thể qua một `interface` hoặc `abstract class` chung |
| `Delegation` | Cơ chế ủy quyền: đối tượng nhận yêu cầu chuyển giao việc thực thi sang một đối tượng thành phần (`helper`/`delegate`) |
| `Forwarding` | Kỹ thuật chuyển tiếp lời gọi phương thức của lớp bao ngoài sang đối tượng được bọc bên trong (`inner`) |
| `Tight coupling` | Sự phụ thuộc chặt giữa các thành phần/lớp, khiến thay đổi nội bộ ở một nơi dễ kéo theo lỗi hoặc phải sửa nhiều nơi khác |
| `White-box / Black-box reuse` | Tái sử dụng hộp trắng (kế thừa thấy chi tiết bên trong lớp cha) vs. tái sử dụng hộp đen (kết hợp chỉ giao tiếp qua `public interface`) |
| `Fragile Base Class Problem` | Hiện tượng sửa đổi nội bộ lớp cha (không đổi chữ ký công khai) làm hỏng hành vi lớp con đã kiểm thử |
| `Self-use` | Việc một phương thức trong lớp cha gọi nội bộ phương thức `virtual` khác của chính nó (`this->method()`), dễ gây lỗi khi lớp con ghi đè |
| `Subclass Explosion` | Sự bùng nổ số lượng lớp con theo tích Descartes khi tổ hợp nhiều chiều biến thiên độc lập bằng `class inheritance` |
| `Test Double` & `Object Seam` | Đối tượng giả lập dùng thay thế phụ thuộc thật khi kiểm thử (`Stub`, `Fake`, `Mock`) tại điểm nối hoán đổi được bằng `Composition` |
| `Over-engineering` | Thiết kế phức tạp hoặc trừu tượng hóa quá mức cần thiết so với độ biến thiên thực tế của bài toán |

---

<a id="ai-use-statement"></a>
## AI Use Statement

```text
I used AI tools for this assignment.
Tools used: Antigravity
How I used them (1-3 sentences): I used Antigravity to suggest academic references, critique my Notion drafts and C++ designs, generate minimal boilerplate/test drivers for Part 3, and format my own notes into Markdown and LaTeX. I verified all cited sources, implemented the core C++ logic myself, and compiled and ran all submitted programs.
I checked all references and ran all submitted code. Part 5 is my own writing.
Name / Student ID / Date: Trần Lê Hưng / 25120332 / 2026-12-11
```
