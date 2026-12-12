
/*================================ file utils.h ====================================*/

#ifndef UTILS_H
#define UTILS_H

#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

struct Ngay {
    int ngay;
    int thang;
    int nam;

    Ngay(int d = 0, int m = 0, int y = 0);
};

// --- Chuan hoa & kiem tra du lieu ---
int chuanHoaSo(long long val);
std::string chuanHoaChuoi(const std::string& s, const std::string& macDinh = "Chua biet");
bool ngayHopLe(int d, int m, int y);
long long doiNgayRaSo(const Ngay& ngay);

// --- Nhap lieu an toan ---
void nhapLuaChon(int& luaChon);
void nhapSoDuong(const std::string& nhan, int& kq);
void nhapChuoiKhongRong(const std::string& nhan, std::string& kq, const std::string& macDinh = "Chua biet");
void nhapNgayChuan(const std::string& tieuDe, Ngay& kq);

// --- Dieu khien man hinh ---
void xoaManHinh();
void dungNhapEnter();

// --- Doc / ghi file nhi phan co ban ---
bool ghiInt(std::ofstream& out, int val);
bool docInt(std::ifstream& in, int& val);
bool ghiString(std::ofstream& out, const std::string& s);
bool docString(std::ifstream& in, std::string& s);

template <typename T>
bool ghiVector(std::ofstream& out, const std::vector<T>& ds, bool (*ghiPhanTu)(std::ofstream&, const T&)) {
    int n = static_cast<int>(ds.size());
    if (!ghiInt(out, n)) return false;
    for (const auto& item : ds) {
        if (!ghiPhanTu(out, item)) return false;
    }
    return true;
}

#endif
 
/*=========================== file utils.cpp =============================*/

#include "utils.h"
#include <cstdlib>

using namespace std;

Ngay::Ngay(int d, int m, int y)
    : ngay(chuanHoaSo(d)), thang(chuanHoaSo(m)), nam(chuanHoaSo(y)) {}

int chuanHoaSo(long long val) {
    if (val <= 0 || val > numeric_limits<int>::max()) {
        return 0;
    }
    return static_cast<int>(val);
}

string chuanHoaChuoi(const string& s, const string& macDinh) {
    if (s.empty()) {
        return macDinh;
    }
    return s;
}

bool ngayHopLe(int d, int m, int y) {
    if (y < 1 || m < 1 || m > 12 || d < 1) return false;

    int soNgayTrongThang[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool laNamNhuan = (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
    if (laNamNhuan) {
        soNgayTrongThang[2] = 29;
    }

    return d <= soNgayTrongThang[m];
}

long long doiNgayRaSo(const Ngay& ngay) {
    return static_cast<long long>(ngay.nam) * 10000LL +
           static_cast<long long>(ngay.thang) * 100LL +
           static_cast<long long>(ngay.ngay);
}

void nhapLuaChon(int& luaChon) {
    while (!(cin >> luaChon)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Lua chon khong hop le, nhap lai: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void nhapSoDuong(const string& nhan, int& kq) {
    long long tam = 0;
    while (true) {
        cout << nhan;
        if (cin >> tam && tam > 0 && tam <= numeric_limits<int>::max()) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            kq = static_cast<int>(tam);
            return;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gia tri phai la so nguyen duong. Vui long nhap lai!\n";
    }
}

void nhapChuoiKhongRong(const string& nhan, string& kq, const string& macDinh) {
    string tam;
    while (true) {
        cout << nhan;
        getline(cin, tam);
        if (!tam.empty()) {
            kq = tam;
            return;
        }
        cout << "Khong duoc de trong! (Mac dinh: " << macDinh << ")\n";
    }
}

void nhapNgayChuan(const string& tieuDe, Ngay& kq) {
    int d, m, y;
    do {
        cout << tieuDe << "\n";
        nhapSoDuong("  Ngay: ", d);
        nhapSoDuong("  Thang: ", m);
        nhapSoDuong("  Nam: ", y);
        if (!ngayHopLe(d, m, y)) {
            cout << "Ngay thang nam khong hop le! Vui long nhap lai.\n";
        }
    } while (!ngayHopLe(d, m, y));

    kq = Ngay(d, m, y);
}

void xoaManHinh() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void dungNhapEnter() {
    cout << "\nNhan Enter de tiep tuc...";
    cin.get();
}

bool ghiInt(ofstream& out, int val) {
    out.write(reinterpret_cast<const char*>(&val), sizeof(val));
    return static_cast<bool>(out);
}

bool docInt(ifstream& in, int& val) {
    in.read(reinterpret_cast<char*>(&val), sizeof(val));
    return static_cast<bool>(in);
}

bool ghiString(ofstream& out, const string& s) {
    int len = static_cast<int>(s.size());
    if (!ghiInt(out, len)) return false;
    if (len > 0) {
        out.write(s.data(), len);
    }
    return static_cast<bool>(out);
}

bool docString(ifstream& in, string& s) {
    int len = 0;
    if (!docInt(in, len) || len < 0) return false;
    s.resize(len);
    if (len > 0) {
        in.read(&s[0], len);
    }
    return static_cast<bool>(in);
}









