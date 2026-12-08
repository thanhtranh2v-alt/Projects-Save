#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <limits>
#include <algorithm>
#include <cstdint>
#include <cstdlib>

using namespace std;

int chuanHoaSo(long long val) {
    if (val <= 0 || val > numeric_limits<int>::max()) return 0;
    return static_cast<int>(val);
}

string chuanHoaChuoi(const string& s) {
    return s.empty() ? "Chua biet" : s;
}

class CauHinh {
private:
    string boMachChu, cpu, boNho, luuTru;
public:
    CauHinh(string bmc = "", string c = "", string bn = "", string lt = "")
        : boMachChu(chuanHoaChuoi(bmc)), cpu(chuanHoaChuoi(c)),
          boNho(chuanHoaChuoi(bn)), luuTru(chuanHoaChuoi(lt)) {}
    string getBoMachChu() const { return boMachChu; }
    string getCPU() const { return cpu; }
    string getBoNho() const { return boNho; }
    string getLuuTru() const { return luuTru; }
};

class MayTinh {
protected:
    int maMay, cpcd;
    string tenMay;
    CauHinh cauHinh;
public:
    MayTinh(int ma = 0, string ten = "", CauHinh ch = CauHinh(), int chiPhi = 0)
        : maMay(chuanHoaSo(ma)), tenMay(chuanHoaChuoi(ten)),
          cauHinh(ch), cpcd(chuanHoaSo(chiPhi)) {}
    virtual ~MayTinh() = default;
    int getMaMay() const { return maMay; }
    string getTenMay() const { return tenMay; }
    CauHinh getCauHinh() const { return cauHinh; }
    int getCPCD() const { return cpcd; }
    virtual long long tinhGiaMua() const = 0;
};

class MayTinhVanPhong : public MayTinh {
protected:
    int congSuatNguon;
public:
    MayTinhVanPhong(int ma = 0, string ten = "", CauHinh ch = CauHinh(),
                    int chiPhi = 0, int psu = 0)
        : MayTinh(ma, ten, ch, chiPhi), congSuatNguon(chuanHoaSo(psu)) {}
    int getCongSuatNguon() const { return congSuatNguon; }
    long long tinhGiaMua() const override {
        return static_cast<long long>(cpcd) + static_cast<long long>(congSuatNguon) * 2000LL;
    }
};

class MayTinhGiaiTri : public MayTinhVanPhong {
private:
    string doHoa;
public:
    MayTinhGiaiTri(int ma = 0, string ten = "", CauHinh ch = CauHinh(),
                   int chiPhi = 0, int psu = 0, string gpu = "")
        : MayTinhVanPhong(ma, ten, ch, chiPhi, psu), doHoa(chuanHoaChuoi(gpu)) {}
    string getDoHoa() const { return doHoa; }
    long long tinhGiaMua() const override {
        long long phuPhiGpu = (doHoa == "Chua biet") ? 0LL : 3000000LL;
        return static_cast<long long>(cpcd)
             + static_cast<long long>(congSuatNguon) * 2500LL + phuPhiGpu;
    }
};

class MayChu : public MayTinh {
private:
    string linhKienChuyenDung;
public:
    MayChu(int ma = 0, string ten = "", CauHinh ch = CauHinh(),
           int chiPhi = 0, string lk = "")
        : MayTinh(ma, ten, ch, chiPhi), linhKienChuyenDung(chuanHoaChuoi(lk)) {}
    string getLinhKienChuyenDung() const { return linhKienChuyenDung; }
    long long tinhGiaMua() const override {
        long long phuPhiServer = (linhKienChuyenDung == "Chua biet") ? 2000000LL : 8000000LL;
        return static_cast<long long>(cpcd) * 2LL + phuPhiServer;
    }
};

class KhachHang {
private:
    int maKH;
    string tenKH, soDienThoai;
public:
    KhachHang(int ma = 0, string ten = "", string sdt = "")
        : maKH(chuanHoaSo(ma)), tenKH(chuanHoaChuoi(ten)), soDienThoai(chuanHoaChuoi(sdt)) {}
    int getMaKH() const { return maKH; }
    string getTenKH() const { return tenKH; }
    string getSoDienThoai() const { return soDienThoai; }
};

