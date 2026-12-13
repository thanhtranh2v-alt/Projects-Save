/*
Cho thông tin quản lý như sau:
Một công ty bán Máy tính có tên là “Công ty trách nhiệm hữu hạn AB”, chuyên kinh doanh máy tính với từng máy tính có thông tin: 
- Mã máy (số nguyên); Tên máy (chuỗi ký tự); Cấu hình (.). 
- Thông tin Cấu hình từng máy tính có: Bo mạch chủ (chuỗi ký tự); 
- CPU (chuỗi ký tự); Bộ nhớ (chuỗi ký tự); Lưu trữ (chuỗi ký tự).
- Công ty có quy định Chi phí cố định của một cái Máy tính là CPCD (số nguyên), 
- và thực hiện việc: Tạo ra Mã Máy tính (.); Tạo ra Giá mua (.) (sẽ tùy thuộc vào loại Máy tính). 
- Công ty có chia Máy tính ra làm 3 loại: Máy tính văn phòng; Máy tính giải trí; Máy chủ.

- Máy tính văn phòng là Máy tính và có thêm: Công suất nguồn (số nguyên). 
- Máy tính giải trí là Máy tính văn phòng có thêm: Đồ họa (chuỗi ký tự).
- Máy chủ là Máy tính có thêm: Linh kiện chuyên dụng (chuỗi ký tự).

Tất cả các thông tin của 1 Máy tính là phải có, nếu không có thì đối với dữ liệu kiểu số thì sẽ mang giá trị 0, 
đối với dữ liệu kiểu chữ thì có chữ “Chưa biết”. Công ty lưu trữ danh sách riêng cho 3 loại máy tính này. 

0.1. Thư viện và chuẩn hóa dữ liệu
  + #include: <algorithm>, <cstdint>, <cstdlib>, <fstream>, <iostream>, <limits>, <string>, <vector>.
  + chuanHoaSo()
  + chuanHoaChuoi()
0.2. Hàm nhập và tiện ích dùng chung
  + nhap(const string&, int&)
  + nhap(const string&, string&, int)
  + nhapLuaChon()
  + dungNhapEnter()
  + xoaManHinh()
  
------------------ Yêu cầu: 
Câu 1.	Thiết kế chi tiết các class phù hợp (có thuộc tính và phương thức, bao gồm phương thức khởi tạo) 
với ngôn ngữ C# và với yêu cầu phải thể hiện được 4 đặc trưng của hướng đối tượng OOP.

- Các ràng buộc của thuộc tính và biểu thức có tham số của các phương thức thì tùy ý lựa chọn cho hợp lý.
Viết trước các phần nền tảng:

1.1. Class CauHinh
  + Thuộc tính bo mạch chủ, CPU, bộ nhớ, lưu trữ.
  + Constructor.
  + Các getter.
1.2. Class cơ sở MayTinh
  + Thuộc tính maMay, tenMay, cauHinh, cpcd.
  + Constructor và getter.
  + Khai báo hàm tạo mã máy: static int taoMaMayMoi();
  + Hàm giá mua thuần ảo: virtual long long tinhGiaMua() const = 0;
  + Destructor ảo.
1.3. Các class kế thừa
  + MayTinhVanPhong : public MayTinh
  + Thêm công suất nguồn.
  + Override tinhGiaMua().

  + MayTinhGiaiTri : public MayTinhVanPhong
  + Thêm đồ họa.
  + Override tinhGiaMua().

  + MayChu : public MayTinh
  + Thêm linh kiện chuyên dụng.
  + Override tinhGiaMua().
  
1.4. Danh sách máy tính
  + vector<MayTinhVanPhong> dsVanPhong;
  + vector<MayTinhGiaiTri> dsGiaiTri;
  + vector<MayChu> dsMayChu;
  
Bốn đặc trưng OOP trong phần này:
Đóng gói: thuộc tính private/protected, truy cập bằng getter.
Kế thừa: lớp con kế thừa MayTinh.
Đa hình: từng lớp override tinhGiaMua().
Trừu tượng: MayTinh có hàm thuần ảo tinhGiaMua().

Câu 2.	Viết chương trình hiển thị thông báo ra màn hình yêu cầu lựa chọn 
- (1: Nhập máy tính văn phòng; 2: Máy tính giải trí; 3: Máy chủ). 
- Người dùng chọn nhập tiếp loại Máy tính, sau đó nhập  thông số Máy tính tương ứng (phải nhập đầy đủ thông tin) và khi lưu thì lưu trên bộ nhớ và trong tập tin. 
- Tập tin lưu này có cấu trúc là dòng đầu tiên là các thuộc tính và dòng thứ 2 trở đi là thông tin cụ thể của một Máy tính tương ứng. 
- Khi người dùng nhập xong thì hỏi nếu đồng ý thì nhập tiếp hoặc không đồng ý thì kết thúc quá trình nhập.

2.1. Hàm nhập và tạo mã
  + nhapThongTinChung()
  + Định nghĩa MayTinh::taoMaMayMoi() — đặt sau khi khai báo các danh sách máy vì hàm cần duyệt cả ba danh sách.
  + maMayDaTonTai()
  + nhapMayVanPhong()
  + nhapMayGiaiTri()
  + nhapMayChu()
2.2. Hàm hỗ trợ đọc/ghi file
Nếu dùng định dạng nhị phân như chương trình hiện tại, viết các hàm dùng chung:
  + ghiInt(), docInt()
  + ghiString(), docString()
  + ghiHeader(), docHeader()
  + ghiCount(), docCount()
  + ghiCauHinh(), docCauHinh()
2.3. Ghi và đọc máy tính
  + ghiMayVanPhong()
  + ghiMayGiaiTri()
  + ghiMayChu()
  + ghiTatCaFile()
  + docTatCaFile() — đọc các danh sách máy tính từ file.
2.4. Menu máy tính
  + menuMayTinh()

Câu 3.	Viết chương trình hiển thị thông báo ra màn hình yêu cầu nhập 1 thông số của 1 Khách hàng (phải nhập đầy đủ thông tin):
- Mã khách hàng; Tên Khách hàng; Số điện thoại. 
- Việc lưu trữ thông tin trên cả bộ nhớ và trong tập tin. 
- Tập tin lưu này có cấu trúc là dòng đầu tiên là các thuộc tính và dòng thứ 2 trở đi là thông tin cụ thể của một Khách hàng. 
- Khi người dùng nhập xong thì hỏi nếu đồng ý thì nhập tiếp hoặc không đồng ý thì kết thúc quá trình nhập.

3.1. Class KhachHang
  + Thuộc tính maKH, tenKH, soDienThoai.
  + Constructor và các getter.
3.2. Danh sách khách hàng
  + vector<KhachHang> dsKhachHang;
3.3. Hàm quản lý khách hàng
  + maKhachDaTonTai()
  + nhapKhachHang()
  + ghiFileKhachHang()
  + docFileKhachHang()
  + menuKhachHang()

Câu 4.	Viết chương trình yêu cầu nhập vào một Đơn bán máy tính gồm có: 
- Mã Máy tính; Mã Khách hàng; Ngày mua (Ngày tháng năm); Số lượng. 
- Khi người dùng nhập xong thì hỏi nếu đồng ý thì nhập tiếp hoặc không đồng ý thì kết thúc quá trình nhập.
- Lưu thông tin các Đơn mua máy tính trong bộ nhớ và trong tập tin. 
- Tập tin lưu này có cấu trúc là dòng đầu tiên là các thuộc tính và dòng thứ 2 trở đi là thông tin cụ thể của một Đơn bán máy tính.

4.1. Class Ngay
  + Thuộc tính ngay, thang, nam.
  + Constructor.
4.2. Class DonBan
  + Thuộc tính maMay, maKH, ngayMua kiểu Ngay, soLuong.
  + Constructor và các getter.
4.3. Danh sách đơn bán
  + vector<DonBan> dsDonBan;
4.4. Hàm quản lý đơn bán
  + ngayHopLe()
  + nhapDonBan()
  + Hàm hỗ trợ ghi/đọc ngày: ghiNgay(), docNgay() — nếu dùng file nhị phân.
  + ghiFileDonBan()
  + docFileDonBan()
  + menuDonBan()

Câu 5.	Viết chương trình để tìm kiếm thông tin của Máy tính như sau: 
- Hiển thị thông báo ra màn hình yêu cầu nhập vào mã Máy tính cần tìm; 
- Thực hiện tìm kiếm trong thông tin đã lưu trữ; 
- Hiển thị thông báo là có Máy tính này không, nếu không có thì dừng và thoát chương trình, 
- nếu có thì hiển thị tình trạng hiện thời của nó đầy đủ được mua do Khách hàng nào và với thông tin khác.

5.1 Viết tiếp:
  + timMayTheoMa() — tìm mã máy trong ba danh sách.
  + timKhachTheoMa() — tìm thông tin khách hàng theo mã.
  + timKiemMayTinh() — hiển thị thông tin máy và các đơn bán liên quan.
Hàm này sẽ tìm máy trong ba danh sách, sau đó kiểm tra các đơn bán có mua mã máy đó.

Câu 6.	Viết chương trình lọc kết quả tìm kiếm của câu 5, 
yêu cầu nhập vào ngày bắt đầu và ngày kết thúc và thực hiện hiển thị đầy đủ các thông tin liên quan và lưu kết quả lại vào trong một tập tin

6.1. Viết tiếp:
  + doiNgayRaSo()
  + nhapNgayChuan()
  + locKetQuaTheoNgay() - lọc đơn bán theo mã máy và khoảng ngày, hiển thị kết quả và ghi file KetQuaLoc.txt

Câu 7.	Viết chương trình để thống kê doanh số theo từng khách hàng có mua Máy tính (theo từng loại).

7.1. Thống kê
  + thongKeDoanhSoKhachHang()
7.2. Menu tìm kiếm và menu chính
  + menuTimKiem() — gọi tìm kiếm, lọc và thống kê.
  + menu() — gọi các menu quản lý máy, khách hàng, đơn bán và tìm kiếm.
  + main() — gọi menu().

Luồng chạy tổng quát là:
Thư viện và hàm dùng chung
Câu 1: CauHinh, MayTinh, các class kế thừa, danh sách máy
Câu 2: nhập máy, tạo mã, hỗ trợ file, đọc/ghi máy, menu máy tính
Câu 3: KhachHang, danh sách và các hàm/menu khách hàng
Câu 4: Ngay, DonBan, danh sách và các hàm/menu đơn bán
Câu 5: tìm máy và khách hàng, hiển thị thông tin
Câu 6: đổi ngày, nhập ngày, lọc và ghi kết quả
Câu 7: thống kê, menu tìm kiếm, menu chính, main

Với các dự án C++ dạng **quản lý dữ liệu bằng menu console**, những hàm dưới đây thường dùng lại được:
### Hàm nhập và kiểm tra dữ liệu
- `nhapSoNguyen()` — nhập số nguyên, kiểm tra dữ liệu hợp lệ.
- `nhapChuoi()` — nhập chuỗi, kiểm tra chuỗi rỗng hoặc ký tự không hợp lệ.
- `nhapLuaChon()` — nhận và kiểm tra lựa chọn menu.
- `chuanHoaSo()` và `chuanHoaChuoi()` — chuẩn hóa dữ liệu theo quy ước của chương trình.

Trong code của bạn, các hàm `nhap(...)` đang gộp việc nhập và kiểm tra vào cùng hàm. Có thể tái sử dụng, nhưng quy tắc như “số phải dương” hay “chỉ cho phép một số ký tự” cần chỉnh tùy từng dự án.

### Hàm tiện ích cho menu console
- `xoaManHinh()`
- `dungNhapEnter()`

### Hàm hỗ trợ file
Nếu nhiều dự án cùng dùng **file nhị phân**, có thể dùng lại các hàm tổng quát như:
- `ghiInt()`, `docInt()`
- `ghiString()`, `docString()`
- `ghiHeader()`, `docHeader()`
- `ghiCount()`, `docCount()`

Cách ghi/đọc từng đối tượng cụ thể vẫn phải viết riêng, vì mỗi dự án có các thuộc tính khác nhau.

### Hàm ngày tháng
Nếu dự án có lưu ngày, có thể tái sử dụng:
- `ngayHopLe()`
- `doiNgayRaSo()`
- `nhapNgayChuan()`

Các hàm như `taoMaMayMoi()`, `maMayDaTonTai()`, `nhapMayVanPhong()` hay `timMayTheoMa()` **gắn với nghiệp vụ quản lý máy tính**, nên không dùng nguyên trạng cho mọi dự án. Chúng có thể được viết lại theo loại đối tượng của dự án khác.
*/

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

