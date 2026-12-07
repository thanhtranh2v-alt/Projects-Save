#ifndef NHAP_AN_TOAN_H
#define NHAP_AN_TOAN_H

#include <iostream>
#include <sstream>
#include <string>
#include <cctype>

using namespace std;
string lamSachDauCuoiVaKhoangTrang(const string& s) {
    string locKyTu;
    locKyTu.reserve(s.size());

    for (unsigned char ch : s) {
        if (ch == '\t') {
            locKyTu.push_back(' ');
            continue;
        }
        if (ch < 32 || ch == 127) {
            continue;
        }
        locKyTu.push_back(static_cast<char>(ch));
    }

    string ketQua;
    ketQua.reserve(locKyTu.size());
    bool truocLaKhoangTrang = true;

    for (unsigned char ch : locKyTu) {
        if (ch == ' ') {
            if (!truocLaKhoangTrang) {
                ketQua.push_back(' ');
                truocLaKhoangTrang = true;
            }
        } else {
            ketQua.push_back(static_cast<char>(ch));
            truocLaKhoangTrang = false;
        }
    }

    if (!ketQua.empty() && ketQua.back() == ' ') {
        ketQua.pop_back();
    }

    return ketQua;
}

bool laChuoiHopLe(const string& s, bool camSo) {
    if (s.empty()) return false;

    bool coChuCai = false;

    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(s[i]);

        if (ch >= 0x80) {
            coChuCai = true;
        } else if (isalpha(ch)) {
            coChuCai = true;
        } else if (isdigit(ch)) {
            if (camSo) {
                return false;
            }
        } else if (ch == ' ' || ch == '-' || ch == '_' || ch == '.' || ch == '+') {
        } else {
            return false;
        }
    }

    return coChuCai;
}

int nhapSoAnToan(const string& loiNhac) {
    cout << loiNhac;
    string line;
    if (!getline(cin, line)) return 0;

    string sach = lamSachDauCuoiVaKhoangTrang(line);
    if (sach.empty()) return 0;

    for (unsigned char ch : sach) {
        if (!isdigit(ch)) {
            return 0;
        }
    }

    stringstream ss(sach);
    long long val = 0;
    if (!(ss >> val)) {
        return 0;
    }

    return chuanHoaSo(val);
}

string nhapChuoiAnToan(const string& loiNhac, bool camSo = false) {
    cout << loiNhac;
    string s;
    if (!getline(cin, s)) return "Chua biet";

    string sach = lamSachDauCuoiVaKhoangTrang(s);
    if (!laChuoiHopLe(sach, camSo)) {
        return "Chua biet";
    }

    return chuanHoaChuoi(sach);
}