struct Ngay {
    int ngay, thang, nam;
    Ngay(int d = 0, int m = 0, int y = 0)
        : ngay(chuanHoaSo(d)), thang(chuanHoaSo(m)), nam(chuanHoaSo(y)) {}
};

class DonBan {
private:
    int maMay, maKH, soLuong;
    Ngay ngayMua;
public:
    DonBan(int mm = 0, int mkh = 0, Ngay nm = Ngay(), int sl = 0)
        : maMay(chuanHoaSo(mm)), maKH(chuanHoaSo(mkh)),
          soLuong(chuanHoaSo(sl)), ngayMua(nm) {}
    int getMaMay() const { return maMay; }
    int getMaKH() const { return maKH; }
    Ngay getNgayMua() const { return ngayMua; }
    int getSoLuong() const { return soLuong; }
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

void nhap(const string& nhan, int& kq) {
    do {
        cout << nhan;
        string s;
        getline(cin, s);
        long long val = 0;
        bool hopLe = !s.empty();
        for (char c : s) {
            if (c < '0' || c > '9') { hopLe = false; break; }
            if (val > (numeric_limits<int>::max() - (c - '0')) / 10) { hopLe = false; break; }
            val = val * 10 + (c - '0');
        }
        kq = hopLe ? chuanHoaSo(val) : 0;
        if (kq == 0) cout << "Chi duoc nhap so nguyen duong hop le, nhap lai!\n";
    } while (kq == 0);
}

void nhap(const string& nhan, string& kq, int loai = 1) {
    bool hopLe;
    do {
        cout << nhan;
        getline(cin, kq);
        kq = chuanHoaChuoi(kq);
        hopLe = (kq != "Chua biet");

        if (hopLe && loai == 3) {
            hopLe = kq.length() == 10 && kq[0] == '0';
            for (char c : kq)
                if (c < '0' || c > '9') hopLe = false;
        } else if (hopLe) {
            bool coChuCai = false;
            for (char c : kq) {
                bool laChu = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
                bool laSo = (c >= '0' && c <= '9');
                if (laChu) coChuCai = true;
                if (loai == 2) {
                    if (!laChu && c != ' ') { hopLe = false; break; }
                } else {
                    bool kyTuChoPhep = c == ' ' || c == '-' || c == '.' || c == '/';
                    if (!laChu && !laSo && !kyTuChoPhep) { hopLe = false; break; }
                }
            }
            if (!coChuCai) hopLe = false;
        }
        if (!hopLe) cout << "Du lieu khong hop le, vui long nhap lai!\n";
    } while (!hopLe);
}

void nhapThongTinChung(int& ma, string& ten, CauHinh& ch, int& cpcd) {
    string bmc, cpu, bn, lt;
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
    if (y < 1900 || m < 1 || m > 12 || d < 1) return false;
    int ngayTrongThang[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)) ngayTrongThang[2] = 29;
    return d <= ngayTrongThang[m];
}

bool maMayDaTonTai(int ma) {
    for (const auto& x : dsVanPhong) if (x.getMaMay() == ma) return true;
    for (const auto& x : dsGiaiTri) if (x.getMaMay() == ma) return true;
    for (const auto& x : dsMayChu) if (x.getMaMay() == ma) return true;
    return false;
}

bool maKhachDaTonTai(int ma) {
    for (const auto& x : dsKhachHang) if (x.getMaKH() == ma) return true;
    return false;
}

void nhapMayVanPhong() {
    int ma, cpcd, psu;
    string ten;
    CauHinh ch;
    nhapThongTinChung(ma, ten, ch, cpcd);
    if (maMayDaTonTai(ma)) { cout << "Ma may da ton tai, khong them!\n"; return; }
    nhap("Nhap cong suat nguon: ", psu);
    dsVanPhong.emplace_back(ma, ten, ch, cpcd, psu);
}