int chuanHoaSo(long long val) {
    if (val <= 0 || val > numeric_limits<int>::max()) {
        return 0;
    }
    return static_cast<int>(val);
}

string chuanHoaChuoi(const string& s) {
    if (s.empty()) {
        return "Chua biet";
    }
    return s;
}

class CauHinh {
private:
    string boMachChu;
    string cpu;
    string boNho;
    string luuTru;

public:
    CauHinh(string bmc = "", string c = "", string bn = "", string lt = "")
        : boMachChu(chuanHoaChuoi(bmc)),
          cpu(chuanHoaChuoi(c)),
          boNho(chuanHoaChuoi(bn)),
          luuTru(chuanHoaChuoi(lt)) {}

    string getBoMachChu() const {
        return boMachChu;
    }

    string getCPU() const {
        return cpu;
    }

    string getBoNho() const {
        return boNho;
    }

    string getLuuTru() const {
        return luuTru;
    }
};

class MayTinh {
protected:
    int maMay;
    string tenMay;
    CauHinh cauHinh;
    int cpcd;

public:
    MayTinh(int ma = 0,
        string ten = "",
        CauHinh ch = CauHinh(),
        int chiPhi = 0)
        : maMay(chuanHoaSo(ma)),
          tenMay(chuanHoaChuoi(ten)),
          cauHinh(ch),
          cpcd(chuanHoaSo(chiPhi)) {}

