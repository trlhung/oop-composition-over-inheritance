# Nhật ký sử dụng AI (AI Usage Log)

- **Đồ án:** Composition over Inheritance (Phương pháp Lập trình hướng đối tượng — `CSC1003`, Lớp `25CTT5`)
- **Sinh viên:** Trần Lê Hưng — **MSSV:** `25120332`
- **Công cụ AI sử dụng:** Antigravity (trợ lý AI trong IDE)
- **Mục đích:** Ghi lại minh bạch quá trình sử dụng AI làm công cụ research/cố vấn, tách biệt rõ phần công sức tự thực hiện của sinh viên và hỗ trợ tổng hợp mục **AI Use Statement** cuối báo cáo.

---

## Tổng hợp kiểm chứng Nguồn tham khảo (Reference Verification Tracker)

> Mọi nguồn AI gợi ý đều phải được sinh viên **tự mở đọc và xác minh** trước khi trích dẫn vào báo cáo (yêu cầu đề bài: ≥ 6 nguồn, trong đó ≥ 2 nguồn uy tín).

| # | Tác giả / Tiêu đề / Năm | URL hoặc ISBN | Loại nguồn | Trạng thái tự kiểm chứng |
|---|---|---|---|---|
| 1 | E. Gamma, R. Helm, R. Johnson, and J. Vlissides — *Design Patterns: Elements of Reusable Object-Oriented Software* (1994) | ISBN: `0-201-63361-2` | Book (Authoritative) | `[x]` Đã tự mở đọc & xác nhận *(Ch. 1: Sec. 1.1 p. 3; Sec. 1.6 pp. 15, 17–20)* |
| 2 | S. Meyers — *Effective C++: 55 Specific Ways to Improve Your Programs and Designs*, 3rd ed. (2005) | ISBN: `0-321-33487-6` | Book (Authoritative) | `[x]` Đã tự mở đọc & xác nhận *(Ch. 6: Item 32 p. 150; Item 38)* |
| 3 | G. Meszaros — *xUnit Test Patterns: Refactoring Test Code* (2007) | ISBN-13: `978-0131495050` | Book (Authoritative) | `[x]` Đã tự mở đọc & xác nhận *(Ch. 23, Test Double Patterns)* |
| 4 | M. C. Feathers — *Working Effectively with Legacy Code* (2004) | ISBN-13: `978-0131177055` | Book (Authoritative) | `[x]` Đã tự mở đọc & xác nhận *(Part I, Ch. 4, The Seam Model)* |
| 5 | R. C. Martin — *Agile Software Development, Principles, Patterns, and Practices* (2002) | ISBN-13: `978-0135974445` | Book (Authoritative) | `[x]` Đã tự mở đọc & xác nhận *(Sinh viên xác nhận đã đọc ở báo cáo trước; dùng cho LSP, OCP, DIP)* |
| 6 | J. Bloch — *Effective Java*, 3rd ed. (2017 / copyright 2018) | ISBN-13: `978-0-13-468599-1` | Book (Authoritative) | `[x]` Đã tự mở đọc & xác nhận *(Part 3 & Part 4 — Item 18)* |
| 7 | L. Mikhajlov & E. Sekerinski — *"A Study of the Fragile Base Class Problem"* (1998) | DOI: `10.1007/BFb0054099` | Peer-reviewed Paper (ECOOP '98) | `[x]` Đã tự mở đọc & xác nhận *(Mục 3.1.2 — Fragile Base Class Problem)* |
| 8 | B. H. Liskov & J. M. Wing — *"A Behavioral Notion of Subtyping"* (1994) | DOI: `10.1145/197320.197383` | Peer-reviewed Paper (ACM TOPLAS) | `[x]` Đã tự mở đọc & xác nhận *(Mục 3.1.1 — LSP)* |
| 9 | B. Stroustrup and H. Sutter — *C++ Core Guidelines* | https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines | Official Language Docs | `[ ]` Chưa mở đọc *(tùy chọn bổ sung; chưa trích dẫn trong bản báo cáo hiện tại)* |

---

## Nhật ký theo phiên làm việc (Session Log)

### Phiên #01 — `2026-12-01 19:00`
- **Phạm vi / Mục đề bài:** Thiết lập workspace & quy chuẩn liêm chính học thuật
- **Phần sinh viên tự thực hiện:**
  - Đọc kỹ yêu cầu đề bài trong `Composition_over_inheritance_assignment.md`, xác định lộ trình nghiên cứu (Notion → `notes/` → `report/` → LaTeX/PDF) và phê duyệt bộ quy tắc quản trị AI cho workspace.
- **Phần AI hỗ trợ:**
  - Hỗ trợ biên soạn bộ quy tắc quản trị workspace (`GEMINI.md`) và mẫu nhật ký theo dõi sử dụng AI (`AI_using_log.md`) bám sát yêu cầu liêm chính học thuật của đề bài.
- **File workspace bị tác động (theo yêu cầu cụ thể):** `GEMINI.md`, `AI_using_log.md`
- **Nguồn AI gợi ý trong phiên:** Không có.
- **Xác nhận tuân thủ quy tắc:**
  - `[x]` Không tự ý chỉnh sửa file workspace khi chưa có yêu cầu.
  - `[x]` Không viết hộ bài phân tích (Part 1–4) hay toàn bộ mã nguồn; không giả lập console output.
  - `[x]` Không sử dụng AI cho Part 5 (Personal Conclusion).

### Phiên #02 — `2026-12-07 16:15–16:28`
- **Phạm vi / Mục đề bài:** Introduction & Part 1.1 (`Inheritance`)
- **Phần sinh viên tự thực hiện:**
  - Tự đọc và chụp đối chiếu *Design Patterns* (Ch. 1, Sec. 1.1 p. 3; Sec. 1.6 pp. 15, 17–19) và *Effective C++* (Ch. 6, Item 32, p. 150) trên Notion (*Phase 1 - Research & Notes*).
  - Tự diễn đạt phần Giới thiệu, phân biệt *Type/Class* và *Interface Inheritance/Class Inheritance*, nội dung mục `1.1.1` – `1.1.4` (kèm ví dụ `Student` `IS-A` `Person` và bẫy trực giác `Square`/`Rectangle`), sau đó rà soát và duyệt bản chuyển định dạng.
- **Phần AI hỗ trợ:**
  - Chuẩn hóa hình thức từ ghi chú Notion sang Markdown chuẩn báo cáo tại `notes/01_introduction_and_inheritance.md` (không viết thêm nội dung phân tích mới), khởi tạo khung bản nháp `report/report_draft_v1.md` theo mẫu `tk Latex/project_report_tk.md` và cập nhật quy chuẩn trình bày vào `GEMINI.md`.
- **File workspace bị tác động (theo yêu cầu cụ thể):** `notes/01_introduction_and_inheritance.md` *(đổi tên ở Phiên #04)*, `report/report_draft_v1.md`, `GEMINI.md`
- **Nguồn AI gợi ý trong phiên:**
  - `[x]` E. Gamma et al., *Design Patterns*, 1994, ISBN `0-201-63361-2` — *(đã tự mở đọc & xác nhận)*.
  - `[x]` S. Meyers, *Effective C++*, 3rd ed., 2005, ISBN `0-321-33487-6` — *(đã tự mở đọc & xác nhận)*.
- **Xác nhận tuân thủ quy tắc:**
  - `[x]` Không tự ý chỉnh sửa file workspace khi chưa có yêu cầu.
  - `[x]` Không viết hộ bài phân tích (Part 1–4) hay toàn bộ mã nguồn; không giả lập console output.
  - `[x]` Không sử dụng AI cho Part 5 (Personal Conclusion).

### Phiên #03 — `2026-12-07 16:50`
- **Phạm vi / Mục đề bài:** Part 1.2 (`Composition`) — Định hướng nghiên cứu & tra cứu nguồn
- **Phần sinh viên tự thực hiện:**
  - Chủ động khởi động giai đoạn nghiên cứu mục 1.2, đối chiếu khung câu hỏi đề bài để tự đọc giáo trình và tổng hợp ghi chú trên Notion.
- **Phần AI hỗ trợ:**
  - Gợi ý khung 4 câu hỏi trọng tâm khớp đề bài cho mục 1.2, giải thích khái niệm mức tổng quan (*black-box reuse*, *binding time*, `HAS-A` vs. `is-implemented-in-terms-of`, `Delegation` vs. `Forwarding`, kèm mặt đánh đổi) và đề xuất 4 nguồn học thuật đã kiểm chứng thông tin thư mục để sinh viên tự mở đọc.
- **File workspace bị tác động (theo yêu cầu cụ thể):** Không có *(chế độ chỉ đọc)*.
- **Nguồn AI gợi ý trong phiên:**
  - `[x]` E. Gamma et al., *Design Patterns*, 1994, ISBN `0-201-63361-2` (Ch. 1, Sec. 1.6, pp. 18–22) — *(đã tự mở đọc & xác nhận ở Phiên #04)*.
  - `[x]` S. Meyers, *Effective C++*, 3rd ed., 2005, ISBN `0-321-33487-6` (Ch. 6, Item 38) — *(đã tự mở đọc & xác nhận ở Phiên #04)*.
  - `[ ]` J. Bloch, *Effective Java*, 3rd ed., 2017/2018, ISBN-13 `978-0-13-468599-1` (Item 18) — *(chưa mở đọc)*.
  - `[ ]` B. Stroustrup & H. Sutter, *C++ Core Guidelines*, https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines (C.120, C.121, C.129) — *(chưa mở đọc)*.
- **Xác nhận tuân thủ quy tắc:**
  - `[x]` Không tự ý chỉnh sửa file workspace khi chưa có yêu cầu.
  - `[x]` Không viết hộ bài phân tích (Part 1–4) hay toàn bộ mã nguồn; không giả lập console output.
  - `[x]` Không sử dụng AI cho Part 5 (Personal Conclusion).

### Phiên #04 — `2026-12-08 16:20–16:25`
- **Phạm vi / Mục đề bài:** Part 1.2 (`Composition`) — Chuẩn hóa ghi chú, tích hợp vào bản nháp báo cáo & cập nhật nhật ký AI
- **Phần sinh viên tự thực hiện:**
  - Tự đọc *Design Patterns* (Ch. 1, Sec. 1.6, pp. 19–20) và *Effective C++* (Ch. 6, Item 38), tự viết đầy đủ nội dung mục 1.2 trên Notion (gồm ví dụ `Hero`/`Attack` cho định nghĩa động tại *run-time*, ví dụ `Person` cho `HAS-A`, ví dụ `Window`/`Rectangle` cho `Delegation`, và mã nguồn C++ `Set<T>` cài đặt dựa trên `std::list<T>` cho `is-implemented-in-terms-of`).
  - Đối chiếu khái niệm `Composition` trong C++ qua phiên hỏi phụ (*Side question*), trực tiếp đọc và phê duyệt `notes/1_2_composition.md` trước khi cho phép đưa vào báo cáo.
- **Phần AI hỗ trợ:**
  - Đổi tên `notes/01_introduction_and_inheritance.md` thành `notes/Introduction_and_1_1_inheritance.md` theo yêu cầu.
  - Chuyển đổi ghi chú mục 1.2 của sinh viên từ Notion sang định dạng báo cáo chuẩn tại `notes/1_2_composition.md` (chỉ tổ chức/chuẩn hóa văn phong và sửa lỗi đánh máy nhỏ, không tự viết thêm phân tích mới).
  - Sau khi sinh viên duyệt, tích hợp nội dung 1.2 vào `report/report_draft_v1.md` (cập nhật Mục lục và đối chiếu tài liệu tham khảo `[1]`, `[2]`) và cập nhật `AI_using_log.md`.
- **File workspace bị tác động (theo yêu cầu cụ thể):** `notes/Introduction_and_1_1_inheritance.md`, `notes/1_2_composition.md`, `report/report_draft_v1.md`, `AI_using_log.md`
- **Nguồn AI gợi ý trong phiên:** Không có nguồn mới *(trích dẫn 2 nguồn sinh viên đã tự mở đọc & xác nhận)*.
- **Xác nhận tuân thủ quy tắc:**
  - `[x]` Không tự ý chỉnh sửa file workspace khi chưa có yêu cầu.
  - `[x]` Không viết hộ bài phân tích (Part 1–4) hay toàn bộ mã nguồn; không giả lập console output.
  - `[x]` Không sử dụng AI cho Part 5 (Personal Conclusion).

### Phiên #05 — `2026-12-09 12:06–12:25`
- **Phạm vi / Mục đề bài:** Hoàn tất Part 1 (`1.3` & `1.4`), tạo bản xem trước LaTeX, cập nhật nhật ký AI & commit lên Git
- **Phần sinh viên tự thực hiện:**
  - Tự đọc *xUnit Test Patterns* (Ch. 23, Test Double Patterns) và *Working Effectively with Legacy Code* (Part I, Ch. 4, The Seam Model), tự biên soạn bảng so sánh 6 tiêu chí (mục `1.3`) và phần phân tích nguyên lý `Composition over Inheritance` (mục `1.4`) trên Notion.
  - Trực tiếp rà soát và để lại 2 góp ý chỉnh sửa trên `notes/1_3_and_1_4_comparison_and_principle.md` (tách 2 mặt trong mỗi ô bảng thành 2 đoạn để dễ đọc, lược bỏ trích dẫn lặp lại ở mục `1.4`), quyết định bỏ phần `Tóm tắt` khỏi bản nháp, và yêu cầu xuất kịch bản LaTeX xem trước kèm commit lên repository.
- **Phần AI hỗ trợ:**
  - Chuyển đổi ghi chú mục `1.3` và `1.4` sang `notes/1_3_and_1_4_comparison_and_principle.md`, tra cứu xác minh nhà xuất bản cho 2 đầu sách mới (`[3]` Addison-Wesley Professional, `[4]` Prentice Hall), áp dụng 2 góp ý của sinh viên và tích hợp vào `report/report_draft_v1.md` (kèm bỏ mục `Tóm tắt` theo yêu cầu).
  - Tạo bản xem trước LaTeX tại `report/latex/main.tex` (kèm `report/latex/assets/logo.png`) bám sát khung định dạng mẫu từ `tk Latex/main.tex` mà không tự viết thêm nội dung học thuật, giữ nguyên vùng chờ cho `Part 2–5`.
  - Cập nhật `AI_using_log.md` và thực hiện `git commit`/`git push` các tệp thuộc đồ án theo yêu cầu.
- **File workspace bị tác động (theo yêu cầu cụ thể):** `notes/1_3_and_1_4_comparison_and_principle.md`, `report/report_draft_v1.md`, `report/latex/main.tex`, `report/latex/assets/logo.png`, `AI_using_log.md`
- **Nguồn AI gợi ý trong phiên:** Không có nguồn mới *(đối chiếu thông tin nhà xuất bản cho 2 nguồn sinh viên đã đọc là Meszaros 2007 và Feathers 2004)*.
- **Xác nhận tuân thủ quy tắc:**
  - `[x]` Không tự ý chỉnh sửa file workspace khi chưa có yêu cầu.
  - `[x]` Không viết hộ bài phân tích (Part 1–4) hay toàn bộ mã nguồn; không giả lập console output.
  - `[x]` Không sử dụng AI cho Part 5 (Personal Conclusion).

### Phiên #06 — `2026-12-09 – 2026-12-10`
- **Phạm vi / Mục đề bài:** Part 2 – Practical Examples (`Game Character`, `File Storage`, `HCMC Public Transit Fare & Subsidy System`)
- **Phần sinh viên tự thực hiện:**
  - Chốt 3 lĩnh vực tách biệt cho Part 2 (`Game Character`, `File Storage`, và kịch bản tự xây dựng `HCMC Public Transit Fare & Subsidy System`).
  - Tự nghiên cứu cơ chế pháp lý và chính sách trợ giá thực tế tại TP.HCM, xác định giả định phạm vi, tự viết toàn bộ nội dung phân tích cùng 6 sơ đồ lớp Mermaid cho cả 3 kịch bản trên trang Notion `PART 2`.
  - Tự thiết kế và viết mã nguồn C++ hoàn chỉnh trong `src/part2_transit/inheritance/` và `src/part2_transit/composition/`, tự biên dịch với `g++` và chạy thực tế để lấy 2 ảnh console output.
  - Trực tiếp rà soát và duyệt bản chuẩn hóa tại `notes/2_practical_examples.md` trước khi cho phép tích hợp vào báo cáo.
- **Phần AI hỗ trợ:**
  - Phản biện kỹ thuật lựa chọn 3 kịch bản và phần *Bối cảnh* trên Notion; thực hiện chỉnh sửa nhỏ (lỗi chính tả, đánh số `(i)`–`(iii)`, làm rõ miễn phí xe buýt) trực tiếp trên trang Notion theo yêu cầu cụ thể.
  - Chuyển đổi và chuẩn hóa định dạng từ Notion sang `notes/2_practical_examples.md` (không tự viết thêm nội dung phân tích mới), trích xuất 6 tệp nguồn Mermaid vào `diagrams/`, tích hợp vào `report/report_draft_v1.md` và `report/latex/main.tex` kèm sao chép 2 ảnh console output sang `report/latex/assets/`.
  - Cập nhật `AI_using_log.md` theo yêu cầu.
- **File workspace bị tác động (theo yêu cầu cụ thể):** `notes/2_practical_examples.md`, `diagrams/fig1_game_inheritance.mmd` – `fig6_transit_composition.mmd`, `report/report_draft_v1.md`, `report/latex/main.tex`, `report/latex/assets/console_p2_inheritance.png`, `report/latex/assets/console_p2_composition.png`, `AI_using_log.md`
- **Nguồn AI gợi ý trong phiên:** Không có nguồn mới *(tái sử dụng nguồn `[3]`, `[4]` sinh viên đã tự mở đọc & xác nhận từ Part 1)*.
- **Xác nhận tuân thủ quy tắc:**
  - `[x]` Không tự ý chỉnh sửa file workspace khi chưa có yêu cầu.
  - `[x]` Không viết hộ bài phân tích (Part 1–4) hay toàn bộ mã nguồn; không giả lập console output.
  - `[x]` Không sử dụng AI cho Part 5 (Personal Conclusion).

### Phiên #07 — `2026-12-11`
- **Phạm vi / Mục đề bài:** Part 3 (`Design Problems and Refactoring`), Part 4 (`Critical Thinking and Trade-offs`), Part 5 (`Personal Conclusion` — sao chép nguyên văn), hoàn thiện Glossary, README & rút gọn bố cục LaTeX
- **Phần sinh viên tự thực hiện:**
  - Tự nghiên cứu và viết toàn bộ nội dung lý thuyết **Part 3** (`LSP Violations`, `Fragile Base Class Problem`, `Subclass Explosion`), kịch bản Refactoring `TransactionLedger` và toàn bộ 6 câu trả lời **Part 4** trên Notion.
  - Tự cài đặt toàn bộ logic nghiệp vụ C++ cho `TransactionLedger` (`BaseLedgerV1/V2`, `AuditedLedgerV1/V2`, `ILedger`, `LedgerV1/V2`, `AuditedLedger` với *forwarding*), tự biên dịch và chạy thực tế bằng `g++` để thu được 2 ảnh console output thật (`Console_output_P3_Inheritance.png`, `Console_output_P3_Composition.png`).
  - Tự viết hoàn toàn **Part 5** không sử dụng AI theo đúng quy định đề bài, đồng thời tự quyết định chuyển phần lập luận đánh đổi thực thể `Citizen` từ Part 2 xuống Part 5.
- **Phần AI hỗ trợ:**
  - Phản biện kỹ thuật và sửa các lỗi chính tả/thuật ngữ nhỏ trên Notion cho Part 3 & Part 4 (`LSP` do Barbara Liskov đề xuất, thay nguồn LogRocket sang R. C. Martin 2002, `self-use`, `Base::B()`, bổ sung 2 liên kết ví dụ sẵn có cho mục `4.2`).
  - Tạo khung boilerplate chữ ký hàm (`// TODO` rỗng) và 2 driver kiểm thử `main.cpp` trong `src/part3_transaction/`, vẽ 2 sơ đồ lớp Mermaid (`fig7`, `fig8`).
  - Chuẩn hóa Part 3 (`notes/3_design_problems_and_refactoring.md`) và Part 4 (`notes/4_and_5_critical_thinking_and_conclusion.md`), sao chép **nguyên văn 100% Part 5** từ Notion (không chỉnh sửa câu chữ hay ngữ pháp), gỡ phần lập luận `Citizen` trùng lặp khỏi Part 2, tích hợp toàn bộ vào `report/report_draft_v1.md` và `report/latex/main.tex` (kèm rút gọn đoạn mã Part 2.3 & kích thước hình để vừa mốc 25 trang), hoàn thiện bảng Glossary và tạo `README.md`.
- **File workspace bị tác động (theo yêu cầu cụ thể):** `src/part3_transaction/*`, `diagrams/fig7_transaction_inheritance.mmd`, `diagrams/fig8_transaction_composition.mmd`, `notes/2_practical_examples.md`, `notes/3_design_problems_and_refactoring.md`, `notes/4_and_5_critical_thinking_and_conclusion.md`, `report/report_draft_v1.md`, `report/latex/main.tex`, `report/latex/assets/console_p3_*.png`, `README.md`, `AI_using_log.md`
- **Nguồn AI gợi ý trong phiên:**
  - `[x]` R. C. Martin, *Agile Software Development, Principles, Patterns, and Practices*, 2002, ISBN-13 `978-0135974445` — *(sinh viên xác nhận đã đọc ở báo cáo trước)*.
  - `[x]` L. Mikhajlov & E. Sekerinski, *"A Study of the Fragile Base Class Problem"*, 1998, DOI `10.1007/BFb0054099` — *(đã tự mở đọc & xác nhận)*.
  - `[x]` B. H. Liskov & J. M. Wing, *"A Behavioral Notion of Subtyping"*, 1994, DOI `10.1145/197320.197383` — *(đã tự mở đọc & xác nhận)*.
  - `[x]` J. Bloch, *Effective Java*, 3rd ed., Item 18 — *(đã tự mở đọc & xác nhận)*.
- **Xác nhận tuân thủ quy tắc:**
  - `[x]` Không tự ý chỉnh sửa file workspace khi chưa có yêu cầu.
  - `[x]` Không viết hộ bài phân tích (Part 1–4) hay toàn bộ mã nguồn; không giả lập console output.
  - `[x]` Không sử dụng AI cho Part 5 (Personal Conclusion — chỉ sao chép nguyên văn từ bài sinh viên tự viết trên Notion).

---

## Nháp tổng hợp AI Use Statement (dùng khi hoàn thành báo cáo)

> Mẫu bắt buộc đặt ở cuối báo cáo theo `Composition_over_inheritance_assignment.md` (sẽ chốt câu chữ sau khi hoàn tất toàn bộ Part 1 – Part 5 và mã nguồn):

```text
I used AI tools for this assignment.
Tools used: Antigravity
How I used them (1-3 sentences): I used Antigravity to suggest academic references, critique my Notion drafts and C++ designs, generate minimal boilerplate/test drivers for Part 3, and format my own notes into Markdown and LaTeX. I verified all cited sources, implemented the core C++ logic myself, and compiled and ran all submitted programs.
I checked all references and ran all submitted code. Part 5 is my own writing.
Name / Student ID / Date: Trần Lê Hưng / 25120332 / 2026-12-11
```
