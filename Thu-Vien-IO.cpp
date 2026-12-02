#ifndef BINARY_IO_H
#define BINARY_IO_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <type_traits> // Dùng để chặn truyền nhầm con trỏ thô

using namespace std;

namespace BinaryIO {
    // 1. Kiểu dữ liệu nguyên thủy
    template<typename T>
    void write(ofstream& ofs, const T& data) {
        // Bẫy bảo vệ lúc biên dịch: Báo lỗi nếu lỡ truyền con trỏ thô (int*, char*...) vào đây
        static_assert(!is_pointer<T>::value, "Loi: Khong the ghi truc tiep con tro tho! Hay dung ham danh cho con tro/danh sach.");
        ofs.write(reinterpret_cast<const char*>(&data), sizeof(T));
    }

    template <typename T>
    void read(ifstream& ifs, T& data) {
        static_assert(!is_pointer<T>::value, "Loi: Khong the doc truc tiep con tro tho!");
        ifs.read(reinterpret_cast<char*>(&data), sizeof(T));
    }

    // Kiểu chuỗi ký tự - string
    inline void write(ofstream& ofs, const string& str) {
        size_t len = str.length();
        write(ofs, len);
        if (len > 0) {
            ofs.write(str.c_str(), len);
        }
    }

    inline void read(ifstream& ifs, string& str) {
        size_t len = 0;
        read(ifs, len);
        if (ifs.good() && len > 0) {
            str.resize(len);
            ifs.read(&str[0], len);
        } else {
            str.clear();
        }
    }

    // Kiểu mảng động: vector<...>
    template <typename T>
    void write(ofstream& ofs, const vector<T>& vec) {
        size_t size = vec.size();
        write(ofs, size); // Ghi số lượng phần tử trước
        for (const auto& item : vec) {
            write(ofs, item); // Tự động gọi đúng hàm write tương ứng với kiểu T
        }
    }

    template <typename T>
    void read(ifstream& ifs, vector<T>& vec) {
        size_t size = 0;
        read(ifs, size); // Đọc số lượng phần tử
        if (ifs.good()) {
            vec.resize(size);
            for (size_t i = 0; i < size; ++i) {
                read(ifs, vec[i]); // Tự động gọi đúng hàm read tương ứng với kiểu T
            }
        } else {
            vec.clear();
        }
    }

    // Kiểu class/struct
    template <typename BasePtr>
    void writePolyList(ofstream& ofs, const vector<BasePtr>& list) {
        size_t size = list.size();
        write(ofs, size);
        for (const auto& ptr : list) {
            int type = static_cast<int>(ptr->getLoai()); // 1. Ghi mã loại đối tượng trước
            write(ofs, type);
            ptr->ghiTapTin(ofs);                         // 2. Ghi dữ liệu chi tiết của đối tượng đó
        }
    }

    template <typename BasePtr, typename FactoryFunc>
    void readPolyList(ifstream& ifs, vector<BasePtr>& list, FactoryFunc createObjectByType) {
        // Dọn dẹp danh sách cũ tránh rò rỉ bộ nhớ (Memory Leak)
        for (auto ptr : list) delete ptr;
        list.clear();

        size_t size = 0;
        read(ifs, size);
        if (!ifs.good()) return;

        for (size_t i = 0; i < size; ++i) {
            int type = 0;
            read(ifs, type);                        // 1. Đọc mã loại đối tượng
            BasePtr obj = createObjectByType(type); // 2. Khởi tạo đúng đối tượng con (new ...)
            if (obj != nullptr) {
                obj->docTapTin(ifs);                // 3. Đọc dữ liệu vào đối tượng vừa tạo
                list.push_back(obj);
            }
        }
    }
}

#endif
