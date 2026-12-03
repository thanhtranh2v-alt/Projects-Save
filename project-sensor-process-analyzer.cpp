#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ==== 1. Hằng số
const int NGUONG_KHO = 35;
const int CAN_DUOI = 0;
const int CAN_TREN = 100;

// ==== 2. Kiểu dữ liệu
struct CamBien {
    int doAm;
    bool hoatDong;
};

// ==== 3. Chữ Ký Hàm
// ==== 3.1. Hàm Logic Nghiệp Vụ
bool laDoAmHopLe(int doAm); 
bool coCanhBaoKho(int doAm);
bool nenTuoi(bool datKho, bool thietBiSanSang); 
vector<int> locHopLe(const vector<int>& nguon);
vector<int> locDangHoatDong(const vector<CamBien>& dsCamBien); 
bool thongKe(const vector<int>& dsDoAm, int& nhoNhat, int& lonNhat, double& trungBinh);
// ==== 3.2. Hàm Thuật Toán
void sortBubble(vector<int>& ds);
int linearSearch(const vector<int>& ds, int giaTriCanTim);
int binarySearch(vector<int>& ds, int giaTriCanTim);
// ==== 3.3. Hàm CRUD
void hienThiDanhSach(const vector<int>& ds); 
void nhapDanhSachMoi(vector<int>& ds);
bool themTaiViTri(vector<int>& ds, int viTri, int giaTri);
bool xoaTaiViTri(vector<int>& ds, int viTri);
bool suaTaiViTri(vector<int>& ds, int viTri, int giaTriMoi);
void check(const string& tenTest, bool dungKhong);
// ==== 3.4. Hàm Test - Kiểm Thử Và Menu
void test();
void clearInputBuffer(); 
void menu();

// ==== 4. Nhóm A: điều kiện đơn


bool laDoAmHopLe(int doAm) {
    return CAN_DUOI <= doAm && doAm <= CAN_TREN;
}

bool coCanhBaoKho(int doAm) {
    return doAm < NGUONG_KHO;
}

bool nenTuoi(bool datKho, bool thietBiSanSang) {
    return datKho && thietBiSanSang;
}

// ==== 5. Nhóm B: lọc

vector<int> locHopLe(const vector<int>& nguon) {
    vector<int> ketQua;
    for (int doAm : nguon) {
        if (laDoAmHopLe(doAm)) {
            ketQua.push_back(doAm);
        }
    }
    return ketQua;
}

vector<int> locDangHoatDong(const vector<CamBien>& dsCamBien) {
    vector<int> ketQua;
    for (const CamBien& camBien : dsCamBien) {
        if (camBien.hoatDong) {
            ketQua.push_back(camBien.doAm);
        }
    }
    return ketQua;
}

// ==== 6. Nhóm C: tổng hợp, quyết định

bool thongKe(const vector<int>& dsDoAm,
    int& nhoNhat, int& lonNhat,
    double& trungBinh) {
    if (dsDoAm.empty()) {
        return false;
    }

    nhoNhat = dsDoAm[0];
    lonNhat = dsDoAm[0];
    long long tong = 0;

    for (int doAm : dsDoAm) {
        if (doAm < nhoNhat) nhoNhat = doAm;
        if (doAm > lonNhat) lonNhat = doAm;
        tong += doAm;
    }

    trungBinh = static_cast<double>(tong) / dsDoAm.size();
    return true;
}

// ==== 7. Nhóm D: thuật toán tự viết

void sortBubble(vector<int>& ds) {
    // Dùng size_t với điều kiện i + 1 < size để tránh underflow khi ds rỗng.
    for (size_t i = 0; i + 1 < ds.size(); ++i) {
        bool daDoiCho = false;
        for (size_t j = 0; j + 1 < ds.size() - i; ++j) {
            if (ds[j] > ds[j + 1]) {
                int tam = ds[j];
                ds[j] = ds[j + 1];
                ds[j + 1] = tam;
                daDoiCho = true;
            }
        }
        if (!daDoiCho) break;
    }
}

