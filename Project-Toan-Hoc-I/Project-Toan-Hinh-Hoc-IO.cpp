#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "BinaryIO.h" // Đổi tên này cho khớp với file header của bạn

using namespace std;

// =========================================================================
// CHUẨN BỊ DỮ LIỆU MẪU CHO TRƯỜNG HỢP 5 (STRUCT) & TRƯỜNG HỢP 6 (CLASS ĐA HÌNH)
// =========================================================================

// 5. Struct thuần (Chỉ chứa biến nguyên thủy: int, double, char[], bool...)
struct ToaDo {
    int x;
    int y;
    double banKinh;
};

// 6. Class kế thừa đa hình (Bắt buộc có getLoai, ghiTapTin, docTapTin)
enum LoaiHinh { HINH_TRON = 1, HINH_CHU_NHAT = 2 };

class HinhHoc {
protected:
    string mauSac;
public:
    HinhHoc(string mau = "Trang") : mauSac(mau) {}
    virtual ~HinhHoc() {}
    
    virtual LoaiHinh getLoai() const = 0; // Thư viện gọi hàm này ở writePolyList
    
    virtual void ghiTapTin(ofstream& ofs) const {
        BinaryIO::write(ofs, mauSac); // Dùng luôn thư viện để ghi thuộc tính của cha
    }
    virtual void docTapTin(ifstream& ifs) {
        BinaryIO::read(ifs, mauSac);
    }
    virtual void inThongTin() const = 0;
};

class HinhTron : public HinhHoc {
    double r;
public:
    HinhTron(string mau = "", double banKinh = 0) : HinhHoc(mau), r(banKinh) {}
    LoaiHinh getLoai() const override { return HINH_TRON; }
    
    void ghiTapTin(ofstream& ofs) const override {
        HinhHoc::ghiTapTin(ofs); // 1. Ghi phần của cha trước
        BinaryIO::write(ofs, r); // 2. Ghi phần của con sau
    }
    void docTapTin(ifstream& ifs) override {
        HinhHoc::docTapTin(ifs); // 1. Đọc phần của cha trước
        BinaryIO::read(ifs, r);  // 2. Đọc phần của con sau
    }
    void inThongTin() const override {
        cout << "  - Hinh Tron | Mau: " << mauSac << " | Ban kinh: " << r << endl;
    }
};

class HinhChuNhat : public HinhHoc {
    double dai, rong;
public:
    HinhChuNhat(string mau = "", double d = 0, double r = 0) : HinhHoc(mau), dai(d), rong(r) {}
    LoaiHinh getLoai() const override { return HINH_CHU_NHAT; }
    
    void ghiTapTin(ofstream& ofs) const override {
        HinhHoc::ghiTapTin(ofs);
        BinaryIO::write(ofs, dai);
        BinaryIO::write(ofs, rong);
    }
    void docTapTin(ifstream& ifs) override {
        HinhHoc::docTapTin(ifs);
        BinaryIO::read(ifs, dai);
        BinaryIO::read(ifs, rong);
    }
    void inThongTin() const override {
        cout << "  - Hinh Chu Nhat | Mau: " << mauSac << " | Kich thuoc: " << dai << "x" << rong << endl;
    }
};

