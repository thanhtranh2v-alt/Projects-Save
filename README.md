# Projects-Save

Các project C++ đã lưu trong repository.

## Project quản lý máy tính

File chính: `Project-Quan-Ly-May-Tinh.cpp`

Compile và chạy trên Linux/macOS:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic Project-Quan-Ly-May-Tinh.cpp -o project_may_tinh
./project_may_tinh
```

Compile và chạy trên Windows (MinGW):

```bash
g++ -std=c++17 -Wall -Wextra -pedantic Project-Quan-Ly-May-Tinh.cpp -o project_may_tinh.exe
project_may_tinh.exe
```

Các vấn đề đã được xử lý:
- Sửa lỗi include và hỗ trợ hệ điều hành Linux/macOS/Windows.
- Không ghi trực tiếp object hoặc con trỏ ra file nhị phân.
- Có header, giới hạn kích thước danh sách/chuỗi và kiểm tra lỗi đọc.
- Chặn trùng mã máy, trùng mã khách hàng và đơn bán với mã không tồn tại.
- Không thoát chương trình khi tìm thấy hay không tìm thấy máy tính.