void nhapMayGiaiTri() {
    int ma, cpcd, psu;
    string ten, gpu;
    CauHinh ch;
    nhapThongTinChung(ma, ten, ch, cpcd);
    if (maMayDaTonTai(ma)) { cout << "Ma may da ton tai, khong them!\n"; return; }
    nhap("Nhap cong suat nguon: ", psu);
    nhap("Nhap do hoa (GPU): ", gpu);
    dsGiaiTri.emplace_back(ma, ten, ch, cpcd, psu, gpu);
}

void nhapMayChu() {
    int ma, cpcd;
    string ten, lk;
    CauHinh ch;
    nhapThongTinChung(ma, ten, ch, cpcd);
    if (maMayDaTonTai(ma)) { cout << "Ma may da ton tai, khong them!\n"; return; }
    nhap("Nhap linh kien chuyen dung: ", lk);
    dsMayChu.emplace_back(ma, ten, ch, cpcd, lk);
}

void nhapKhachHang() {
    int ma;
    string ten, sdt;
    nhap("Nhap ma khach hang: ", ma);
    if (maKhachDaTonTai(ma)) { cout << "Ma khach hang da ton tai, khong them!\n"; return; }
    nhap("Nhap ten khach hang: ", ten, 2);
    nhap("Nhap so dien thoai: ", sdt, 3);
    dsKhachHang.emplace_back(ma, ten, sdt);
}

void nhapDonBan() {
    int maMay, maKH, d, m, y, soLuong;
    nhap("Nhap ma may tinh: ", maMay);
    if (!maMayDaTonTai(maMay)) { cout << "Ma may khong ton tai!\n"; return; }
    nhap("Nhap ma khach hang: ", maKH);
    if (!maKhachDaTonTai(maKH)) { cout << "Ma khach hang khong ton tai!\n"; return; }
    do {
        cout << "-- Nhap ngay mua --\n";
        nhap("  Ngay: ", d);
        nhap("  Thang: ", m);
        nhap("  Nam: ", y);
        if (!ngayHopLe(d, m, y)) cout << "Ngay thang nam khong hop le, vui long nhap lai!\n";
    } while (!ngayHopLe(d, m, y));
    nhap("Nhap so luong: ", soLuong);
    dsDonBan.emplace_back(maMay, maKH, Ngay(d, m, y), soLuong);
}

// Các hàm ghi/đọc nhị phân chỉ lưu dữ liệu trường dữ liệu,
// không bao giờ ghi trực tiếp object hoặc con trỏ.
void ghiInt(ofstream& f, int32_t x) { f.write(reinterpret_cast<const char*>(&x), sizeof(x)); }
bool docInt(ifstream& f, int32_t& x) { f.read(reinterpret_cast<char*>(&x), sizeof(x)); return f.good(); }

void ghiString(ofstream& f, const string& s) {
    uint32_t len = static_cast<uint32_t>(s.size());
    f.write(reinterpret_cast<const char*>(&len), sizeof(len));
    if (len) f.write(s.data(), len);
}

bool docString(ifstream& f, string& s) {
    uint32_t len = 0;
    f.read(reinterpret_cast<char*>(&len), sizeof(len));
    if (!f.good() || len > 1048576) { s.clear(); return false; }
    s.resize(len);
    if (len) f.read(&s[0], len);
    return f.good();
}

void ghiHeader(ofstream& f, const char* magic) { ghiString(f, magic); }
bool docHeader(ifstream& f, const char* magic) { string s; return docString(f, s) && s == magic; }

bool ghiCount(ofstream& f, size_t n) {
    if (n > 100000) return false;
    uint32_t x = static_cast<uint32_t>(n);
    f.write(reinterpret_cast<const char*>(&x), sizeof(x));
    return f.good();
}

bool docCount(ifstream& f, size_t& n) {
    uint32_t x = 0;
    f.read(reinterpret_cast<char*>(&x), sizeof(x));
    if (!f.good() || x > 100000) return false;
    n = x;
    return true;
}