// =========================================================================
// HÀM MAIN: DEMO ĐẦY ĐỦ 6 TRƯỜNG HỢP (GHI -> ĐỌC -> IN KIỂM TRA)
// =========================================================================
int main() {
    const string TEN_FILE = "test_full.bin";

    // =====================================================================
    // PHẦN A: GHI TẤT CẢ XUỐNG FILE
    // =====================================================================
    ofstream ofs(TEN_FILE, ios::binary); // LƯU Ý: Luôn có ios::binary
    if (!ofs) {
        cout << "Khong mo duoc file de ghi!\n";
        return 1;
    }

    // --- Trường hợp 1: Các kiểu nguyên thủy (int, double, bool, char, enum) ---
    int soNguyen = 2026;
    double soThuc = 9.75;
    bool trangThai = true;
    char kyTu = 'A';
    LoaiHinh loai = HINH_TRON;

    BinaryIO::write(ofs, soNguyen);
    BinaryIO::write(ofs, soThuc);
    BinaryIO::write(ofs, trangThai);
    BinaryIO::write(ofs, kyTu);
    BinaryIO::write(ofs, loai);

    // --- Trường hợp 2: Chuỗi ký tự (std::string) ---
    string loiChao = "Xin chao C++ Binary IO!";
    BinaryIO::write(ofs, loiChao);

    // --- Trường hợp 3: Mảng động 1 chiều (vector<int>, vector<string>) ---
    vector<int> dsDiem = {8, 9, 10};
    vector<string> dsMon = {"Toan", "Ly", "Hoa"};

    BinaryIO::write(ofs, dsDiem);
    BinaryIO::write(ofs, dsMon);

    // --- Trường hợp 4: Mảng động lồng nhau (vector<vector<int>>) ---
    // Thư viện của bạn tự đệ quy nên gọi 1 dòng là chạy luôn!
    vector<vector<int>> maTran = {
        {1, 2, 3},
        {4, 5, 6}
    };
    BinaryIO::write(ofs, maTran);

    // --- Trường hợp 5: Struct thuần (không chứa con trỏ, không chứa string/vector bên trong) ---
    ToaDo diemA = {10, 20, 5.5};
    BinaryIO::write(ofs, diemA);

    // --- Trường hợp 6: Danh sách con trỏ đa hình (vector<HinhHoc*>) ---
    vector<HinhHoc*> dsHinh;
    dsHinh.push_back(new HinhTron("Do", 4.5));
    dsHinh.push_back(new HinhChuNhat("Xanh", 10.0, 5.0));

    BinaryIO::writePolyList(ofs, dsHinh);

    // Dọn dẹp con trỏ sau khi ghi xong
    for (auto h : dsHinh) delete h;
    ofs.close();
    cout << ">>> DA GHI XONG TOAN BO DU LIEU!\n\n";


    // =====================================================================
    // PHẦN B: ĐỌC TẤT CẢ TỪ FILE LÊN (PHẢI ĐỌC ĐÚNG THỨ TỰ NHƯ LÚC GHI)
    // =====================================================================
    ifstream ifs(TEN_FILE, ios::binary); // LƯU Ý: Luôn có ios::binary
    if (!ifs) {
        cout << "Khong mo duoc file de doc!\n";
        return 1;
    }

    // --- Đọc Trường hợp 1 ---
    int r_soNguyen;
    double r_soThuc;
    bool r_trangThai;
    char r_kyTu;
    LoaiHinh r_loai;

    BinaryIO::read(ifs, r_soNguyen);
    BinaryIO::read(ifs, r_soThuc);
    BinaryIO::read(ifs, r_trangThai);
    BinaryIO::read(ifs, r_kyTu);
    BinaryIO::read(ifs, r_loai);

    // --- Đọc Trường hợp 2 ---
    string r_loiChao;
    BinaryIO::read(ifs, r_loiChao);

    // --- Đọc Trường hợp 3 ---
    vector<int> r_dsDiem;
    vector<string> r_dsMon;
    BinaryIO::read(ifs, r_dsDiem);
    BinaryIO::read(ifs, r_dsMon);

    // --- Đọc Trường hợp 4 ---
    vector<vector<int>> r_maTran;
    BinaryIO::read(ifs, r_maTran);

    // --- Đọc Trường hợp 5 ---
    ToaDo r_diemA;
    BinaryIO::read(ifs, r_diemA);

    // --- Đọc Trường hợp 6 (Đa hình) ---
    vector<HinhHoc*> r_dsHinh;
    BinaryIO::readPolyList(ifs, r_dsHinh, [](int type) -> HinhHoc* {
        switch (type) {
            case HINH_TRON:     return new HinhTron();
            case HINH_CHU_NHAT: return new HinhChuNhat();
            default:            return nullptr;
        }
    });

    ifs.close();


    // =====================================================================
    // PHẦN C: IN RA MÀN HÌNH ĐỂ KIỂM CHỨNG KẾT QUẢ
    // =====================================================================
    cout << "1. Nguyen thuy: " << r_soNguyen << " | " << r_soThuc << " | " 
         << r_trangThai << " | " << r_kyTu << " | Enum: " << r_loai << "\n";
         
    cout << "2. String: " << r_loiChao << "\n";
    
    cout << "3. Vector int: ";
    for (int x : r_dsDiem) cout << x << " ";
    cout << "\n   Vector string: ";
    for (const string& s : r_dsMon) cout << s << " ";
    cout << "\n";

    cout << "4. Ma tran (vector 2D):\n";
    for (const auto& hang : r_maTran) {
        cout << "   ";
        for (int val : hang) cout << val << " ";
        cout << "\n";
    }

    cout << "5. Struct ToaDo: (" << r_diemA.x << ", " << r_diemA.y << "), R = " << r_diemA.banKinh << "\n";

    cout << "6. Danh sach da hinh:\n";
    for (auto h : r_dsHinh) {
        h->inThongTin();
        delete h; // Giải phóng RAM sau khi dùng xong
    }

    return 0;
}