    virtual ~MayTinh() = default;

    int getMaMay() const {
        return maMay;
    }

    string getTenMay() const {
        return tenMay;
    }

    CauHinh getCauHinh() const {
        return cauHinh;
    }

    int getCPCD() const {
        return cpcd;
    }

    virtual long long tinhGiaMua() const = 0;
};

class MayTinhVanPhong : public MayTinh {
protected:
    int congSuatNguon;

public:
    MayTinhVanPhong(int ma = 0,
        string ten = "",
        CauHinh ch = CauHinh(),
        int chiPhi = 0,
        int psu = 0)
        : MayTinh(ma, ten, ch, chiPhi),
          congSuatNguon(chuanHoaSo(psu)) {}

    int getCongSuatNguon() const {
        return congSuatNguon;
    }

    long long tinhGiaMua() const override {
        return static_cast<long long>(cpcd) + static_cast<long long>(congSuatNguon) * 2000LL;
    }
};

class MayTinhGiaiTri : public MayTinhVanPhong {
private:
    string doHoa;

public:
    MayTinhGiaiTri(int ma = 0,
        string ten = "",
        CauHinh ch = CauHinh(),
        int chiPhi = 0,
        int psu = 0,
        string gpu = "")
        : MayTinhVanPhong(ma, ten, ch, chiPhi, psu),
          doHoa(chuanHoaChuoi(gpu)) {}

    string getDoHoa() const {
        return doHoa;
    }

    long long tinhGiaMua() const override {
        long long phuPhiGpu = 0;

        if (doHoa != "Chua biet") {
            phuPhiGpu = 3000000LL;
        }

        return static_cast<long long>(cpcd) + static_cast<long long>(congSuatNguon) * 2500LL + phuPhiGpu;
    }
};

class MayChu : public MayTinh {
private:
    string linhKienChuyenDung;

public:
    MayChu(int ma = 0,
        string ten = "",
        CauHinh ch = CauHinh(),
        int chiPhi = 0,
        string lk = "")
        : MayTinh(ma, ten, ch, chiPhi),
          linhKienChuyenDung(chuanHoaChuoi(lk)) {}

    string getLinhKienChuyenDung() const {
        return linhKienChuyenDung;
    }

    long long tinhGiaMua() const override {
        long long phuPhiServer = 8000000LL;

        if (linhKienChuyenDung == "Chua biet") {
            phuPhiServer = 2000000LL;
        }

        return static_cast<long long>(cpcd) * 2LL + phuPhiServer;
    }
};

class KhachHang {
private:
    int maKH;
    string tenKH;
    string soDienThoai;

public:
    KhachHang(int ma = 0, string ten = "", string sdt = "")
        : maKH(chuanHoaSo(ma)),
          tenKH(chuanHoaChuoi(ten)),
          soDienThoai(chuanHoaChuoi(sdt)) {}

    int getMaKH() const {
        return maKH;
    }

    string getTenKH() const {
        return tenKH;
    }

    string getSoDienThoai() const {
        return soDienThoai;
    }
};

struct Ngay {
    int ngay;
    int thang;
    int nam;

    Ngay(int d = 0, int m = 0, int y = 0)
        : ngay(chuanHoaSo(d)),
          thang(chuanHoaSo(m)),
          nam(chuanHoaSo(y)) {}
};

class DonBan {
private:
    int maMay;
    int maKH;
    Ngay ngayMua;
    int soLuong;

public:
    DonBan(int mm = 0, int mkh = 0, Ngay nm = Ngay(), int sl = 0)
        : maMay(chuanHoaSo(mm)),
          maKH(chuanHoaSo(mkh)),
          ngayMua(nm),
          soLuong(chuanHoaSo(sl)) {}

    int getMaMay() const {
        return maMay;
    }

    int getMaKH() const {
        return maKH;
    }

    Ngay getNgayMua() const {
        return ngayMua;
    }

    int getSoLuong() const {
        return soLuong;
    }
};

vector<MayTinhVanPhong> dsVanPhong;
vector<MayTinhGiaiTri> dsGiaiTri;
vector<MayChu> dsMayChu;
vector<KhachHang> dsKhachHang;
vector<DonBan> dsDonBan;

void xoaManHinh() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void nhap(const string& nhan, int& kq)
{
    do {
        cout << nhan;

        string s;
        getline(cin, s);

        long long val = 0;
        bool hopLe = !s.empty();

        for (char c : s) {
            if (c < '0' || c > '9') {
                hopLe = false;
                break;
            }

            if (val > (numeric_limits<int>::max() - (c - '0')) / 10) {
                hopLe = false;
                break;
            }

            val = val * 10 + (c - '0');
        }

        kq = hopLe ? chuanHoaSo(val) : 0;

        if (kq == 0) {
            cout << "Chi duoc nhap so nguyen duong hop le, nhap lai!\n";
        }
    } while (kq == 0);
}