void ghiCauHinh(ofstream& f, const CauHinh& ch) {
    ghiString(f, ch.getBoMachChu()); ghiString(f, ch.getCPU());
    ghiString(f, ch.getBoNho()); ghiString(f, ch.getLuuTru());
}
bool docCauHinh(ifstream& f, CauHinh& ch) {
    string a,b,c,d;
    if (!docString(f,a)||!docString(f,b)||!docString(f,c)||!docString(f,d)) return false;
    ch = CauHinh(a,b,c,d); return true;
}

void ghiMayVanPhong(ofstream& f, const MayTinhVanPhong& x) {
    ghiInt(f,x.getMaMay()); ghiString(f,x.getTenMay()); ghiCauHinh(f,x.getCauHinh());
    ghiInt(f,x.getCPCD()); ghiInt(f,x.getCongSuatNguon());
}
bool docMayVanPhong(ifstream& f, MayTinhVanPhong& x) {
    int32_t ma=0,cp=0,ps=0; string ten; CauHinh ch;
    if(!docInt(f,ma)||!docString(f,ten)||!docCauHinh(f,ch)||!docInt(f,cp)||!docInt(f,ps)) return false;
    x=MayTinhVanPhong(ma,ten,ch,cp,ps); return true;
}
void ghiMayGiaiTri(ofstream& f, const MayTinhGiaiTri& x) {
    ghiInt(f,x.getMaMay()); ghiString(f,x.getTenMay()); ghiCauHinh(f,x.getCauHinh());
    ghiInt(f,x.getCPCD()); ghiInt(f,x.getCongSuatNguon()); ghiString(f,x.getDoHoa());
}
bool docMayGiaiTri(ifstream& f, MayTinhGiaiTri& x) {
    int32_t ma=0,cp=0,ps=0; string ten,gpu; CauHinh ch;
    if(!docInt(f,ma)||!docString(f,ten)||!docCauHinh(f,ch)||!docInt(f,cp)||!docInt(f,ps)||!docString(f,gpu)) return false;
    x=MayTinhGiaiTri(ma,ten,ch,cp,ps,gpu); return true;
}
void ghiMayChu(ofstream& f, const MayChu& x) {
    ghiInt(f,x.getMaMay()); ghiString(f,x.getTenMay()); ghiCauHinh(f,x.getCauHinh());
    ghiInt(f,x.getCPCD()); ghiString(f,x.getLinhKienChuyenDung());
}
bool docMayChu(ifstream& f, MayChu& x) {
    int32_t ma=0,cp=0; string ten,lk; CauHinh ch;
    if(!docInt(f,ma)||!docString(f,ten)||!docCauHinh(f,ch)||!docInt(f,cp)||!docString(f,lk)) return false;
    x=MayChu(ma,ten,ch,cp,lk); return true;
}

void ghiTatCaFile() {
    ofstream f("MayTinhVanPhong.bin",ios::binary|ios::trunc); ghiHeader(f,"VP1");
    if(!ghiCount(f,dsVanPhong.size())) { cout<<"Danh sach qua lon!\n"; return; }
    for(const auto& x:dsVanPhong) ghiMayVanPhong(f,x); f.close();

    f.open("MayTinhGiaiTri.bin",ios::binary|ios::trunc); ghiHeader(f,"GT1");
    if(!ghiCount(f,dsGiaiTri.size())) { cout<<"Danh sach qua lon!\n"; return; }
    for(const auto& x:dsGiaiTri) ghiMayGiaiTri(f,x); f.close();

    f.open("MayChu.bin",ios::binary|ios::trunc); ghiHeader(f,"MC1");
    if(!ghiCount(f,dsMayChu.size())) { cout<<"Danh sach qua lon!\n"; return; }
    for(const auto& x:dsMayChu) ghiMayChu(f,x); f.close();
    cout<<"Da ghi du lieu may tinh ra 3 file!\n";
}

