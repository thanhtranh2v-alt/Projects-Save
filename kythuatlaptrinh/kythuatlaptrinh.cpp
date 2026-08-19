#include <iostream>
#include <limits>
#include <string>
#include <iomanip>
using namespace std; 

void clearInputBuffer() {
	cin.clear();
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

class Person {
protected:
	int id;
	string name;
	int age;
public: 
	Person(int id = 0, string name = "", int age = 0)
		: id(id), name(name), age(age) { }
	int getId() const {
		return id;
	}
	string getName() const {
		return name;
	}
	int getAge() const {
		return age; 
	}
	virtual void displayInfo() const {
		cout << "\n";
		cout << "\t+ ID: " << id << endl;
		cout << "\t+ Name: " << name << endl;
		cout << "\t+ Age: " << age << endl;
	}
	virtual ~Person() {}
};

class Student : public Person {
private: 
	double gpa;
public: 
	Student(int id = 0, string name = "", int age = 0, double gpa = 0.0)
		: Person(id, name, age), gpa(gpa) { }
	double getGpa() const {
		return gpa; 
	}
	void displayInfo() const override {
		Person::displayInfo();
		cout << "\t+ Gpa: " << fixed << setprecision(2) << gpa << "\n";
	}
};

class studentManager {
private: 
	Student list[100];
	int count;
	bool isSortedById, isSortedByAge;
public:
	studentManager() : count(0), isSortedById(false), isSortedByAge(false) {}
	//1.
	void displayAll() const {
		if (count == 0) {
			cout << "Danh sach hoc sinh dang trong\n";
			return;
		}
		cout << "============= Danh Sach Sinh Vien ==============\n";
		for (int i = 0; i < count; i++) {
			list[i].displayInfo();
		}
		cout << "================================================\n";
	}
	//2.
	void addStudent(int id, string name, int age, double gpa) {
		if (count >= 100) {
			cout << "Danh sach da day, khong the them\n"; 
			return; 
		}
		list[count++] = Student(id, name, age, gpa);
		isSortedById = false;
		cout << "Them hoc sinh thanh cong\n";
	}
	//3.
	void LinearByNameSearch(const string &keyName) {
		bool found = false; 
		for (int i = 0; i < count; i++) {
			if (list[i].getName().find(keyName)!= string::npos) {
				cout << "============ Da Tim Thay Sinh Vien ==========" << endl;
				list[i].displayInfo();
				found = true;
			}
		}
		if (!found)
			cout << "Khong tim thay sinh vien nao co ten chua " << keyName << endl;
	}
	//4.
	void binaryByIdSearch(int targetId) {
		if (!isSortedById) {
			cout << "Danh Sach Chua Sap Xep, Tien Hanh Sap Xep Lai" << endl;
			insertionByIdSort();
		}
		int left = 0, right = count - 1; 
		int foundIndex = -1; 
		while (left <= right) {
			int mid = left + (right - left) / 2; 
			if (list[mid].getId() == targetId) {
				foundIndex = mid;
				break;
			}
			if (list[mid].getId() < targetId)
				left = mid + 1; 
			else
				right = mid - 1;
		}
		if (foundIndex != -1) {
			cout << "============ Da Tim Thay Sinh Vien ==========" << endl;
			list[foundIndex].displayInfo();
		}
		else
			cout << "Khong Tim Thay Sinh Vien Co So Id: " << targetId << endl;
	}
	//.5
	void binaryByAgeSearch(int targetAge) {
		if (!isSortedByAge) {
			cout << "Danh Sach Chua Sap Xep, Tien Hanh Sap Xep Lai\n" << endl;
			insertionByAgeSort();
		}
		int left = 0, right = count - 1;
		int foundIndex = -1;
		while (left <= right) {
			int mid = left + (right - left) / 2;
			if (list[mid].getAge() == targetAge) {
				foundIndex = mid;
				break;
			}
			if (list[mid].getAge() < targetAge)
				left = mid + 1;
			else
				right = mid - 1;
		}
		if (foundIndex != -1) {
			cout << "============ Da Tim Thay Sinh Vien ==========" << endl;
			list[foundIndex].displayInfo();
		}
		else
			cout << "Khong Tim Thay Sinh Vien O Tuoi: " << targetAge << endl;
	}
	//6.
	void insertionByIdSort() {
		for (int i = 1; i < count; i++) {
			Student key = list[i];
			int j = i - 1;
			for (; j >= 0 && list[j].getId() > key.getId(); j--)
				list[j + 1] = list[j]; 
			if (j + 1 != i)
				list[j+1] = key; 
		}
		for (int i = 0; i < count; i++) {
			list[i].displayInfo(); 
		}
		isSortedById = true;
		isSortedByAge = false;
	}
	//7.
	void insertionByAgeSort() {
		for (int i = 1; i < count; i++) {
			Student key = list[i];
			int j = i - 1;
			for (; j >= 0 && list[j].getAge() > key.getAge(); j--)
				list[j + 1] = list[j];
			if (j + 1 != i)
				list[j + 1] = key;
		}
		for (int i = 0; i < count; i++) {
			list[i].displayInfo();
		}
		isSortedById = false;
		isSortedByAge = true;
	}
	//8.
	void insertionByGpaSort() {
		for (int i = 1; i < count; i++) {
			Student key = list[i];
			int j = i - 1;
			for (; j >= 0 && list[j].getGpa() < key.getGpa(); j--)
				list[j + 1] = list[j]; 
			if (j + 1 != i)
				list[j + 1] = key;
		}
		for (int i = 0; i < count; i++) {
			list[i].displayInfo();
		}
		isSortedById = false;
	}
	//9.
	double calTotalGpaRecursion(int totalStudent) const {
		if (totalStudent == 0) return 0.0;
		return list[totalStudent - 1].getGpa() + calTotalGpaRecursion(totalStudent - 1);
	}

	int getCount() const {
		return count;
	}
};

void studentManagerMenu(studentManager &manager) {
	int choice;
	do {
		cout << "============ He Thong Quan Ly Sinh Vien ===========\n";
		cout << "1. Hien Thi Danh Sach Sinh Vien\n";
		cout << "2. Them Sinh Vien\n";
		cout << "3. Tim Kiem Sinh Vien Theo Ten\n";
		cout << "4. Tim Kiem Sinh Vien Theo Id\n";
		cout << "5. Tim Kiem Sinh Vien Theo Tuoi\n"; 
		cout << "6. Sap Xep Danh Sach Theo Id\n";
		cout << "7. Sap Xep Danh Sach Theo Tuoi\n";
		cout << "8. Sap Xep Bang Xep Hang GPA Giam Dan\n";
		cout << "9. Tinh Diem GPA Trung Binh Toan Truong\n";
		cout << "0. Thoat Chuong Trinh\n"; 
		cout << "===================================================\n";
		cout << "-> Nhap Lua Chon Cua Ban: "; 

		if (!(cin >> choice)) {
			cout << "Lua Chon Chua Chinh Xac\n";
			clearInputBuffer();
			continue; 
		}
		switch (choice) {
			case 1: {
				manager.displayAll();
				break;
			}
			case 2: {
				int id, age;
				string name;
				double gpa;
				cout << "Nhap Id Sinh Vien: ";
				cin >> id;
				clearInputBuffer();
				cout << "Nhap Ten Sinh Vien: ";
				getline(cin, name);
				cout << "Nhap Tuoi Sinh Vien: ";
				cin >> age;
				cout << "Nhap GPA Sinh Vien: ";
				cin >> gpa;
				clearInputBuffer();
				manager.addStudent(id, name, age, gpa);
				break;
			}
			case 3: {
				string keyName;
				clearInputBuffer();
				cout << "Nhap Ten Sinh Vien Can Tim: ";
				getline(cin, keyName);
				manager.LinearByNameSearch(keyName);
				break;
			}
			case 4: {
				int targetId;
				cout << "Nhap Vao Id Sinh Vien Muon Tim: ";
				cin >> targetId;
				clearInputBuffer();
				manager.binaryByIdSearch(targetId);
				break;
			}
			case 5: {
				int targetAge;
				cout << "Nhap Vao Tuoi Sinh Vien Muon Tim: ";
				cin >> targetAge;
				clearInputBuffer();
				manager.binaryByAgeSearch(targetAge);
				break;
			}
			case 6: {
				manager.insertionByIdSort();
				break;
			}
			case 7: {
				manager.insertionByAgeSort();
				break;
			}
			case 8: {
				manager.insertionByGpaSort();
				break;
			}
			case 9: {
				int totalStudent = manager.getCount();
				if (totalStudent == 0)
					cout << "Danh Sach Trong, Khong The Tinh Gpa\n";
				else {
					double totalGpa = manager.calTotalGpaRecursion(totalStudent);
					cout << "Diem Trung Binh Gpa Cua Truong Hoc: " << totalGpa / totalStudent << "\n";
				}
				break;
			}
			case 0: {
				cout << "Cam On Ban Da Su Dung Chuong Trinh, Tam Biet.\n";
				break;
			}
			default:
				cout << "Lua Chon Chua Chinh Xac, Vui Long Chon Lai. \n";
				break;
		}
	} while (choice != 0); 
}

int main() {
	studentManager manager;
	manager.addStudent(105, "Tran Van A", 19, 3.0);
	manager.addStudent(110, "Tran Thi B", 21, 3.45);
	manager.addStudent(107, "Vo Van Y", 20, 3.89);
	manager.addStudent(104, "Nguyen Van C", 23, 3.63);
	studentManagerMenu(manager);

}