int linearSearch(const vector<int>& ds, int giaTriCanTim) {
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i] == giaTriCanTim) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Tự sắp xếp danh sách nếu cần; vì vậy hàm có thể thay đổi thứ tự ds.
int binarySearch(vector<int>& ds, int giaTriCanTim) {
    
    int lo = 0;
    int hi = static_cast<int>(ds.size()) - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (ds[mid] == giaTriCanTim) return mid;
        if (ds[mid] < giaTriCanTim) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

// ==== 8. Nhóm E: thêm, xóa, sửa theo vị trí
// Vị trí bắt đầu từ 0. Thêm chấp nhận vị trí [0, size];
// xóa/sửa chấp nhận vị trí [0, size - 1]. Các hàm trả false nếu vị trí sai.


void hienThiDanhSach(const vector<int>& ds) {
    if (ds.empty()) {
        cout << "Danh sach rong.\n";
        return;
    }

    for (size_t i = 0; i < ds.size(); i++) {
        cout << i << ": " << ds[i] << "\n";
    }
    cout << endl;
}

void nhapDanhSachMoi(vector<int>& ds) {
    ds.clear();

    int soLuong;
    cout << "Nhap so luong phan tu: ";
    cin >> soLuong;

    if (soLuong < 0) {
        cout << "So luong khong hop le!\n";
        return;
    }

    cout << "Nhap " << soLuong << " gia tri:\n";
    for (int i = 0; i < soLuong; i++) {
        int giaTri;
        cin >> giaTri;
        ds.push_back(giaTri);
    }

    cout << "Da nhap danh sach moi.\n";
}
bool themTaiViTri(vector<int>& ds, int viTri, int giaTri) {
    if (viTri < 0 || static_cast<size_t>(viTri) > ds.size()) {
        return false;
    }
    ds.insert(ds.begin() + viTri, giaTri);
    return true;
}

bool xoaTaiViTri(vector<int>& ds, int viTri) {
    if (viTri < 0 || static_cast<size_t>(viTri) >= ds.size()) {
        return false;
    }
    ds.erase(ds.begin() + viTri);
    return true;
}

bool suaTaiViTri(vector<int>& ds, int viTri, int giaTriMoi) {
    if (viTri < 0 || static_cast<size_t>(viTri) >= ds.size()) {
        return false;
    }
    ds[viTri] = giaTriMoi;
    return true;
}

// ==== 9. Test (Kiểm thử)

int gTongLoi = 0;

void check(const string& tenTest, bool dungKhong) {
    if (dungKhong) {
        cout << "[PASS] " << tenTest << endl;
    }
    else {
        cout << "[FAIL] " << tenTest << endl;
        gTongLoi++;
    }
}

void test() {
    // ---------- NHÓM A ----------
    check("A1 - -1 - khong hop le", !laDoAmHopLe(-1));
    check("A1 - 0 - hop le", laDoAmHopLe(0));
    check("A1 - 100 - hop le", laDoAmHopLe(100));
    check("A1 - 101 - khong hop le", !laDoAmHopLe(101));

    check("A2 - 34 - canh bao kho", coCanhBaoKho(34));
    check("A2 - 35 - khong canh bao", !coCanhBaoKho(35));
    check("A2 - 36 - khong canh bao", !coCanhBaoKho(36));

    check("A3 - 0 0 - khong tuoi", !nenTuoi(false, false));
    check("A3 - 0 1 - khong tuoi", !nenTuoi(false, true));
    check("A3 - 1 0 - khong tuoi", !nenTuoi(true, false));
    check("A3 - 1 1 - tuoi", nenTuoi(true, true));

    // ---------- NHÓM B ----------
    vector<int> nguon = { -5, 0, 20, 34, 35, 70, 100, 101 };
    vector<int> mongDoi = { 0, 20, 34, 35, 70, 100 };
    check("B1 - du lieu hon hop", locHopLe(nguon) == mongDoi);
    check("B1 - du lieu hop le",
        locHopLe({ 50, 100 }) == vector<int>({ 50, 100 }));
    check("B1 - du lieu khong hop le", locHopLe({ -10, 101, 120 }).empty());
    check("B1 - danh sach rong", locHopLe({}).empty());

    vector<CamBien> dsCamBien = { {20, true}, {50, false}, {35, true} };
    check("B2 - cam bien hoat dong",
        locDangHoatDong(dsCamBien) == vector<int>({ 20, 35 }));
    check("B2 - khong co cam bien hoat dong",
        locDangHoatDong({ {20, false}, {35, false} }).empty());
    check("B2 - danh sach cam bien rong", locDangHoatDong({}).empty());

    // ---------- NHÓM C ----------
    int nhoNhat = 0, lonNhat = 0;
    double trungBinh = 0.0;
    check("C1 - tinh thong ke",
        thongKe({ 10, 20, 30 }, nhoNhat, lonNhat, trungBinh) &&
        nhoNhat == 10 && lonNhat == 30 && trungBinh == 20.0);
    check("C1 - mot phan tu",
        thongKe({ 35 }, nhoNhat, lonNhat, trungBinh) &&
        nhoNhat == 35 && lonNhat == 35 && trungBinh == 35.0);
    check("C1 - co so am",
        thongKe({ -5, 5 }, nhoNhat, lonNhat, trungBinh) &&
        nhoNhat == -5 && lonNhat == 5 && trungBinh == 0.0);
    check("C1 - danh sach rong",
        !thongKe({}, nhoNhat, lonNhat, trungBinh));

    // ---------- NHÓM D ----------
    vector<int> dsSapXep = { 3, 2, 1 };
    sortBubble(dsSapXep);
    check("D1 - sap xep nguoc", dsSapXep == vector<int>({ 1, 2, 3 }));

    vector<int> dsTrung = { 5, 5, 2 };
    sortBubble(dsTrung);
    check("D1 - phan tu trung", dsTrung == vector<int>({ 2, 5, 5 }));

    vector<int> dsRong;
    sortBubble(dsRong);
    check("D1 - danh sach rong", dsRong.empty());

    vector<int> dsTim = { 10, 20, 30, 40, 50 };
    check("D2 - linear tim dau", linearSearch(dsTim, 10) == 0);
    check("D2 - linear tim giua", linearSearch(dsTim, 30) == 2);
    check("D2 - linear tim cuoi", linearSearch(dsTim, 50) == 4);
    check("D2 - linear khong tim thay", linearSearch(dsTim, 25) == -1);
    check("D2 - linear danh sach rong", linearSearch({}, 25) == -1);

    vector<int> dsTimNhiPhan = { 10, 20, 30, 40, 50 };
    check("D3 - binary tim dau", binarySearch(dsTimNhiPhan, 10) == 0);
    check("D3 - binary tim giua", binarySearch(dsTimNhiPhan, 30) == 2);
    check("D3 - binary tim cuoi", binarySearch(dsTimNhiPhan, 50) == 4);
    check("D3 - binary khong tim thay", binarySearch(dsTimNhiPhan, 25) == -1);
    vector<int> dsChuaSapXep = { 40, 10, 30, 20 };
    check("D3 - binary tu sap xep danh sach",
        binarySearch(dsChuaSapXep, 30) == 2 &&
        dsChuaSapXep == vector<int>({ 10, 20, 30, 40 }));
    check("D3 - binary danh sach rong", binarySearch(dsRong, 25) == -1);

    // ---------- NHÓM E: CRUD ----------
    vector<int> dsCrud = { 10, 20, 30 };
    check("E1 - them vao dau",
        themTaiViTri(dsCrud, 0, 5) && dsCrud == vector<int>({ 5, 10, 20, 30 }));
    check("E1 - them vao giua",
        themTaiViTri(dsCrud, 2, 15) &&
        dsCrud == vector<int>({ 5, 10, 15, 20, 30 }));
    check("E1 - them vao cuoi",
        themTaiViTri(dsCrud, 5, 40) &&
        dsCrud == vector<int>({ 5, 10, 15, 20, 30, 40 }));
    check("E1 - tu choi vi tri them sai",
        !themTaiViTri(dsCrud, -1, 0) && !themTaiViTri(dsCrud, 7, 0));
    check("E2 - xoa o giua",
        xoaTaiViTri(dsCrud, 2) && dsCrud == vector<int>({ 5, 10, 20, 30, 40 }));
    check("E2 - xoa dau",
        xoaTaiViTri(dsCrud, 0) && dsCrud == vector<int>({ 10, 20, 30, 40 }));
    check("E2 - xoa cuoi",
        xoaTaiViTri(dsCrud, 3) && dsCrud == vector<int>({ 10, 20, 30 }));
    check("E2 - tu choi vi tri xoa sai",
        !xoaTaiViTri(dsCrud, -1) && !xoaTaiViTri(dsCrud, 3));
    check("E3 - sua o giua",
        suaTaiViTri(dsCrud, 1, 99) && dsCrud == vector<int>({ 10, 99, 30 }));
    check("E3 - sua dau va cuoi",
        suaTaiViTri(dsCrud, 0, 1) && suaTaiViTri(dsCrud, 2, 3) &&
        dsCrud == vector<int>({ 1, 99, 3 }));
    check("E3 - tu choi vi tri sua sai",
        !suaTaiViTri(dsCrud, -1, 0) && !suaTaiViTri(dsCrud, 3, 0));
    vector<int> dsCrudRong;
    check("E - xu ly danh sach rong",
        !xoaTaiViTri(dsCrudRong, 0) && !suaTaiViTri(dsCrudRong, 0, 1) &&
        themTaiViTri(dsCrudRong, 0, 7) && dsCrudRong == vector<int>({ 7 }));

    // ---------- TỔNG KẾT ----------
    cout << "\nTong so test: " << 49 << endl;
    cout << "Tong so test FAIL: " << gTongLoi << endl;
    if (gTongLoi == 0) cout << "ALL TEST PASSED!" << endl;
    else cout << "CAN SUA BUG!" << endl;
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
void menu() {
    vector<int> ds = {-1, -5, 10, 0, 40, 40, 50, 20, 10};
    int choice = -1;
    do {
        system("cls");
        cout << "\n1. Hien thi danh sach\n";
        cout << "2. Them\n";
        cout << "3. Xoa\n";
        cout << "4. Sua\n";
        cout << "5. Loc\n";
        cout << "6. Sap xep\n";
        cout << "7. Tim kiem tuyen tinh\n";
        cout << "8. Tim kiem nhi phan\n";
        cout << "9. Chay test\n";
        cout << "0. Thoat\n";
        cout << "Lua chon: ";

        if (!(cin >> choice)) {
            cout << "Lua Chon Chua Chinh Xac\n";
            clearInputBuffer();
            continue;
        }
        switch (choice) {
            case 1: {
                cout << "Danh sach hien tai\n";
                hienThiDanhSach(ds);
                break;
            }
            case 2: {
                // bool themTaiViTri(vector<int>& ds, int viTri, int giaTri);
                int viTri, giaTri;
                cout << "Nhap vi tri can tim: ";
                cin >> viTri;
                cout << "\nNhap vao gia tri can them: "; 
                cin >> giaTri; 
                if (themTaiViTri(ds, viTri, giaTri)) {
                    cout << "\nThem thanh cong\n";
                }
                else {
                    cout << "Them khong thanh cong, thu lai\n";
                }
                break;
            }
            case 3: {
                // bool xoaTaiViTri(vector<int>& ds, int viTri);
                int viTri;
                cout << "Nhap vao vi tri can xoa: ";
                cin >> viTri;
                if (xoaTaiViTri(ds, viTri)) {
                    cout << "\nXoa thanh cong\n";
                }
                else {
                    cout << "Xoa that bai, thu lai\n";
                }
                break;
            }
            case 4: {
                // bool suaTaiViTri(vector<int>& ds, int viTri, int giaTriMoi);
                int viTri, giaTriMoi;
                cout << "Moi nhap vao vi tri can sua: ";
                cin >> viTri;
                cout << "\nNhap vao gia tri moi: ";
                cin >> giaTriMoi;
                if (suaTaiViTri(ds, viTri, giaTriMoi)) {
                    cout << "\nSua thanh cong\n";
                }
                else {
                    cout << "Sua that bai, thu lai\n";
                }
                break;
            }
            case 5: {
                // vector<int> locHopLe(const vector<int>&nguon);
                vector<int> ketQua = locHopLe(ds);
                cout << "Ket qua sau khi loc: ";
                hienThiDanhSach(ketQua);
                break;
            }
            case 6: {
                // void sortBubble(vector<int>& ds)
                sortBubble(ds);
                cout << "\nSap xep du lieu hon hop thanh cong!\n";
                cout << endl;
                vector<int> ketQua = locHopLe(ds);
                cout << "Ket qua du lieu sau khi loc: ";
                hienThiDanhSach(ketQua);
                break;
            }
            case 7: {
                // int linearSearch(const vector<int>& ds, int giaTriCanTim);
                int giaTriCanTim, linear;
                cout << "\nNhap vao gia tri can tim: ";
                cin >> giaTriCanTim; 
                linear = linearSearch(ds, giaTriCanTim);
                if (linear == -1) {
                    cout << "\nKhong tim thay vi tri cam tim\n";
                }
                else {
                    cout << "Tim thanh cong!\n";
                    cout << "Gia tri cam tim xuat hien tai vi tri: " << linear; 
                }
                break;
            }
            case 8: {
                // int binarySearch(vector<int>&ds, int giaTriCanTim);
                int giaTriCanTim;
                cout << "\nNhap vao gia tri can tim: ";
                cin >> giaTriCanTim;

                if (!is_sorted(ds.begin(), ds.end())) {
                    cout << "Danh sach chua sap xep -> Tu dong sap xep lai:\n";
                    sortBubble(ds);
                    hienThiDanhSach(ds); // In lại để người dùng đối chiếu đúng vị trí mới
                }

                int viTri = binarySearch(ds, giaTriCanTim);
                if (viTri == -1) {
                    cout << "\nKhong tim thay gia tri can tim\n";
                }
                else {
                    cout << "Tim thanh cong! Xuat hien tai vi tri: " << viTri << "\n";
                }
                break;
            }
            case 9: {
                // void test()
                cout << "Bat dau kiem thu!\n";
                test();
                break;
            }
            case 0: {
                cout << "Cam on, da su dung chuong trinh!\n"; 
                break;
            }
            default: {
                cout << "Lua Chon Chua Chinh Xac, Vui Long Chon Lai. \n";
                break;
            }
        }
        system("pause");
        cout << "Press any key to continue..." << endl;
    } while (choice != 0);
}

int main() {
    // test();
    // return gTongLoi == 0 ? 0 : 1;
    menu(); 
}
