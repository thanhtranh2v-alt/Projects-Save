# Projects-Save

## Project quản lý máy tinh

File chính: `Project-Quan-Ly-May-Tinh.cpp`

Code đã được format theo từng phần rõ ràng:

- Khai báo include và namespace riêng.
- Mỗi lớp có private, public, constructor và getter riêng.
- Mỗi hàm được xuống dòng, có dấu ngoặc riêng.
- Mỗi câu lệnh và điều kiện quan trọng được viết riêng dòng.
- Phần ghi và đọc file có kiểm tra dữ liệu.
- Phần menu được tách thành từng hàm riêng.

## Compile

Trên Linux/macOS:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic Project-Quan-Ly-May-Tinh.cpp -o project_may_tinh
./project_may_tinh
```

Trên Windows voi MinGW:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic Project-Quan-Ly-May-Tinh.cpp -o project_may_tinh.exe
project_may_tinh.exe
```
