#include <iostream>
#include <limits>
#include <iomanip>
using namespace std;

// ========================= chữ ký hàm =========================
void clearInputBuffer();
bool addFirst(int arr[], int& n, int val, int capacity);
bool addTail(int arr[], int& n, int val, int capacity);
bool addMid(int arr[], int& n, int pos, int val, int capacity);

bool deleteFirst(int arr[], int& n);
bool deleteTail(int arr[], int& n);
bool deleteMid(int arr[], int& n, int pos);

bool updateFirst(int arr[], int n, int newVal);
bool updateTail(int arr[], int n, int newVal);
bool updateMid(int arr[], int n, int pos, int newVal);

void printArray(const int arr[], int n);
bool readInt(const char* prompt, int& outVal);
// ====================== code thực thi ======================= 

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool addFirst(int arr[], int& n, int val, const int capacity) {
    if (n < 0 || n >= capacity) {
        cout << "Mang rong hoac vuot qua suc chua, khong the them";
        cout << endl;
        return false;
    }
    for (int i = n; i > 0; i--) {
        arr[i] = arr[i - 1];
    }
    arr[0] = val;
    n++;
    return true;
}

bool addTail(int arr[], int& n, int val, const int capacity) {
    if (n < 0 || n >= capacity) {
        cout << "Mang rong hoac vuot qua suc chua, khong the them";
        cout << endl;
        return false;
    }
    arr[n] = val;
    n++;
    return true;
}

bool addMid(int arr[], int& n, int pos, int val, const int capacity) {
    if (n < 0 || n >= capacity) {
        cout << "Mang rong hoac vuot qua suc chua, khong the them";
        cout << endl;
        return false;
    }
    if (pos <= 0 || pos > n + 1) {
        cout << "Vi tri khong hop le, khong the them";
        cout << endl;
        return false;
    }
    for (int i = n; i >= pos; i--) {
        arr[i] = arr[i - 1];
    }
    arr[pos - 1] = val;
    n++;
    return true;
}

