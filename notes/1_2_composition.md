<!-- Ghi chú chuyển từ Notion (Phase 1 - Research & Notes) | Đối chiếu chuẩn hình thức theo project_report_tk.md -->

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

<!-- TODO: Chuyển tiếp sang 1.3. Composition vs. Inheritance (bảng so sánh tổng hợp 6 tiêu chí). -->

---

## Tài liệu Tham khảo (đã trích dẫn trong ghi chú này)

- <a id="ref-1"></a>**[1]** E. Gamma, R. Helm, R. Johnson, and J. Vlissides, *Design Patterns: Elements of Reusable Object-Oriented Software*, Addison-Wesley, 1994. ISBN: `0-201-63361-2`. *(Đã đối chiếu trong ghi chú: Ch. 1, Sec. 1.6, pp. 19–20.)*
- <a id="ref-2"></a>**[2]** S. Meyers, *Effective C++: 55 Specific Ways to Improve Your Programs and Designs*, 3rd ed., Addison-Wesley, 2005. ISBN: `0-321-33487-6`. *(Đã đối chiếu trong ghi chú: Ch. 6, Item 38.)*