void nhap(const string& nhan, string& kq, int loai = 1) {
    bool hopLe;

    do {
        cout << nhan;
        getline(cin, kq);

        kq = chuanHoaChuoi(kq);
        hopLe = kq != "Chua biet";

        if (hopLe && loai == 3) {
            hopLe = kq.length() == 10 && kq[0] == '0';

            for (char c : kq) {
                if (c < '0' || c > '9') {
                    hopLe = false;
                }
            }
        }
        else if (hopLe) {
            bool coChuCai = false;

            for (char c : kq) {
                bool laChu = (c >= 'a' && c <= 'z')
                    || (c >= 'A' && c <= 'Z');
                bool laSo = c >= '0' && c <= '9';

                if (laChu) {
                    coChuCai = true;
                }

                if (loai == 2) {
                    if (!laChu && c != ' ') {
                        hopLe = false;
                        break;
                    }
                }
                else {
                    bool kyTuChoPhep = c == ' '
                        || c == '-'
                        || c == '.'
                        || c == '/';

                    if (!laChu && !laSo && !kyTuChoPhep) {
                        hopLe = false;
                        break;
                    }
                }
            }

            if (!coChuCai) {
                hopLe = false;
            }
        }

        if (!hopLe) {
            cout << "Du lieu khong hop le, vui long nhap lai!\n";
        }
    } while (!hopLe);
}

void nhapThongTinChung(int& ma, string& ten, CauHinh& ch, int& cpcd) {
    string bmc;
    string cpu;
    string bn;
    string lt;

    nhap("Nhap ma may: ", ma);
    nhap("Nhap ten may: ", ten);
    nhap("Nhap bo mach chu: ", bmc);
    nhap("Nhap CPU: ", cpu);
    nhap("Nhap bo nho: ", bn);
    nhap("Nhap luu tru: ", lt);

    ch = CauHinh(bmc, cpu, bn, lt);

    nhap("Nhap chi phi co dinh (CPCD): ", cpcd);
}