void docTatCaFile() {
    ifstream f("MayTinhVanPhong.bin",ios::binary); if(f.is_open()) {
        size_t n=0; vector<MayTinhVanPhong> tmp;
        if(docHeader(f,"VP1")&&docCount(f,n)) { tmp.reserve(n); bool ok=true;
            for(size_t i=0;i<n;i++){MayTinhVanPhong x; if(!docMayVanPhong(f,x)){ok=false;break;} tmp.push_back(x);} if(ok) dsVanPhong.swap(tmp); }
        f.close();
    }
    f.open("MayTinhGiaiTri.bin",ios::binary); if(f.is_open()) {
        size_t n=0; vector<MayTinhGiaiTri> tmp;
        if(docHeader(f,"GT1")&&docCount(f,n)){tmp.reserve(n);bool ok=true;
            for(size_t i=0;i<n;i++){MayTinhGiaiTri x;if(!docMayGiaiTri(f,x)){ok=false;break;}tmp.push_back(x);}if(ok)dsGiaiTri.swap(tmp);} f.close();
    }
    f.open("MayChu.bin",ios::binary); if(f.is_open()) {
        size_t n=0; vector<MayChu> tmp;
        if(docHeader(f,"MC1")&&docCount(f,n)){tmp.reserve(n);bool ok=true;
            for(size_t i=0;i<n;i++){MayChu x;if(!docMayChu(f,x)){ok=false;break;}tmp.push_back(x);}if(ok)dsMayChu.swap(tmp);} f.close();
    }
    cout<<"Da doc du lieu may tinh tu file!\n";
}

void ghiFileKhachHang() {
    ofstream f("KhachHang.bin",ios::binary|ios::trunc); ghiHeader(f,"KH1"); ghiCount(f,dsKhachHang.size());
    for(const auto& x:dsKhachHang){ghiInt(f,x.getMaKH());ghiString(f,x.getTenKH());ghiString(f,x.getSoDienThoai());}f.close();
}
void docFileKhachHang() {
    ifstream f("KhachHang.bin",ios::binary);if(f.is_open()){size_t n=0;vector<KhachHang> tmp;if(docHeader(f,"KH1")&&docCount(f,n)){tmp.reserve(n);bool ok=true;
        for(size_t i=0;i<n;i++){int32_t ma;string ten,sdt;if(!docInt(f,ma)||!docString(f,ten)||!docString(f,sdt)){ok=false;break;}tmp.emplace_back(ma,ten,sdt);}if(ok)dsKhachHang.swap(tmp);}f.close();}
}

void ghiNgay(ofstream& f,const Ngay& n){ghiInt(f,n.ngay);ghiInt(f,n.thang);ghiInt(f,n.nam);}
bool docNgay(ifstream& f,Ngay& n){int32_t d=0,m=0,y=0;if(!docInt(f,d)||!docInt(f,m)||!docInt(f,y))return false;n=Ngay(d,m,y);return ngayHopLe(d,m,y);}
void ghiFileDonBan(){ofstream f("DonBan.bin",ios::binary|ios::trunc);ghiHeader(f,"DB1");ghiCount(f,dsDonBan.size());
    for(const auto& x:dsDonBan){ghiInt(f,x.getMaMay());ghiInt(f,x.getMaKH());ghiNgay(f,x.getNgayMua());ghiInt(f,x.getSoLuong());}f.close();}
void docFileDonBan(){ifstream f("DonBan.bin",ios::binary);if(f.is_open()){size_t n=0;vector<DonBan>tmp;if(docHeader(f,"DB1")&&docCount(f,n)){tmp.reserve(n);bool ok=true;
        for(size_t i=0;i<n;i++){int32_t maM=0,maK=0,sl=0;Ngay n;if(!docInt(f,maM)||!docInt(f,maK)||!docNgay(f,n)||!docInt(f,sl)){ok=false;break;}tmp.emplace_back(maM,maK,n,sl);}if(ok)dsDonBan.swap(tmp);}f.close();}}