bool deleteFirst(int arr[], int& n) {
    if (n <= 0) {
        cout << "Mang rong, khong the xoa";
        cout << endl;
        return false;
    }
    for (int i = 0; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    n--;
    return true;
}

bool deleteTail(int arr[], int& n) {
    if (n <= 0) {
        cout << "Mang rong, khong the xoa";
        cout << endl;
        return false;
    }
    n--;
    return true;
}

bool deleteMid(int arr[], int& n, int pos) {
    if (n <= 0) {
        cout << "Mang rong, khong the xoa";
        cout << endl;
        return false;
    }
    if (pos <= 0 || pos > n) {
        cout << "Vi tri khong hop le, khong the xoa";
        cout << endl;
        return false;
    }
    for (int i = pos - 1; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    } 
    n--;
    return true;
}

bool updateFirst(int arr[], int n, int newVal) {
    if (n <= 0) {
        cout << "Mang rong, khong the cap nhat";
        cout << endl;
        return false;
    }
    arr[0] = newVal;
    return true;
}

bool updateTail(int arr[], int n, int newVal) {
    if (n <= 0) {
        cout << "Mang rong, khong the cap nhat";
        cout << endl;
        return false;
    }
    arr[n - 1] = newVal;
    return true;
}

bool updateMid(int arr[], int n, int pos, int newVal) {
    if (n <= 0) {
        cout << "Mang rong, khong the cap nhat";
        cout << endl;
        return false;
    }
    if (pos <= 0 || pos > n) {
        cout << "Vi tri khong hop le, khong the cap nhat\n";
        cout << endl;
        return false;
    }
    arr[pos - 1] = newVal;
    return true;
}

void printArray(const int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
}

bool readInt(const char* prompt, int& outVal) {
    cout << prompt;
    if (!(cin >> outVal)) {
        cout << "Nhap ky tu khong xac dinh!\n";
        clearInputBuffer();
        return false;
    }
    return true;
}

void menu() {
    int choice;
    const int CAPACITY = 1000;
    int arr[CAPACITY] = {1,2,3};
    int n = 3;
    do {
        system("cls");
        cout << "1. addFirst\n";
        cout << "2. addTail\n";
        cout << "3. addMid\n";
        cout << endl;
        cout << "4. deleteFirst\n";
        cout << "5. deleteTail\n";
        cout << "6. deleteMid\n";
        cout << endl;
        cout << "7. updateFirst\n";
        cout << "8. updateTail\n";
        cout << "9. updateMid\n";
        cout << "0. Exit\n";

        if (!(cin >> choice)) {
            cout << "Nhap ky tu khong xac dinh!";
            clearInputBuffer();
            continue;
        }
        switch (choice) {
        case 1: {
            int val;
            if (!readInt("Nhap vao gia tri dau danh sach: ", val)) break;
            if (addFirst(arr, n, val, CAPACITY)) {
                cout << "\nThem thanh cong!\n";
                cout << "Danh sach hien tai: ";
                printArray(arr, n); 
            }
            else {
                cout << "Them khong thanh cong!";
                break;
            }
            break;
        }
        case 2: {
            int val;
            if(!readInt("Nhap vao gia tri cuoi danh sach: ", val)) break;
            if (addTail(arr, n, val, CAPACITY)) {
                cout << "\nThem thanh cong!\n";
                cout << "Danh sach hien tai: ";
                printArray(arr, n);
            }
            else {
                cout << "Them khong thanh cong!";
                break;
            }
            break;
        }
        case 3: {
            int pos, val;
            if (!readInt("Nhap vao vi tri bat ky can them: ", pos)) break;
            if (!readInt("\nNhap vao gia tri can them: ", val)) break;
            if (addMid(arr, n, pos, val, CAPACITY)) {
                cout << "\nThem thanh cong gia tri tai vi tri: " << pos << "\n";
                cout << "Danh sach hien tai: ";
                printArray(arr, n);
            }
            else {
                cout << "Them khong thanh cong!";
                break;
            }
            break;
        }
        case 4: {
            if (deleteFirst(arr, n)) {
                cout << "Xoa thanh cong!\n";
                cout << "Danh sach hien tai: ";
                printArray(arr, n);
            }
            else {
                cout << "Xoa khong thanh cong!";
                break;
            }
            break;
        }
        case 5: {
            if (deleteTail(arr, n)) {
                cout << "Xoa thanh cong!\n";
                cout << "Danh sach hien tai: ";
                printArray(arr, n);
            }
            else {
                cout << "Xoa khong thanh cong!";
                break;
            }
            break;
        }
        case 6: {
            // bool deleteMid(int arr[], int &n, int pos);
            int pos;
            if (!readInt("Nhap vao vi tri bat ky can xoa: ", pos)) break;
            if (deleteMid(arr, n, pos)) {
                cout << "\nXoa thanh cong gia tri tai vi tri: " << pos << "\n";
                cout << "Danh sach hien tai: ";
                printArray(arr, n);
            }
            else {
                cout << "Xoa khong thanh cong!";
                break;
            }
            break;
        }
        case 7: {
            // bool updateFirst(int arr[], int n, int newVal);
            int newVal;
            if (!readInt("Nhap vao gia tri dau danh sach can cap nhat: ", newVal)) break;
            if (updateFirst(arr, n, newVal)) {
                cout << "\nCap nhat thanh cong so dau danh sach!\n";
                cout << "Danh sach hien tai: ";
                printArray(arr, n);
            }
            else {
                cout << "Cap nhat khong thanh cong!";
                break;
            }
            break;
        }
        case 8: {
            // bool updateTail(int arr[], int n, int newVal);
            int newVal;
            if (!readInt("Nhap vao gia tri cuoi danh sach can cap nhat: ", newVal)) break;
            if (updateTail(arr, n, newVal)) {
                cout << "\nCap nhat thanh cong gia tri cuoi danh sach!\n";
                cout << "Danh sach hien tai: ";
                printArray(arr, n);
            }
            else {
                cout << "Cap nhat khong thanh cong!";
                break;
            }
            break;
        }
        case 9: {
            // bool updateMid(int arr[], int n, int pos, int newVal);
            int pos, newVal;
            if (!readInt("Nhap vao vi tri bat ky can cap nhat trong danh sach: ", pos)) break;
            if(!readInt("\nNhap vao gia tri can cap nhat: ", newVal)) break;
            if (updateMid(arr, n, pos, newVal)) {
                cout << "\nCap nhat thanh cong gia tri tai vi tri: " << pos << "!\n";
                cout << "Danh sach hien tai: ";
                printArray(arr, n);
            }
            else {
                cout << "Cap nhat khong thanh cong!";
                break;
            }
            break;
        }
        case 0: {
            cout << "goodbye!";
            break;
        }
        default: {
            cout << "Lua chon chua chinh xac!";
            break;
        }
        }
        system("pause");
    } while (choice != 0);
}

int main()
{
    menu();
    return 0;
}