bool ngayHopLe(int d, int m, int y) {
    if (y < 1900 || m < 1 || m > 12 || d < 1) {
        return false;
    }

    int ngayTrongThang[] = {
        0, 31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    bool namNhuan = (y % 400 == 0)
        || (y % 4 == 0 && y % 100 != 0);

    if (namNhuan) {
        ngayTrongThang[2] = 29;
    }

    return d <= ngayTrongThang[m];
}

bool maMayDaTonTai(int ma) {
    for (const MayTinhVanPhong& x : dsVanPhong) {
        if (x.getMaMay() == ma) {
            return true;
        }
    }

    for (const MayTinhGiaiTri& x : dsGiaiTri) {
        if (x.getMaMay() == ma) {
            return true;
        }
    }

    for (const MayChu& x : dsMayChu) {
        if (x.getMaMay() == ma) {
            return true;
        }
    }

    return false;
}

bool maKhachDaTonTai(int ma) {
    for (const KhachHang& x : dsKhachHang) {
        if (x.getMaKH() == ma) {
            return true;
        }
    }

    return false;
}

void nhapMayVanPhong() {
    int ma;
    int cpcd;
    int psu;
    string ten;
    CauHinh ch;

    nhapThongTinChung(ma, ten, ch, cpcd);

    if (maMayDaTonTai(ma)) {
        cout << "Ma may da ton tai, khong them!\n";
        return;
    }

    nhap("Nhap cong suat nguon: ", psu);
    dsVanPhong.emplace_back(ma, ten, ch, cpcd, psu);

    cout << "Da them may tinh van phong!\n";
}

void nhapMayGiaiTri() {
    int ma;
    int cpcd;
    int psu;
    string ten;
    string gpu;
    CauHinh ch;

    nhapThongTinChung(ma, ten, ch, cpcd);

    if (maMayDaTonTai(ma)) {
        cout << "Ma may da ton tai, khong them!\n";
        return;
    }

    nhap("Nhap cong suat nguon: ", psu);
    nhap("Nhap do hoa (GPU): ", gpu);

    dsGiaiTri.emplace_back(ma, ten, ch, cpcd, psu, gpu);

    cout << "Da them may tinh giai tri!\n";
}

void nhapMayChu()
{
    int ma;
    int cpcd;
    string ten;
    string lk;
    CauHinh ch;

    nhapThongTinChung(ma, ten, ch, cpcd);

    if (maMayDaTonTai(ma)) {
        cout << "Ma may da ton tai, khong them!\n";
        return;
    }

    nhap("Nhap linh kien chuyen dung: ", lk);
    dsMayChu.emplace_back(ma, ten, ch, cpcd, lk);

    cout << "Da them may chu!\n";
}

void nhapKhachHang() {
    int ma;
    string ten;
    string sdt;

    nhap("Nhap ma khach hang: ", ma);

    if (maKhachDaTonTai(ma)) {
        cout << "Ma khach hang da ton tai, khong them!\n";
        return;
    }

    nhap("Nhap ten khach hang: ", ten, 2);
    nhap("Nhap so dien thoai: ", sdt, 3);

    dsKhachHang.emplace_back(ma, ten, sdt);

    cout << "Da them khach hang!\n";
}

void nhapDonBan() {
    int maMay;
    int maKH;
    int d;
    int m;
    int y;
    int soLuong;

    nhap("Nhap ma may tinh: ", maMay);

    if (!maMayDaTonTai(maMay)) {
        cout << "Ma may khong ton tai!\n";
        return;
    }

    nhap("Nhap ma khach hang: ", maKH);

    if (!maKhachDaTonTai(maKH)) {
        cout << "Ma khach hang khong ton tai!\n";
        return;
    }

    do {
        cout << "-- Nhap ngay mua --\n";

        nhap("  Ngay: ", d);
        nhap("  Thang: ", m);
        nhap("  Nam: ", y);

        if (!ngayHopLe(d, m, y)) {
            cout << "Ngay thang nam khong hop le, vui long nhap lai!\n";
        }
    } while (!ngayHopLe(d, m, y));

    nhap("Nhap so luong: ", soLuong);

    dsDonBan.emplace_back(maMay, maKH, Ngay(d, m, y), soLuong);

    cout << "Da them don ban!\n";
}

void ghiInt(ofstream& f, int32_t value) {
    f.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

bool docInt(ifstream& f, int32_t& value) {
    f.read(reinterpret_cast<char*>(&value), sizeof(value));
    return f.good();
}

void ghiString(ofstream& f, const string& s) {
    uint32_t len = static_cast<uint32_t>(s.size());

    f.write(reinterpret_cast<const char*>(&len), sizeof(len));

    if (len > 0) {
        f.write(s.data(), len);
    }
}

bool docString(ifstream& f, string& s) {
    uint32_t len = 0;

    f.read(reinterpret_cast<char*>(&len), sizeof(len));

    if (!f.good() || len > 1048576) {
        s.clear();
        return false;
    }

    s.resize(len);

    if (len > 0) {
        f.read(&s[0], len);
    }

    return f.good();
}

void ghiHeader(ofstream& f, const char* magic) {
    ghiString(f, magic);
}

bool docHeader(ifstream& f, const char* magic) {
    string s;

    return docString(f, s) && s == magic;
}

bool ghiCount(ofstream& f, size_t count) {
    if (count > 100000) {
        return false;
    }

    uint32_t value = static_cast<uint32_t>(count);
    f.write(reinterpret_cast<const char*>(&value), sizeof(value));

    return f.good();
}

bool docCount(ifstream& f, size_t& count) {
    uint32_t value = 0;

    f.read(reinterpret_cast<char*>(&value), sizeof(value));

    if (!f.good() || value > 100000) {
        return false;
    }

    count = value;
    return true;
}

void ghiCauHinh(ofstream& f, const CauHinh& ch) {
    ghiString(f, ch.getBoMachChu());
    ghiString(f, ch.getCPU());
    ghiString(f, ch.getBoNho());
    ghiString(f, ch.getLuuTru());
}

bool docCauHinh(ifstream& f, CauHinh& ch) {
    string bmc;
    string cpu;
    string boNho;
    string luuTru;

    if (!docString(f, bmc)
        || !docString(f, cpu)
        || !docString(f, boNho)
        || !docString(f, luuTru)) {
        return false;
    }

    ch = CauHinh(bmc, cpu, boNho, luuTru);
    return true;
}

void ghiMayVanPhong(ofstream& f, const MayTinhVanPhong& mt) {
    ghiInt(f, mt.getMaMay());
    ghiString(f, mt.getTenMay());
    ghiCauHinh(f, mt.getCauHinh());
    ghiInt(f, mt.getCPCD());
    ghiInt(f, mt.getCongSuatNguon());
}

bool docMayVanPhong(ifstream& f, MayTinhVanPhong& mt) {
    int32_t ma = 0;
    int32_t cpcd = 0;
    int32_t psu = 0;
    string ten;
    CauHinh ch;

    if (!docInt(f, ma)
        || !docString(f, ten)
        || !docCauHinh(f, ch)
        || !docInt(f, cpcd)
        || !docInt(f, psu)) {
        return false;
    }

    mt = MayTinhVanPhong(ma, ten, ch, cpcd, psu);
    return true;
}

void ghiMayGiaiTri(ofstream& f, const MayTinhGiaiTri& mt) {
    ghiInt(f, mt.getMaMay());
    ghiString(f, mt.getTenMay());
    ghiCauHinh(f, mt.getCauHinh());
    ghiInt(f, mt.getCPCD());
    ghiInt(f, mt.getCongSuatNguon());
    ghiString(f, mt.getDoHoa());
}

bool docMayGiaiTri(ifstream& f, MayTinhGiaiTri& mt) {
    int32_t ma = 0;
    int32_t cpcd = 0;
    int32_t psu = 0;
    string ten;
    string gpu;
    CauHinh ch;

    if (!docInt(f, ma)
        || !docString(f, ten)
        || !docCauHinh(f, ch)
        || !docInt(f, cpcd)
        || !docInt(f, psu)
        || !docString(f, gpu)) {
        return false;
    }

    mt = MayTinhGiaiTri(ma, ten, ch, cpcd, psu, gpu);
    return true;
}

void ghiMayChu(ofstream& f, const MayChu& mt) {
    ghiInt(f, mt.getMaMay());
    ghiString(f, mt.getTenMay());
    ghiCauHinh(f, mt.getCauHinh());
    ghiInt(f, mt.getCPCD());
    ghiString(f, mt.getLinhKienChuyenDung());
}

bool docMayChu(ifstream& f, MayChu& mt) {
    int32_t ma = 0;
    int32_t cpcd = 0;
    string ten;
    string lk;
    CauHinh ch;

    if (!docInt(f, ma)
        || !docString(f, ten)
        || !docCauHinh(f, ch)
        || !docInt(f, cpcd)
        || !docString(f, lk)) {
        return false;
    }

    mt = MayChu(ma, ten, ch, cpcd, lk);
    return true;
}

void ghiTatCaFile() {
    ofstream f1("MayTinhVanPhong.bin", ios::binary | ios::trunc);

    ghiHeader(f1, "VP1");

    if (!ghiCount(f1, dsVanPhong.size())) {
        cout << "Danh sach may van phong qua lon!\n";
    }
    else {
        for (const MayTinhVanPhong& mt : dsVanPhong) {
            ghiMayVanPhong(f1, mt);
        }
    }

    f1.close();

    ofstream f2("MayTinhGiaiTri.bin", ios::binary | ios::trunc);

    ghiHeader(f2, "GT1");

    if (!ghiCount(f2, dsGiaiTri.size())) {
        cout << "Danh sach may giai tri qua lon!\n";
    }
    else {
        for (const MayTinhGiaiTri& mt : dsGiaiTri) {
            ghiMayGiaiTri(f2, mt);
        }
    }

    f2.close();

    ofstream f3("MayChu.bin", ios::binary | ios::trunc);

    ghiHeader(f3, "MC1");

    if (!ghiCount(f3, dsMayChu.size())) {
        cout << "Danh sach may chu qua lon!\n";
    }
    else {
        for (const MayChu& mt : dsMayChu) {
            ghiMayChu(f3, mt);
        }
    }

    f3.close();

    cout << "Da ghi du lieu may tinh ra 3 file!\n";
}

void docTatCaFile() {
    ifstream f1("MayTinhVanPhong.bin", ios::binary);

    if (f1.is_open()) {
        size_t count = 0;
        vector<MayTinhVanPhong> temp;

        if (docHeader(f1, "VP1") && docCount(f1, count)) {
            temp.reserve(count);
            bool hopLe = true;

            for (size_t i = 0; i < count; ++i) {
                MayTinhVanPhong mt;

                if (!docMayVanPhong(f1, mt)) {
                    hopLe = false;
                    break;
                }

                temp.push_back(mt);
            }

            if (hopLe) {
                dsVanPhong.swap(temp);
            }
        }

        f1.close();
    }

    ifstream f2("MayTinhGiaiTri.bin", ios::binary);

    if (f2.is_open()) {
        size_t count = 0;
        vector<MayTinhGiaiTri> temp;

        if (docHeader(f2, "GT1") && docCount(f2, count)) {
            temp.reserve(count);
            bool hopLe = true;

            for (size_t i = 0; i < count; ++i) {
                MayTinhGiaiTri mt;

                if (!docMayGiaiTri(f2, mt)) {
                    hopLe = false;
                    break;
                }

                temp.push_back(mt);
            }

            if (hopLe) {
                dsGiaiTri.swap(temp);
            }
        }

        f2.close();
    }

    ifstream f3("MayChu.bin", ios::binary);

    if (f3.is_open()) {
        size_t count = 0;
        vector<MayChu> temp;

        if (docHeader(f3, "MC1") && docCount(f3, count)) {
            temp.reserve(count);
            bool hopLe = true;

            for (size_t i = 0; i < count; ++i) {
                MayChu mt;

                if (!docMayChu(f3, mt)) {
                    hopLe = false;
                    break;
                }

                temp.push_back(mt);
            }

            if (hopLe) {
                dsMayChu.swap(temp);
            }
        }

        f3.close();
    }

    cout << "Da doc du lieu may tinh tu file!\n";
}

void ghiNgay(ofstream& f, const Ngay& ngay) {
    ghiInt(f, ngay.ngay);
    ghiInt(f, ngay.thang);
    ghiInt(f, ngay.nam);
}

bool docNgay(ifstream& f, Ngay& ngay) {
    int32_t d = 0;
    int32_t m = 0;
    int32_t y = 0;

    if (!docInt(f, d)
        || !docInt(f, m)
        || !docInt(f, y)) {
        return false;
    }

    if (!ngayHopLe(d, m, y)) {
        return false;
    }

    ngay = Ngay(d, m, y);
    return true;
}

void ghiFileKhachHang() {
    ofstream f("KhachHang.bin", ios::binary | ios::trunc);

    ghiHeader(f, "KH1");

    if (!ghiCount(f, dsKhachHang.size())) {
        cout << "Danh sach khach hang qua lon!\n";
        f.close();
        return;
    }

    for (const KhachHang& kh : dsKhachHang) {
        ghiInt(f, kh.getMaKH());
        ghiString(f, kh.getTenKH());
        ghiString(f, kh.getSoDienThoai());
    }

    f.close();

    cout << "Da ghi danh sach khach hang ra file!\n";
}

void docFileKhachHang() {
    ifstream f("KhachHang.bin", ios::binary);

    if (f.is_open()) {
        size_t count = 0;
        vector<KhachHang> temp;

        if (docHeader(f, "KH1") && docCount(f, count)) {
            temp.reserve(count);
            bool hopLe = true;

            for (size_t i = 0; i < count; ++i) {
                int32_t ma = 0;
                string ten;
                string sdt;

                if (!docInt(f, ma)
                    || !docString(f, ten)
                    || !docString(f, sdt)) {
                    hopLe = false;
                    break;
                }

                temp.emplace_back(ma, ten, sdt);
            }

            if (hopLe) {
                dsKhachHang.swap(temp);
            }
        }

        f.close();
    }

    cout << "Da doc danh sach khach hang tu file!\n";
}

void ghiFileDonBan() {
    ofstream f("DonBan.bin", ios::binary | ios::trunc);

    ghiHeader(f, "DB1");

    if (!ghiCount(f, dsDonBan.size())) {
        cout << "Danh sach don ban qua lon!\n";
        f.close();
        return;
    }

    for (const DonBan& db : dsDonBan) {
        ghiInt(f, db.getMaMay());
        ghiInt(f, db.getMaKH());
        ghiNgay(f, db.getNgayMua());
        ghiInt(f, db.getSoLuong());
    }

    f.close();

    cout << "Da ghi danh sach don ban ra file!\n";
}

void docFileDonBan() {
    ifstream f("DonBan.bin", ios::binary);

    if (f.is_open()) {
        size_t count = 0;
        vector<DonBan> temp;

        if (docHeader(f, "DB1") && docCount(f, count)) {
            temp.reserve(count);
            bool hopLe = true;

            for (size_t i = 0; i < count; ++i) {
                int32_t maMay = 0;
                int32_t maKH = 0;
                int32_t soLuong = 0;
                Ngay ngay;

                if (!docInt(f, maMay)
                    || !docInt(f, maKH)
                    || !docNgay(f, ngay)
                    || !docInt(f, soLuong)) {
                    hopLe = false;
                    break;
                }

                temp.emplace_back(maMay, maKH, ngay, soLuong);
            }

            if (hopLe) {
                dsDonBan.swap(temp);
            }
        }

        f.close();
    }

    cout << "Da doc danh sach don ban tu file!\n";
}

const MayTinh* timMayTheoMa(int maTim, string& loaiMay) {
    for (const MayTinhVanPhong& mt : dsVanPhong) {
        if (mt.getMaMay() == maTim) {
            loaiMay = "May tinh van phong";
            return &mt;
        }
    }

    for (const MayTinhGiaiTri& mt : dsGiaiTri) {
        if (mt.getMaMay() == maTim) {
            loaiMay = "May tinh giai tri";
            return &mt;
        }
    }

    for (const MayChu& mt : dsMayChu) {
        if (mt.getMaMay() == maTim) {
            loaiMay = "May chu";
            return &mt;
        }
    }

    loaiMay = "";
    return nullptr;
}

const KhachHang* timKhachTheoMa(int maKH) {
    for (const KhachHang& kh : dsKhachHang) {
        if (kh.getMaKH() == maKH) {
            return &kh;
        }
    }

    return nullptr;
}

bool timKiemMayTinh() {
    int maTim;
    nhap("Nhap ma may tinh can tim: ", maTim);

    string loaiMay;
    const MayTinh* mt = timMayTheoMa(maTim, loaiMay);

    if (mt == nullptr) {
        cout << "Khong tim thay may tinh co ma " << maTim << "!\n";
        return true;
    }

    CauHinh ch = mt->getCauHinh();

    cout << "\n=== TIM THAY MAY TINH ===\n";
    cout << "Ma may    : " << mt->getMaMay() << "\n";
    cout << "Ten may   : " << mt->getTenMay() << "\n";
    cout << "Loai may  : " << loaiMay << "\n";
    cout << "Cau hinh  :\n";
    cout << "  + " << ch.getBoMachChu() << "\n";
    cout << "  + " << ch.getCPU() << "\n";
    cout << "  + " << ch.getBoNho() << "\n";
    cout << "  + " << ch.getLuuTru() << "\n";
    cout << "CPCD      : " << mt->getCPCD() << "\n";
    cout << "Gia mua   : " << mt->tinhGiaMua() << "\n";

    cout << "\n--- Tinh trang mua hang ---\n";

    bool daDuocMua = false;

    for (const DonBan& db : dsDonBan) {
        if (db.getMaMay() != maTim) {
            continue;
        }

        daDuocMua = true;
        Ngay ngay = db.getNgayMua();
        const KhachHang* kh = timKhachTheoMa(db.getMaKH());

        cout << " + Ma KH: " << db.getMaKH();

        if (kh != nullptr) {
            cout << " | Ten KH: " << kh->getTenKH();
            cout << " | SDT: " << kh->getSoDienThoai();
        }
        else {
            cout << " | (Chua co thong tin KH trong danh sach)";
        }

        cout << " | Ngay mua: "
            << ngay.ngay << "/" << ngay.thang << "/" << ngay.nam;
        cout << " | So luong: " << db.getSoLuong();
        cout << " | Thanh tien: "
            << static_cast<long long>(db.getSoLuong())
            * mt->tinhGiaMua()
            << "\n";
    }

    if (!daDuocMua) {
        cout << "May nay hien chua co khach hang nao mua.\n";
    }

    return true;
}

long long doiNgayRaSo(const Ngay& ngay) {
    return static_cast<long long>(ngay.nam) * 10000LL
        + static_cast<long long>(ngay.thang) * 100LL
        + ngay.ngay;
}

void nhapNgayChuan(const string& tieuDe, Ngay& kq) {
    int d;
    int m;
    int y;

    do {
        cout << tieuDe << "\n";

        nhap("  Ngay: ", d);
        nhap("  Thang: ", m);
        nhap("  Nam: ", y);

        if (!ngayHopLe(d, m, y)) {
            cout << "Ngay thang nam khong hop le, nhap lai!\n";
        }
    } while (!ngayHopLe(d, m, y));

    kq = Ngay(d, m, y);
}

void locKetQuaTheoNgay() {
    int maTim;
    nhap("Nhap ma may tinh can loc: ", maTim);

    string loaiMay;
    const MayTinh* mt = timMayTheoMa(maTim, loaiMay);

    if (mt == nullptr) {
        cout << "Khong tim thay may tinh co ma " << maTim << "!\n";
        return;
    }

    Ngay ngayBD;
    Ngay ngayKT;

    nhapNgayChuan("-- Nhap ngay bat dau --", ngayBD);

    do {
        nhapNgayChuan("-- Nhap ngay ket thuc --", ngayKT);

        if (doiNgayRaSo(ngayKT) < doiNgayRaSo(ngayBD)) {
            cout << "Ngay ket thuc phai lon hon hoac bang ngay bat dau!\n";
        }
    } while (doiNgayRaSo(ngayKT) < doiNgayRaSo(ngayBD));

    long long soBD = doiNgayRaSo(ngayBD);
    long long soKT = doiNgayRaSo(ngayKT);

    CauHinh ch = mt->getCauHinh();

    cout << "\n=== KET QUA LOC ===\n";
    cout << "May: " << mt->getMaMay() << " - " << mt->getTenMay()
        << " (" << loaiMay << ")\n";
    cout << "Cau hinh: " << ch.getBoMachChu()
        << " | " << ch.getCPU()
        << " | " << ch.getBoNho()
        << " | " << ch.getLuuTru() << "\n";
    cout << "Gia mua : " << mt->tinhGiaMua() << "\n";

    ofstream f("KetQuaLoc.txt", ios::trunc);

    if (f.is_open()) {
        f << "MaMay|TenMay|LoaiMay|BoMachChu|CPU|BoNho|LuuTru|GiaMua\n";
        f << mt->getMaMay() << "|"
            << mt->getTenMay() << "|"
            << loaiMay << "|"
            << ch.getBoMachChu() << "|"
            << ch.getCPU() << "|"
            << ch.getBoNho() << "|"
            << ch.getLuuTru() << "|"
            << mt->tinhGiaMua() << "\n\n";

        f << "MaKH|TenKH|SDT|NgayMua|SoLuong|ThanhTien\n";
    }

    bool coDon = false;

    for (const DonBan& db : dsDonBan) {
        if (db.getMaMay() != maTim) {
            continue;
        }

        Ngay ngay = db.getNgayMua();
        long long soNgay = doiNgayRaSo(ngay);

        if (soNgay < soBD || soNgay > soKT) {
            continue;
        }

        coDon = true;

        const KhachHang* kh = timKhachTheoMa(db.getMaKH());
        string tenKH = kh != nullptr ? kh->getTenKH() : "Chua ro";
        string sdt = kh != nullptr ? kh->getSoDienThoai() : "Chua ro";

        long long thanhTien = static_cast<long long>(db.getSoLuong())
            * mt->tinhGiaMua();

        cout << "- Ma KH: " << db.getMaKH()
            << " | Ten KH: " << tenKH
            << " | SDT: " << sdt
            << " | Ngay mua: "
            << ngay.ngay << "/" << ngay.thang << "/" << ngay.nam
            << " | SL: " << db.getSoLuong()
            << " | Thanh tien: " << thanhTien << "\n";

        if (f.is_open()) {
            f << db.getMaKH() << "|"
                << tenKH << "|"
                << sdt << "|"
                << ngay.ngay << "/" << ngay.thang << "/" << ngay.nam << "|"
                << db.getSoLuong() << "|"
                << thanhTien << "\n";
        }
    }

    if (!coDon) {
        cout << "Khong co don ban nao trong khoang thoi gian nay.\n";

        if (f.is_open()) {
            f << "Khong co don ban nao trong khoang thoi gian nay.\n";
        }
    }

    if (f.is_open()) {
        f.close();
        cout << "Da luu ket qua loc vao tap tin KetQuaLoc.txt!\n";
    }
}

void thongKeDoanhSoKhachHang() {
    cout << "\n=== THONG KE DOANH SO THEO KHACH HANG ===\n";

    bool coDuLieu = false;

    for (const KhachHang& kh : dsKhachHang) {
        long long dsVanPhong = 0;
        long long dsGiaiTri = 0;
        long long dsMayChu = 0;

        for (const DonBan& db : dsDonBan) {
            if (db.getMaKH() != kh.getMaKH()) {
                continue;
            }

            string loaiMay;
            const MayTinh* mt = timMayTheoMa(db.getMaMay(), loaiMay);

            if (mt == nullptr) {
                continue;
            }

            long long thanhTien = static_cast<long long>(db.getSoLuong())
                * mt->tinhGiaMua();

            if (loaiMay == "May tinh van phong") {
                dsVanPhong += thanhTien;
            }
            else if (loaiMay == "May tinh giai tri") {
                dsGiaiTri += thanhTien;
            }
            else if (loaiMay == "May chu") {
                dsMayChu += thanhTien;
            }
        }

        long long tong = dsVanPhong + dsGiaiTri + dsMayChu;

        if (tong > 0) {
            coDuLieu = true;

            cout << "Khach hang: " << kh.getTenKH()
                << " (Ma: " << kh.getMaKH()
                << ", SDT: " << kh.getSoDienThoai() << ")\n";
            cout << "  - May tinh van phong : " << dsVanPhong << "\n";
            cout << "  - May tinh giai tri  : " << dsGiaiTri << "\n";
            cout << "  - May chu            : " << dsMayChu << "\n";
            cout << "  => Tong doanh so     : " << tong << "\n\n";
        }
    }

    if (!coDuLieu) {
        cout << "Chua co khach hang nao phat sinh giao dich mua may tinh.\n";
    }
}

bool nhapLuaChon(int& luaChon) {
    if (!(cin >> luaChon)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

void dungNhapEnter() {
    cout << "Go Enter de tiep tuc...";
    cin.get();
}

void menuMayTinh() {
    int luaChon;

    do {
        xoaManHinh();

        cout << "---- Quan ly may tinh ----\n";
        cout << "1. Nhap may tinh van phong\n";
        cout << "2. Nhap may tinh giai tri\n";
        cout << "3. Nhap may chu\n";
        cout << "4. Ghi danh sach may tinh ra tap tin\n";
        cout << "5. Doc danh sach may tinh tu tap tin\n";
        cout << "0. Quay lai\n";
        cout << "--------------------------\n";
        cout << "Chon chuc nang: ";

        if (!nhapLuaChon(luaChon)) {
            luaChon = -1;
        }

        char tiepTuc;

        switch (luaChon) {
        case 1:
            do {
                nhapMayVanPhong();

                cout << "Ban co muon nhap tiep khong? (y/n): ";
                cin >> tiepTuc;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } while (tiepTuc == 'y' || tiepTuc == 'Y');
            break;

        case 2:
            do {
                nhapMayGiaiTri();

                cout << "Ban co muon nhap tiep khong? (y/n): ";
                cin >> tiepTuc;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } while (tiepTuc == 'y' || tiepTuc == 'Y');
            break;

        case 3:
            do {
                nhapMayChu();

                cout << "Ban co muon nhap tiep khong? (y/n): ";
                cin >> tiepTuc;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } while (tiepTuc == 'y' || tiepTuc == 'Y');
            break;

        case 4:
            ghiTatCaFile();
            break;

        case 5:
            docTatCaFile();
            break;

        case 0:
            break;

        default:
            cout << "Chuc nang khong ton tai!\n";
            break;
        }

        if (luaChon != 0) {
            dungNhapEnter();
        }
    } while (luaChon != 0);
}

void menuKhachHang() {
    int luaChon;

    do {
        xoaManHinh();

        cout << "---- Quan ly khach hang ----\n";
        cout << "1. Them khach hang\n";
        cout << "2. Ghi danh sach khach hang ra tap tin\n";
        cout << "3. Doc danh sach khach hang tu tap tin\n";
        cout << "0. Quay lai\n";
        cout << "----------------------------\n";
        cout << "Chon chuc nang: ";

        if (!nhapLuaChon(luaChon)) {
            luaChon = -1;
        }

        char tiepTuc;

        switch (luaChon) {
        case 1:
            do {
                nhapKhachHang();

                cout << "Ban co muon nhap tiep khach hang khong? (y/n): ";
                cin >> tiepTuc;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } while (tiepTuc == 'y' || tiepTuc == 'Y');
            break;

        case 2:
            ghiFileKhachHang();
            break;

        case 3:
            docFileKhachHang();
            break;

        case 0:
            break;

        default:
            cout << "Chuc nang khong ton tai!\n";
            break;
        }

        if (luaChon != 0) {
            dungNhapEnter();
        }
    } while (luaChon != 0);
}

void menuDonBan() {
    int luaChon;

    do {
        xoaManHinh();

        cout << "---- Quan ly don ban ----\n";
        cout << "1. Them don ban\n";
        cout << "2. Ghi danh sach don ban ra tap tin\n";
        cout << "3. Doc danh sach don ban tu tap tin\n";
        cout << "0. Quay lai\n";
        cout << "-------------------------\n";
        cout << "Chon chuc nang: ";

        if (!nhapLuaChon(luaChon)) {
            luaChon = -1;
        }

        char tiepTuc;

        switch (luaChon) {
        case 1:
            do {
                nhapDonBan();

                cout << "Ban co muon nhap tiep don ban khong? (y/n): ";
                cin >> tiepTuc;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } while (tiepTuc == 'y' || tiepTuc == 'Y');
            break;

        case 2:
            ghiFileDonBan();
            break;

        case 3:
            docFileDonBan();
            break;

        case 0:
            break;

        default:
            cout << "Chuc nang khong ton tai!\n";
            break;
        }

        if (luaChon != 0) {
            dungNhapEnter();
        }
    } while (luaChon != 0);
}

void menuTimKiem() {
    int luaChon;

    do {
        xoaManHinh();

        cout << "---- Tim kiem & Thong ke ----\n";
        cout << "1. Tim kiem may tinh theo ma\n";
        cout << "2. Loc ket qua theo ngay va luu file\n";
        cout << "3. Thong ke doanh so theo khach hang\n";
        cout << "0. Quay lai\n";
        cout << "-----------------------------\n";
        cout << "Chon chuc nang: ";

        if (!nhapLuaChon(luaChon)) {
            luaChon = -1;
        }

        switch (luaChon) {
        case 1:
            timKiemMayTinh();
            break;

        case 2:
            locKetQuaTheoNgay();
            break;

        case 3:
            thongKeDoanhSoKhachHang();
            break;

        case 0:
            break;

        default:
            cout << "Chuc nang khong ton tai!\n";
            break;
        }

        if (luaChon != 0) {
            dungNhapEnter();
        }
    } while (luaChon != 0);
}

void menu() {
    int luaChon;

    do {
        xoaManHinh();

        cout << "---- CONG TY TNHH AB ----\n";
        cout << "1. Quan ly may tinh\n";
        cout << "2. Quan ly khach hang\n";
        cout << "3. Quan ly don ban\n";
        cout << "4. Tim kiem & Thong ke\n";
        cout << "0. Thoat\n";
        cout << "-------------------------\n";
        cout << "Chon chuc nang: ";

        if (!nhapLuaChon(luaChon)) {
            luaChon = -1;
        }

        switch (luaChon) {
        case 1:
            menuMayTinh();
            break;

        case 2:
            menuKhachHang();
            break;

        case 3:
            menuDonBan();
            break;

        case 4:
            menuTimKiem();
            break;

        case 0:
            return;

        default:
            cout << "Chuc nang khong ton tai!\n";
            break;
        }

        if (luaChon != 0) {
            dungNhapEnter();
        }
    } while (true);
}

int main() {
    menu();
    return 0;
}