const MayTinh* timMayTheoMa(int ma,string& loai){
    for(const auto& x:dsVanPhong)if(x.getMaMay()==ma){loai="May tinh van phong";return &x;}
    for(const auto& x:dsGiaiTri)if(x.getMaMay()==ma){loai="May tinh giai tri";return &x;}
    for(const auto& x:dsMayChu)if(x.getMaMay()==ma){loai="May chu";return &x;}
    return nullptr;
}
const KhachHang* timKhachTheoMa(int ma){for(const auto& x:dsKhachHang)if(x.getMaKH()==ma)return &x;return nullptr;}

bool timKiemMayTinh(){int ma;nhap("Nhap ma may tinh can tim: ",ma);string loai;const MayTinh*mt=timMayTheoMa(ma,loai);
    if(!mt){cout<<"Khong tim thay may tinh co ma "<<ma<<"!\n";return true;}
    CauHinh ch=mt->getCauHinh();cout<<"\n=== TIM THAY MAY TINH ===\n"<<"Ma may: "<<mt->getMaMay()<<"\nTen may: "<<mt->getTenMay()<<"\nLoai may: "<<loai<<"\nCau hinh:\n";
    cout<<"  + "<<ch.getBoMachChu()<<"\n  + "<<ch.getCPU()<<"\n  + "<<ch.getBoNho()<<"\n  + "<<ch.getLuuTru()<<"\nCPCD: "<<mt->getCPCD()<<"\nGia mua: "<<mt->tinhGiaMua()<<"\n";
    bool co=false;for(const auto& db:dsDonBan)if(db.getMaMay()==ma){co=true;Ngay n=db.getNgayMua();const KhachHang*kh=timKhachTheoMa(db.getMaKH());
        cout<<"+ Ma KH: "<<db.getMaKH()<<" | Ten KH: "<<(kh?kh->getTenKH():"Chua ro")<<" | SDT: "<<(kh?kh->getSoDienThoai():"Chua ro")<<" | Ngay mua: "<<n.ngay<<"/"<<n.thang<<"/"<<n.nam<<" | SL: "<<db.getSoLuong()<<" | Thanh tien: "<<1LL*db.getSoLuong()*mt->tinhGiaMua()<<"\n";}
    if(!co)cout<<"May nay chua co khach hang nao mua.\n";return true;
}

long long doiNgayRaSo(const Ngay& n){return 1LL*n.nam*10000+n.thang*100+n.ngay;}
void nhapNgayChuan(const string& tieuDe,Ngay& kq){int d,m,y;do{cout<<tieuDe<<"\n";nhap("  Ngay: ",d);nhap("  Thang: ",m);nhap("  Nam: ",y);if(!ngayHopLe(d,m,y))cout<<"Ngay thang nam khong hop le, nhap lai!\n";}while(!ngayHopLe(d,m,y));kq=Ngay(d,m,y);}

