#include <iostream>
using namespace std;

class HocSinh{
private:
    int mssv;
    string hoTen;
    double diemToan;
    double diemVan;
    double diemTB;

    void XuLy();

public:
    HocSinh(int id, string name, double toan, double van);
//    void Nhap();
    void Xuat();
};

int main()
{
    HocSinh hs(99, "Danh", 8, 7);
    hs.Xuat();

    return 0;
}
/*
void HocSinh::Nhap(){
    cout << "mssv: ";
    cin >> this->mssv;
    cout << "hoTen: ";
    cin.ignore();
    getline(cin, hoTen);
    cout << "Nhap diem Toan: ";
    cin >> diemToan;
    cout << "Nhap diem Van: ";
    cin>> diemVan;
}
*/

HocSinh::HocSinh(int id, string name, double toan, double van){
    mssv = id;
    hoTen = name;
    diemToan = toan;
    diemVan = van;
    XuLy();
}

void HocSinh::XuLy(){
    diemTB = (diemToan + diemVan) / 2;
}

void HocSinh::Xuat(){
    cout << this->mssv << '\n';
    cout << this->hoTen << '\n';
    cout << this->diemToan << '\n';
    cout << this->diemVan << '\n';
    cout << this->diemTB << '\n';
}

