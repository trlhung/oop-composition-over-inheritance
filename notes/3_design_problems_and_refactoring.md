<!-- Ghi chú chuyển từ Notion (PART 3) | Đối chiếu chuẩn hình thức theo project_report_tk.md & GEMINI.md -->

## Part 3 – Design Problems and Refactoring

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

---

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

![Console output thật của thiết kế Inheritance cho TransactionLedger](../report/Ảnh/Console_output_P3_Inheritance.png)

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

![Console output thật của thiết kế Composition cho TransactionLedger](../report/Ảnh/Console_output_P3_Composition.png)

*Hình 12. Kết quả thực thi thực tế xác nhận thiết kế `Composition` vượt qua kiểm thử trên cả `LedgerV1` lẫn `LedgerV2` (`composition_ledger.exe`).*

#### 3.2.4. Đánh giá cải thiện và đánh đổi của thiết kế mới

**Những điểm cải thiện:** Thiết kế refactor giúp `AuditedLedger` hoàn toàn miễn nhiễm trước các thay đổi *self-use* bên trong sổ cái nền, tách biệt rạch ròi trách nhiệm kiểm toán khỏi cơ chế lưu trữ. Đồng thời, nhờ phụ thuộc vào *interface* `ILedger`, `AuditedLedger` có thể bọc thêm bất kỳ cài đặt `ILedger` nào bổ sung trong tương lai cũng như dễ dàng thay bằng `Test Doubles` phục vụ kiểm thử đơn vị [[3]](#ref-3).

**Những điểm trở nên phức tạp và dài dòng hơn:** Đổi lại sự an toàn đó, quá trình cài đặt mã nguồn ban đầu trở nên dài dòng hơn do phải viết tay các phương thức chuyển tiếp (`Forwarding`) cho những thao tác nằm ngoài phạm vi nghiệp vụ kiểm toán như `getCount()`, `getTotalAmount()` và `clear()`. Bên cạnh đó, cấu trúc chương trình phải tách thêm *abstract interface* `ILedger`, quản lý truyền quyền sở hữu đối tượng qua `std::unique_ptr<ILedger>` kết hợp `std::move(...)`, và phải kiểm tra điều kiện `if (inner)` ở từng phương thức để phòng tránh lỗi truy cập `nullptr`.

---

### Tài liệu tham khảo bổ sung cần đối chiếu cho Part 3 *(dự kiến ghép vào `report/report_draft_v1.md`)*

- <a id="ref-5"></a>**[5]** R. C. Martin, *Agile Software Development, Principles, Patterns, and Practices*, Prentice Hall, 2002. ISBN-13: `978-0135974445`. *(Chủ yếu cho LSP, OCP, DIP — bạn xác nhận đã đọc ở báo cáo trước.)*
- <a id="ref-6"></a>**[6]** J. Bloch, *Effective Java*, 3rd ed., Addison-Wesley, 2017/2018. ISBN-13: `978-0-13-468599-1`. *(Item 18: Favor composition over inheritance — cần bạn tự mở đọc & đánh dấu `[x]` trong `AI_using_log.md` trước khi đưa chính thức vào báo cáo.)*
- <a id="ref-7"></a>**[7]** L. Mikhajlov and E. Sekerinski, "A Study of the Fragile Base Class Problem," *ECOOP '98 — Object-Oriented Programming*, Springer LNCS Vol. 1445, pp. 355–382, 1998. DOI: `10.1007/BFb0054099`. *(Cần tự mở đọc & đánh dấu `[x]` trước khi chốt vào báo cáo.)*
- <a id="ref-8"></a>**[8]** B. H. Liskov and J. M. Wing, "A Behavioral Notion of Subtyping," *ACM Transactions on Programming Languages and Systems (TOPLAS)*, Vol. 16, No. 6, pp. 1811–1841, 1994. DOI: `10.1145/197320.197383`. *(Cần tự mở đọc & đánh dấu `[x]` nếu giữ trích dẫn trực tiếp.)*