void locKetQuaTheoNgay(){int ma;nhap("Nhap ma may tinh can loc: ",ma);string loai;const MayTinh*mt=timMayTheoMa(ma,loai);if(!mt){cout<<"Khong tim thay may tinh co ma "<<ma<<"!\n";return;}Ngay bd,kt;nhapNgayChuan("-- Nhap ngay bat dau --",bd);do{nhapNgayChuan("-- Nhap ngay ket thuc --",kt);if(doiNgayRaSo(kt)<doiNgayRaSo(bd))cout<<"Ngay ket thuc phai lon hon hoac bang ngay bat dau!\n";}while(doiNgayRaSo(kt)<doiNgayRaSo(bd));
    ofstream f("KetQuaLoc.txt",ios::trunc);CauHinh ch=mt->getCauHinh();cout<<"\n=== KET QUA LOC ===\nMay: "<<mt->getTenMay()<<" (Ma "<<mt->getMaMay()<<") - "<<loai<<"\n";
    if(f.is_open()){f<<"MaMay|TenMay|LoaiMay|BoMachChu|CPU|BoNho|LuuTru|GiaMua\n"<<mt->getMaMay()<<"|"<<mt->getTenMay()<<"|"<<loai<<"|"<<ch.getBoMachChu()<<"|"<<ch.getCPU()<<"|"<<ch.getBoNho()<<"|"<<ch.getLuuTru()<<"|"<<mt->tinhGiaMua()<<"\n"<<"MaKH|TenKH|SDT|NgayMua|SoLuong|ThanhTien\n";}bool co=false;
    for(const auto& db:dsDonBan)if(db.getMaMay()==ma){Ngay n=db.getNgayMua();long long so=doiNgayRaSo(n);if(so>=doiNgayRaSo(bd)&&so<=doiNgayRaSo(kt)){co=true;const KhachHang*kh=timKhachTheoMa(db.getMaKH());string ten=kh?kh->getTenKH():"Chua ro",sdt=kh?kh->getSoDienThoai():"Chua ro";long long tt=1LL*db.getSoLuong()*mt->tinhGiaMua();cout<<"- Ma KH: "<<db.getMaKH()<<" | Ten KH: "<<ten<<" | SDT: "<<sdt<<" | Ngay: "<<n.ngay<<"/"<<n.thang<<"/"<<n.nam<<" | SL: "<<db.getSoLuong()<<" | Thanh tien: "<<tt<<"\n";if(f.is_open())f<<db.getMaKH()<<"|"<<ten<<"|"<<sdt<<"|"<<n.ngay<<"/"<<n.thang<<"/"<<n.nam<<"|"<<db.getSoLuong()<<"|"<<tt<<"\n";}}
    if(!co){cout<<"Khong co don ban trong khoang thoi gian nay.\n";if(f.is_open())f<<"Khong co don ban trong khoang thoi gian nay.\n";}if(f.is_open()){f.close();cout<<"Da luu KetQuaLoc.txt\n";}
}

void thongKeDoanhSo(){cout<<"\n=== THONG KE DOANH SO THEO KHACH HANG ===\n";bool co=false;for(const auto&kh:dsKhachHang){long long vp=0,gt=0,mc=0;for(const auto&db:dsDonBan)if(db.getMaKH()==kh.getMaKH()){string loai;const MayTinh*mt=timMayTheoMa(db.getMaMay(),loai);if(mt){long long tien=1LL*db.getSoLuong()*mt->tinhGiaMua();if(loai=="May tinh van phong")vp+=tien;else if(loai=="May tinh giai tri")gt+=tien;else mc+=tien;}}long long tong=vp+gt+mc;if(tong>0){co=true;cout<<"Khach hang: "<<kh.getTenKH()<<" (Ma: "<<kh.getMaKH()<<", SDT: "<<kh.getSoDienThoai()<<")\n"<<"  - May tinh van phong: "<<vp<<"\n  - May tinh giai tri: "<<gt<<"\n  - May chu: "<<mc<<"\n  => Tong: "<<tong<<"\n\n";}}if(!co)cout<<"Chua co khach hang nao phat sinh giao dich.\n";}

