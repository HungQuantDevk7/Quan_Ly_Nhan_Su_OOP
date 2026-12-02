# Hệ thống Quản lý & Tính lương Nhân sự (C++ / OOP)

Đồ án môn học **Lập trình hướng đối tượng (Object-Oriented Programming)** xây dựng chương trình quản lý danh sách và tính lương cho hai nhóm nhân sự trong công ty (**Nhân viên văn phòng** và **Nhân viên sản xuất**), áp dụng đầy đủ các nguyên lý cốt lõi của OOP và thư viện chuẩn C++ (STL).

---

## 1. Bài toán & Quy tắc nghiệp vụ

Chương trình quản lý thông tin chung của mỗi nhân viên (`Họ tên`, `Ngày sinh`, `Lương`) và phân loại cách tính thu nhập theo từng vị trí:

* **Nhân viên văn phòng (`VanPhong`):**
  $$\text{Lương} = \text{Số ngày làm việc} \times 100.000\text{ VNĐ}$$
* **Nhân viên sản xuất (`SanXuat`):**
  $$\text{Lương} = \text{Lương căn bản} + (\text{Số sản phẩm} \times 5.000\text{ VNĐ})$$

### Các chức năng chính
1. Nhập và quản lý danh sách hỗn hợp gồm nhiều loại nhân viên.
2. Tự động tính và cập nhật lương cho từng nhân viên theo nghiệp vụ riêng.
3. Xuất thông tin chi tiết danh sách toàn bộ nhân viên.
4. Tính tổng quỹ lương công ty phải chi trả.
5. Truy vấn điều kiện:
   * Tìm **nhân viên sản xuất có mức lương thấp nhất**.
   * Tìm **nhân viên văn phòng có tuổi cao nhất**.
6. Sắp xếp danh sách nhân viên theo thứ tự **lương giảm dần**.

---

## 2. Kiến trúc thiết kế hướng đối tượng

Hệ thống được tổ chức theo cấu trúc phân cấp lớp:

* **`NhanVien` (Abstract Base Class):** Lớp cơ sở trừu tượng chứa các thuộc tính chung (`ten`, `ngaysinh`, `luong`), hàm thuần ảo `TinhLuong() = 0`, các phương thức ảo `Nhap()`, `Xuat()` và `virtual ~NhanVien()` để đảm bảo giải phóng bộ nhớ an toàn.
* **`VanPhong` & `SanXuat` (Derived Classes):** Kế thừa từ `NhanVien` và ghi đè (`override`) các phương thức nhập, xuất, tính lương tương ứng.
* **`ListNhanVien` (Manager Class):** Quản lý danh sách con trỏ đối tượng `std::vector<NhanVien*>`, xử lý đa hình động (`dynamic_cast`), sắp xếp bằng biểu thức `lambda` với `std::sort` và thu hồi bộ nhớ tự động trong hàm hủy (`~ListNhanVien()`).

> *(Gợi ý: Bạn có thể tải ảnh sơ đồ lớp UML lên thư mục repo và chèn vào đây bằng cú pháp `![Sơ đồ UML](ten-file-anh.png)`)*

---

## 3. Cấu trúc thư mục

```text
├── Code.cpp                   # Mã nguồn chính cài đặt các lớp và chương trình kiểm thử
├── Quan_Ly_Nhan_Su_OOP.docx   # Tài liệu đề bài và sơ đồ thiết kế UML
└── README.md                  # Tài liệu giới thiệu dự án
```

---

## 4. Hướng dẫn biên dịch và chạy chương trình

Yêu cầu trình biên dịch hỗ trợ chuẩn **C++11** trở lên (như `g++`, `clang++` hoặc MSVC).

```bash
# Biên dịch mã nguồn
g++ -std=c++11 Code.cpp -o quan_ly_nhan_su

# Chạy chương trình (Linux / macOS)
./quan_ly_nhan_su

# Chạy chương trình (Windows)
quan_ly_nhan_su.exe
```

---

## 5. Điểm nhấn kỹ thuật
* **Đa hình & Trừu tượng hóa:** Tách biệt giao diện chung ở lớp cha và hành vi tính lương riêng biệt ở từng lớp con.
* **Quản lý bộ nhớ động an toàn:** Kết hợp con trỏ lớp cơ sở với `virtual destructor` trong `ListNhanVien` để tránh rò rỉ bộ nhớ (`memory leak`).
* **Ứng dụng C++ STL:** Sử dụng `std::vector`, `std::string`, `std::sort` cùng hàm `lambda` để xử lý và sắp xếp dữ liệu gọn gàng.