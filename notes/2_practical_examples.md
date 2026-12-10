<!-- Ghi chú chuyển từ Notion (PART 2) | Đối chiếu chuẩn hình thức theo project_report_tk.md & GEMINI.md -->

## Part 2 – Practical Examples

Nhằm đơn giản hóa và tập trung vào các vấn đề trọng tâm của OOP, các kịch bản dưới đây bỏ qua các vấn đề của các hệ thống ngoại vi như I/O, UI hoặc tương tự.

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

> **Mở rộng — Đánh đổi khi thiết kế thực thể `Citizen`:** Thực chất đối tượng `citizen` có hai cách triển khai khác nhau là `(1)` kết hợp class `Citizen` và `enum class CitizenGroup` để phân loại, hoặc `(2)` dùng `abstract class` `ICitizen` làm *interface* với 3 *subclasses* tương ứng phân nhóm ưu tiên. Việc hệ thống được triển khai theo hướng nào dựa trên suy luận về đánh đổi thực tế như sau.
>
> Dù vẫn vận hành theo thời gian thực, đặc thù hệ thống công không thường tiếp nhận các thay đổi trạng thái diễn ra liên tục theo từng mili-giây như game; trong bài toán này, phạm vi ta xét là từng lượt đi đã được xác định danh tính từ trước (theo Giả định 3), không thể có chuyện một hành khách vừa lên xe buýt là sinh viên, 20 phút sau lên metro đã trở thành người lớn tuổi. Theo hướng suy luận đó, triển khai cách `(2)` thể hiện rõ ràng sự phân nhóm của công dân.
>
> Thế nhưng hệ thống vẫn được triển khai theo cách `(1)` là bởi hệ thống công là một hệ thống vận hành liên tục dài hạn, và với khoảng thời gian đủ dài, một công dân sẽ dần thay đổi nhóm ưu tiên mà người đó thuộc về. Việc lưu nhóm ưu tiên thành một thuộc tính như cách `(1)` ngược lại giúp bảo toàn tối đa danh tính của công dân, giảm thiểu chi phí quản lý. Hơn nữa, cách tách lớp của `(2)` sẽ tạo ra 3 *subclasses* gần như rỗng, chỉ đóng vai trò xác định đối tượng ưu tiên, phạm phải lỗi *over-engineering* thường thấy khi ta cố gắng tối ưu hóa một hệ thống quá mức.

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

![Console output thật của thiết kế Inheritance cho HCMC Public Transit](../report/Ảnh/Console_output_P2_Inheritance.png)

*Hình 7. Kết quả thực thi thực tế của chương trình minh họa thiết kế `Inheritance-based` (`inheritance_demo.exe`).*

![Console output thật của thiết kế Composition cho HCMC Public Transit](../report/Ảnh/Console_output_P2_Composition.png)

*Hình 8. Kết quả thực thi thực tế của chương trình minh họa thiết kế `Composition-based` (`composition_demo.exe`).*

Kết quả thực thi cho thấy cả hai thiết kế đều cho cùng tổng quyết toán cơ sở (`TOTAL SETTLEMENT`: hành khách trả `25000` VND, thành phố trợ giá `35000` VND trên 6 lượt đi chuẩn), đồng thời bản `Composition` minh họa thêm được việc cập nhật hạng công dân của `Tran Thi B` từ `Student` (`10000` / `10000` VND) sang `Adult` (`20000` / `0` VND) ngay trên cùng đối tượng `Citizen` và hoán đổi chính sách trợ giá xe buýt tại *run-time* từ `[BUS] Full subsidy` (`0` / `7000` VND) sang `[MRT] Percent subsidy` (`7000` / `0` VND).

---

Nhìn xuyên suốt cả 3 kịch bản trải trên 3 lĩnh vực khác nhau — từ hành vi độc lập đổi liên tục (`Game Character`), bọc tính năng và tách hạ tầng kiểm thử (`File Storage`), đến 3 chủ thể tương tác chéo có kiểm chứng C++ (`HCMC Public Transit`) — quyết định chọn `Composition` hay `Inheritance` phụ thuộc trực tiếp vào chiều biến thiên và mức độ thay đổi của nghiệp vụ.

<!-- TODO: Chuyển tiếp sang Part 3 – Design Problems and Refactoring. -->

---

## Tài liệu Tham khảo (đã trích dẫn trong ghi chú này)

- <a id="ref-3"></a>**[3]** G. Meszaros, *xUnit Test Patterns: Refactoring Test Code*, Addison-Wesley Professional, 2007. ISBN-13: `978-0131495050`. *(Đã đối chiếu trong ghi chú: Ch. 23, Test Double Patterns.)*
- <a id="ref-4"></a>**[4]** M. C. Feathers, *Working Effectively with Legacy Code*, Prentice Hall, 2004. ISBN-13: `978-0131177055`. *(Đã đối chiếu trong ghi chú: Part I, Ch. 4, The Seam Model.)*