void chonCoDung(const string& tieuDe, const vector<string>& cacLuaChon, int& chucNang) {
    cout<<tieuDe;for(size_t i=0;i<cacLuaChon.size();++i)cout<<(i+1)<<". "<<cacLuaChon[i]<<"\n";cout<<"0. Quay lai\nChon chuc nang: ";
    cin>>chucNang;if(!cin){cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');chucNang=-1;return;}cin.ignore(numeric_limits<streamsize>::max(),'\n');
}

void menuMayTinh(){int c;do{xoaManHinh();cout<<"---- Quan ly may tinh ----\n";cout<<"1. Nhap may tinh van phong\n2. Nhap may tinh giai tri\n3. Nhap may chu\n4. Ghi ra file\n5. Doc tu file\n0. Quay lai\nChon: ";cin>>c;if(!cin){cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');c=-1;}else cin.ignore(numeric_limits<streamsize>::max(),'\n');char tiep;if(c==1){do{nhapMayVanPhong();cout<<"Nhap tiep? (y/n): ";cin>>tiep;cin.ignore(numeric_limits<streamsize>::max(),'\n');}while(tiep=='y'||tiep=='Y');}else if(c==2){do{nhapMayGiaiTri();cout<<"Nhap tiep? (y/n): ";cin>>tiep;cin.ignore(numeric_limits<streamsize>::max(),'\n');}while(tiep=='y'||tiep=='Y');}else if(c==3){do{nhapMayChu();cout<<"Nhap tiep? (y/n): ";cin>>tiep;cin.ignore(numeric_limits<streamsize>::max(),'\n');}while(tiep=='y'||tiep=='Y');}else if(c==4)ghiTatCaFile();else if(c==5)docTatCaFile();else if(c!=0)cout<<"Chuc nang khong ton tai!\n";if(c!=0){cout<<"Go enter de tiep tuc...";cin.get();}}while(c!=0);}
void menuKhachHang(){int c;do{xoaManHinh();cout<<"---- Quan ly khach hang ----\n1. Them khach hang\n2. Ghi ra file\n3. Doc tu file\n0. Quay lai\nChon: ";cin>>c;if(!cin){cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');c=-1;}else cin.ignore(numeric_limits<streamsize>::max(),'\n');char tiep;if(c==1){do{nhapKhachHang();cout<<"Nhap tiep? (y/n): ";cin>>tiep;cin.ignore(numeric_limits<streamsize>::max(),'\n');}while(tiep=='y'||tiep=='Y');}else if(c==2)ghiFileKhachHang();else if(c==3)docFileKhachHang();else if(c!=0)cout<<"Chuc nang khong ton tai!\n";if(c!=0){cout<<"Go enter de tiep tuc...";cin.get();}}while(c!=0);}
void menuDonBan(){int c;do{xoaManHinh();cout<<"---- Quan ly don ban ----\n1. Them don ban\n2. Ghi ra file\n3. Doc tu file\n0. Quay lai\nChon: ";cin>>c;if(!cin){cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');c=-1;}else cin.ignore(numeric_limits<streamsize>::max(),'\n');char tiep;if(c==1){do{nhapDonBan();cout<<"Nhap tiep? (y/n): ";cin>>tiep;cin.ignore(numeric_limits<streamsize>::max(),'\n');}while(tiep=='y'||tiep=='Y');}else if(c==2)ghiFileDonBan();else if(c==3)docFileDonBan();else if(c!=0)cout<<"Chuc nang khong ton tai!\n";if(c!=0){cout<<"Go enter de tiep tuc...";cin.get();}}while(c!=0);}
void menuTimKiem(){int c;do{xoaManHinh();cout<<"---- Tim kiem & Thong ke ----\n1. Tim may theo ma\n2. Loc theo ngay va ghi KetQuaLoc.txt\n3. Thong ke doanh so khach hang\n0. Quay lai\nChon: ";cin>>c;if(!cin){cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');c=-1;}else cin.ignore(numeric_limits<streamsize>::max(),'\n');if(c==1)timKiemMayTinh();else if(c==2)locKetQuaTheoNgay();else if(c==3)thongKeDoanhSo();else if(c!=0)cout<<"Chuc nang khong ton tai!\n";if(c!=0){cout<<"Go enter de tiep tuc...";cin.get();}}while(c!=0);}

int main(){int c;do{xoaManHinh();cout<<"---- CONG TY TNHH AB ----\n1. Quan ly may tinh\n2. Quan ly khach hang\n3. Quan ly don ban\n4. Tim kiem & Thong ke\n0. Thoat\nChon: ";cin>>c;if(!cin){cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');c=-1;}else cin.ignore(numeric_limits<streamsize>::max(),'\n');if(c==1)menuMayTinh();else if(c==2)menuKhachHang();else if(c==3)menuDonBan();else if(c==4)menuTimKiem();else if(c!=0)cout<<"Chuc nang khong ton tai!\n";if(c!=0){cout<<"Go enter de tiep tuc...";cin.get();}}while(c!=0);return 0;}
