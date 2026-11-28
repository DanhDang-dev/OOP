#include <iostream>
#include <windows.h>
using namespace std;

class HocSinh {
private:
    int mssv;
    string hoTen;
    double diemToan;
    double diemVan;
    double diemTB;

    void Xuly();

public:
    void Nhap();
    void Xuat();
    void setDiemToan(double DiemToan);    
    double getDiemToan();
};

//object trong private có thể được gọi và dùng trong public nhưng trong main() thì chỉ public được sử dụng

int main()
{
    SetConsoleOutputCP(CP_UTF8); 

    HocSinh hs1;
    hs1.Nhap();
    hs1.setDiemToan(hs1.getDiemToan());
    hs1.Xuat();

    return 0;
}

void HocSinh::Xuly(){
    diemTB = (diemToan + diemVan) / 2;
}

void HocSinh::Nhap(){
    cout << "Nhap MSSV: ";
    cin >> this->mssv;

    cout << "Nhap diem toan: ";
    cin >> this->diemToan;

    cout << "Nhap diem van: ";
    cin >> this->diemVan;

    this->Xuly();
}

double HocSinh::getDiemToan(){
    return diemToan; //hàm này dũng để lấy điểm toán ra khỏi private
}

void HocSinh::Xuat(){
    cout << "Diem trung binh: " << this->diemTB;
}

void HocSinh::setDiemToan(double diemToan){
    if(diemToan > 10 || diemToan < 0){
        cout << "Nhap sai" << '\n';
        return;
    }
    
    this->Xuly();
}

