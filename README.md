# Composition over Inheritance — OOP Assignment

- **Học phần:** Phương pháp Lập trình hướng đối tượng (`CSC1003`)
- **Lớp:** `25CTT5` — Khoa Công nghệ Thông tin, Trường Đại học Khoa học Tự nhiên, ĐHQG - TP.HCM
- **Giảng viên hướng dẫn:** Trần Duy Thảo
- **Sinh viên thực hiện:** Trần Lê Hưng — **MSSV:** `25120332`

---

## Cấu trúc thư mục

- `src/part2_transit/` — Mã nguồn C++17 cho Kịch bản 3 ở Part 2 (*HCMC Public Transit Fare & Subsidy System*):
  - `inheritance/` — Thiết kế kế thừa 6 lớp lá ở tầng đáy (`inheritance_design.hpp`, `inheritance_design.cpp`, `main.cpp`).
  - `composition/` — Thiết kế kết hợp 3 chủ thể `Citizen`, `ITransitOperator`, `ICitySubsidyPolicy` (`components.hpp`, `components.cpp`, `TransitTrip.hpp`, `main.cpp`).
- `src/part3_transaction/` — Mã nguồn C++17 cho bài Refactoring ở Part 3 (*Fragile Base Class Problem — `TransactionLedger`*):
  - `inheritance/` — Minh họa lỗi ghi nhận gấp đôi (*double-counting*) do cơ chế *self-use* khi nâng cấp lớp cơ sở (`transaction_inheritance.hpp`, `transaction_inheritance.cpp`, `main.cpp`).
  - `composition/` — Thiết kế refactor bằng interface `ILedger`, `unique_ptr<ILedger>` và *forwarding* (`transaction_composition.hpp`, `transaction_composition.cpp`, `main.cpp`).
- `diagrams/` — Mã nguồn sơ đồ lớp Mermaid (`fig1`–`fig8`).
- `notes/` — Ghi chú chuẩn hóa từng phần của báo cáo.
- `report/` — Bản nháp Markdown (`report_draft_v1.md`), ảnh console output thật (`Ảnh/`), và mã nguồn LaTeX (`latex/main.tex`).
- `AI_using_log.md` — Nhật ký sử dụng AI và theo dõi kiểm chứng tài liệu tham khảo.

---

## Yêu cầu môi trường

- Trình biên dịch hỗ trợ **C++17** (ví dụ `g++` thuộc MinGW-w64 / GCC 7+ hoặc Clang).
- Để biên dịch báo cáo PDF từ `report/latex/main.tex`: TeX Live / MiKTeX (`pdflatex` hoặc `xelatex`, chạy 2 lần để cập nhật mục lục và tham chiếu chéo).

---

## Hướng dẫn Build & Run mã nguồn C++

Đứng từ thư mục gốc repository (`d:\OOP\LT 6`), chạy các lệnh sau trên Windows PowerShell:

### 1. Part 2 — HCMC Public Transit Fare & Subsidy System

```powershell
# Thiết kế Inheritance
g++ -std=c++17 -Wall -Wextra src/part2_transit/inheritance/inheritance_design.cpp src/part2_transit/inheritance/main.cpp -o src/part2_transit/inheritance/inheritance_demo.exe
.\src\part2_transit\inheritance\inheritance_demo.exe

# Thiết kế Composition
g++ -std=c++17 -Wall -Wextra src/part2_transit/composition/components.cpp src/part2_transit/composition/main.cpp -o src/part2_transit/composition/composition_demo.exe
.\src\part2_transit\composition\composition_demo.exe
```

### 2. Part 3 — TransactionLedger (Fragile Base Class Problem & Refactoring)

```powershell
# Thiết kế Inheritance (V1 PASS, V2 FAIL do self-use)
g++ -std=c++17 -Wall -Wextra src/part3_transaction/inheritance/transaction_inheritance.cpp src/part3_transaction/inheritance/main.cpp -o src/part3_transaction/inheritance/inheritance_ledger.exe
.\src\part3_transaction\inheritance\inheritance_ledger.exe

# Thiết kế Composition (V1 PASS, V2 PASS)
g++ -std=c++17 -Wall -Wextra src/part3_transaction/composition/transaction_composition.cpp src/part3_transaction/composition/main.cpp -o src\part3_transaction\composition\composition_ledger.exe
.\src\part3_transaction\composition\composition_ledger.exe
```
