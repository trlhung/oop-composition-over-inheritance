<!-- Ghi chú chuyển từ Notion (PART 4 & 5) | Đối chiếu chuẩn hình thức theo project_report_tk.md & GEMINI.md -->

## Part 4 – Critical Thinking and Trade-offs

### 4.1. `Composition` có luôn tốt hơn `Inheritance` không?

Trong xuyên suốt báo cáo này, phần lớn các ví dụ đối chiếu giữa thiết kế `Inheritance-based` và `Composition-based` đều đi theo hướng dùng `Composition` để khắc phục các hạn chế của `Inheritance`. Tuy nhiên, sau mỗi lần tái cấu trúc thiết kế, dễ thấy việc giải quyết các nhược điểm của `Inheritance` luôn đòi hỏi `Composition` phải trả giá bằng những đánh đổi nhất định.

Vì vậy, dù nguyên lý là *Composition over Inheritance*, quan điểm cho rằng **`Composition` luôn tốt hơn `Inheritance`** là hoàn toàn sai lệch. Mọi phương pháp và nguyên lý thiết kế đều gắn với điều kiện áp dụng cụ thể; tùy vào ràng buộc bài toán, đặc thù dữ liệu đầu vào và mức độ biến động của logic nghiệp vụ mà một hướng tiếp cận sẽ phù hợp hơn hướng còn lại. Trong các hệ thống phần mềm thực tế gồm nhiều phân hệ nghiệp vụ độc lập, lập trình viên thường phối hợp đồng thời nhiều cơ chế và nguyên lý để đạt cân bằng tốt nhất. Chẳng hạn, với trò chơi nhập vai (RPG) nơi nhân vật thay đổi hành vi liên tục trong thời gian ngắn, `Composition` mang lại ưu thế rõ rệt; ngược lại, với các mini-game (như cờ caro, trò chơi bài) có quy tắc nhất quán và cố định, việc tổ chức qua một cây `Inheritance` nông lại thuận tiện, đơn giản và trực quan hơn.

### 4.2. Những nhược điểm của `Composition`

Khi lựa chọn thiết kế dựa trên `Composition`, hệ thống cần chấp nhận bốn nhóm hạn chế chính sau:

- **`Forwarding` boilerplate:** Đặc thù của `Composition` đòi hỏi phải dự trù và cài đặt các `interface` cùng nhiều phương thức chuyển tiếp không trực tiếp thuộc về logic nghiệp vụ chính, làm tăng chi phí thiết kế và độ dài mã nguồn ban đầu (ví dụ: lớp `AuditedLedger` ở mục 3.2 phải viết tay các hàm chuyển tiếp `getCount()`, `getTotalAmount()` và `clear()` sang `inner`).
- **Khó đọc luồng thực thi tĩnh:** Hệ thống gồm nhiều đối tượng nhỏ kết nối qua `interface`, nên hành vi thực tế chỉ được xác định tại *run-time*, gây khó khăn khi truy vết mã nguồn tĩnh và làm *call stack* sâu hơn lúc gỡ lỗi [[1]](#ref-1). Điều này thể hiện rõ khi truy vết chuỗi bọc `DocumentManager` → `CompressionStorage` → `EncryptionStorage` → `CloudStorage` ở mục 2.2: trên mã nguồn tĩnh chỉ thấy lời gọi `IStorage::save()`, phải kiểm tra cách lắp ráp tại *run-time* mới xác định được thứ tự bọc thực sự.
- **Chi phí *indirection* và quản lý vòng đời trong C++:** Việc tách thành phần kéo theo nhu cầu dùng con trỏ thông minh (`std::unique_ptr`, `std::shared_ptr`), truyền quyền sở hữu bằng `std::move`, kiểm tra `nullptr` (như `unique_ptr<ILedger> inner` và điều kiện `if (inner)` trong `AuditedLedger` ở mục 3.2), cùng chi phí cấp phát bộ nhớ và gọi hàm gián tiếp.
- **Vấn đề `self` (*SELF problem* trong `Delegation`):** Khi đối tượng được bọc bên trong cần truyền chính đối tượng bao ngoài làm *callback* hoặc tham chiếu ngược (`this`), cơ chế *wrapper* thuần túy không tự nhận biết được lớp vỏ đang bọc nó [[6]](#ref-6)].

### 4.3. Lạm dụng `Composition` có làm thiết kế phức tạp không cần thiết?

Việc lạm dụng `Composition` hoàn toàn có thể khiến kiến trúc trở nên cồng kềnh một cách không cần thiết — hiện tượng thường được gọi là *over-engineering* hoặc *over-abstraction*. Dấu hiệu điển hình là áp dụng `Composition` một cách máy móc: tách `interface` cho những hành vi vốn cố định không bao giờ thay đổi, hoặc tạo ra các lớp con, lớp bọc gần như rỗng chỉ để chuyển tiếp lời gọi qua nhiều tầng. Cách làm này vừa đội chi phí xây dựng ban đầu, vừa cản trở việc bảo trì, sửa chữa và nâng cấp về sau — đi ngược lại chính mục tiêu linh hoạt mà `Composition` hướng tới.

Trong thực tế, một hệ thống phần mềm thường được phát triển, duy trì và nâng cấp qua nhiều nhóm kỹ sư khác nhau theo thời gian; một thiết kế trừu tượng hóa quá mức sẽ làm tăng chi phí đọc hiểu và nâng cao rủi ro phát sinh lỗi cho các đội ngũ kế thừa. Trong kịch bản `HCMC Public Transit` ở mục 2.3, nếu tách thực thể `Citizen` thành một `abstract interface` `ICitizen` với 3 lớp con gần như rỗng chỉ để phân loại nhóm ưu tiên thay vì lưu bằng thuộc tính `enum class CitizenGroup`, thiết kế sẽ rơi đúng vào lỗi *over-engineering* này. Do đó, cần dự trù đúng mức độ biến thiên thực tế trước khi quyết định tách lớp trừu tượng.

### 4.4. Khi nào `Inheritance` là lựa chọn thiết kế phù hợp?

Cần phân biệt hai vai trò của `Inheritance` để đánh giá đúng phạm vi áp dụng: thứ nhất, **`interface inheritance`** gần như luôn cần thiết nhằm hiện thực hóa `Polymorphism` và đóng vai trò nền tảng cho chính `Composition` [[1]](#ref-1)]. Thứ hai, **`class inheritance`** (`implementation inheritance`) vẫn là lựa chọn hợp lý và gọn nhẹ khi bài toán thỏa đồng thời các điều kiện sau:

- **Quan hệ `IS-A` hành vi bền vững:** Tồn tại quan hệ `IS-A` thật sự về mặt hành vi và tuân thủ chặt chẽ `LSP` [[5]](#ref-5)], tránh bẫy trực giác hình học như `Square : public Rectangle`.
- **Phân cấp nông và nằm trong cùng phạm vi kiểm soát:** Cây kế thừa có độ sâu nhỏ, các lớp nằm trong cùng một *module* hoặc cùng nhóm phát triển quản lý, và `parent class` được thiết kế, tài liệu hóa chủ đích cho việc mở rộng [[6]](#ref-6)].
- **Áp dụng cho mẫu `Template Method`:** Lớp cha cố định khung thuật toán tổng quát còn lớp con chỉ ghi đè 1–2 bước biến thiên nhỏ (ví dụ: trình phân tích tệp theo khung đọc *header* → phân tích thân → đóng tệp, hoặc hệ thống phân cấp ngoại lệ `std::exception` trong C++) [[1]](#ref-1)].

### 4.5. Mối liên hệ giữa `Composition` với `Strategy` và `Decorator`

Theo Gamma et al. [[1]](#ref-1)], **`Decorator`** (*Wrapper*) có mục đích gắn thêm các trách nhiệm bổ trợ cho một đối tượng một cách linh động, đóng vai trò giải pháp thay thế linh hoạt cho việc tạo `subclass` nhằm mở rộng tính năng. Trong khi đó, **`Strategy`** (*Policy*) định nghĩa một họ các thuật toán, đóng gói từng thuật toán riêng biệt và cho phép chúng hoán đổi linh hoạt cho nhau (*interchangeable*) một cách độc lập với *client* sử dụng nó.

Về mặt cấu trúc, cả hai *design patterns* này đều kết hợp **`interface inheritance` và `object composition`** để tránh `Subclass Explosion` và cho phép thay đổi hành vi tại *run-time*. Tuy nhiên, chúng khác nhau rõ rệt về mục đích tổ chức và đi kèm các đánh đổi riêng:

- **`Strategy`:** Thiết lập quan hệ 1–1 giữa lớp ngữ cảnh (*Context*) và `IStrategy` nhằm **thay thế trọn vẹn** một thuật toán hoặc hành vi bên trong (ví dụ: `Character` đổi `IMoveBehavior` hoặc `TransitTrip` đổi `ICitySubsidyPolicy` ở Part 2). Đánh đổi của mẫu này là làm tăng số lượng lớp chiến lược và buộc *client* phải hiểu sự khác biệt giữa các chiến lược để chọn đúng đối tượng phù hợp [[1]](#ref-1)].
- **`Decorator`:** Áp dụng *recursive composition* — lớp bọc vừa cài đặt chung `interface` với đối tượng gốc, vừa giữ một tham chiếu tới chính `interface` đó để **cộng dồn trách nhiệm theo nhiều lớp** (ví dụ: `StorageDecorator` bọc nén và mã hóa quanh `CloudStorage` ở mục 2.2, hoặc `AuditedLedger` bọc quanh `ILedger` ở mục 3.2). Đánh đổi đi kèm là phát sinh nhiều đối tượng nhỏ có hình thức tương tự nhau tại *run-time* và hành vi hệ thống nhạy cảm với thứ tự bọc lớp [[1]](#ref-1)].

### 4.6. Vai trò của `Composition` đối với `OCP` và `DIP`

Theo Robert C. Martin [[5]](#ref-5)], **`Open/Closed Principle (OCP)`** quy định các thực thể phần mềm (*classes*, *modules*, *functions*...) nên mở cho việc mở rộng (*open for extension*) nhưng đóng đối với sửa đổi (*closed for modification*), tức hạn chế chỉnh sửa mã nguồn nội tại đã ổn định. Còn **`Dependency Inversion Principle (DIP)`** nêu hai quy tắc: (1) các mô-đun cấp cao không nên phụ thuộc vào các mô-đun cấp thấp mà cả hai đều nên phụ thuộc vào *abstractions*; (2) *abstractions* không nên phụ thuộc vào chi tiết cài đặt (*details*), mà chi tiết phải phụ thuộc vào *abstractions*.

Cơ chế `Composition` hỗ trợ trực tiếp cho việc tuân thủ cả hai nguyên lý này:

- **Đối với `OCP`:** Mô-đun điều phối trở nên đóng đối với sửa đổi vì các phần nghiệp vụ dễ biến thiên đã được tách rời sang các thành phần *composed*; khi cần bổ sung biến thể mới, lập trình viên chỉ cần thêm lớp mới cài đặt đúng `interface` hiện có. Chẳng hạn, trong kịch bản `HCMC Public Transit` (mục 2.3), việc bổ sung `WaterBusOperator` hay `HolidaySubsidyPolicy` hoàn toàn không đòi hỏi sửa đổi hàm `TransitTrip::calculateFare()`.
- **Đối với `DIP`:** Cả mô-đun cấp cao lẫn mô-đun cấp thấp đều cùng phụ thuộc vào một tầng trừu tượng chung (`pure abstract class`), loại bỏ sự phụ thuộc trực tiếp vào lớp cài đặt cụ thể. Khi kết hợp `Composition` với tiêm phụ thuộc (*Dependency Injection* thông qua *constructor* hoặc *setter*), nguyên lý `DIP` được chuyển hóa thành cấu trúc mã nguồn thực thi được — như `DocumentManager` và `CloudStorage` cùng phụ thuộc vào `IStorage` (mục 2.2), hay `AuditedLedger` và `LedgerV2` cùng phụ thuộc vào `ILedger` (mục 3.2).

---

<!-- Part 5 được sao chép nguyên văn 100% từ bài viết của sinh viên trên Notion, không biên tập bằng AI -->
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
