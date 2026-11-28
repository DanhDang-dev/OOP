#include <iostream>
#include <windows.h>
#include <limits>
using namespace std;

class NhomMau{
protected:
    bool Rh;

public:
    virtual ~NhomMau() {};

    void Nhap(){
        cin >> Rh;
    }

    bool getRh() const{
        return Rh;
    }

    virtual string getTenNhomMau() const = 0;

    virtual bool CoTheNhan(string TenNhomMau) const = 0;

    bool CoTheChoMau(NhomMau* nguoiNhan) const{
        bool abo = nguoiNhan->CoTheNhan(getTenNhomMau());

        bool rh = (!Rh || nguoiNhan->getRh());

        return abo && rh;
    }
};

class A : public NhomMau{
public:
    string getTenNhomMau() const override{
        return "A";
    }

    bool CoTheNhan(string TenNhomMau) const override{
        if(TenNhomMau == "A" || TenNhomMau == "O"){
            return true;
        }
        else{
            return false;
        }
    }
};

class B : public NhomMau{
public: 
    string getTenNhomMau() const override{
        return "B";
    }

    bool CoTheNhan(string TenNhomMau) const override{
        if(TenNhomMau == "B" || TenNhomMau == "O"){
            return true;
        }
        else{
            return false;
        }
    }
};

class AB : public NhomMau{
public:
    string getTenNhomMau() const override{
        return "AB";
    }

    bool CoTheNhan(string TenNhomMau) const override{
        if(TenNhomMau == "AB" || TenNhomMau == "A" || TenNhomMau == "B" || TenNhomMau == "O"){
            return true;
        }
        else{
            return false;
        }
    }
};

class O : public NhomMau{
public:
    string getTenNhomMau() const override{
        return "O";
    }

    bool CoTheNhan(string TenNhomMau) const override{
        if(TenNhomMau == "O"){
            return true;
        }
        else{
            return false;
        }
    }
};

class DanhSach{
private:   
    int n;
    NhomMau* ds[100];
    int x;

public:
    DanhSach(){
        n = 0;
    }

    ~DanhSach(){
        for(int i = 0; i < n; i++){
            delete ds[i];
        }
    }

    void NhapDanhSach(){
        cout << "Nhập số lượng người: ";
        cin >> n;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for(int i = 0; i < n; i++){
            string ten;
            cin >> ten;

            ds[i] = NULL;

            if(ten == "A"){
                ds[i] = new A;
            }
            else if(ten == "B"){
                ds[i] = new B;
            }
            else if(ten == "O"){
                ds[i] = new O;
            }
            else if(ten == "AB"){
                ds[i] = new AB;
            }

            if (ds[i] != NULL){
                ds[i]->Nhap();
            }
        }
    }

    int ChonNguoi(){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Chọn người thứ: ";
        cin >> x;

        return x;
    }

    void LietKeNguoiChoMau(NhomMau* nguoiNhan){
        for(int i = 0; i < n; i++){
            if(ds[i] == nguoiNhan){
                continue;
            }

            if(ds[i]->CoTheChoMau(nguoiNhan)){
                cout << "Người thứ " << i + 1 << " có thể hiến máu" << '\n';
            }
        }
    }

    NhomMau* LayNguoi(int x){
        return ds[x - 1];
    }

    bool KiemTraABO(NhomMau* cha, NhomMau* me, NhomMau* con){
        string a = cha->getTenNhomMau();
        string b = me->getTenNhomMau();
        string c = con->getTenNhomMau(); 

        if(c == "A"){
            if((a == "A" || a == "AB") &&
            (b == "A" || b == "AB" || b == "O")){
                return true;
              }   
            
            if((b == "A" || b == "AB") &&
            (a == "A" || a == "AB" || a == "O")){
                return true;
              }

            if(a == "A" && b == "B"){
                return true;
            }

            if(a == "B" && b == "A"){
                return true;
            }

            return false;
        }

        if(c == "B"){
            if((a == "B" || a == "AB") &&
            (b == "B" || b == "AB" || b == "O")){
                return true;
              }  

            if((b == "B" || b == "AB") &&
            (a == "B" || a == "AB" || a == "O")){
                return true;
              }

            if(a == "A" && b == "B"){
                return true;
            }

            if(a == "B" && b == "A"){
                return true;
            }

            return false;
        }

        if(c == "AB"){
            if((a == "B" || a == "AB") &&
            (b == "A" || b == "AB")){
                return true;
            }
            if((b == "B" || b == "AB") &&
            (a == "A" || a == "AB")){
                return true;
            }

            return false;
        }

        if(c == "O"){
            if(a != "AB" && b != "AB"){
                return true;
            }  
            
            return false;
        }
    }

    bool KiemTraRh(NhomMau* cha, NhomMau* me, NhomMau* con){
        bool a = cha->getRh();
        bool b = me->getRh();
        bool c = con->getRh(); 

        if(c == true){
            return (a || b);
        }

        if(c == false){
            return true;
        }

            return false;   
        }

    bool KiemTraDiTruyen(NhomMau* cha, NhomMau* me, NhomMau* con){
        if(KiemTraRh(cha, me, con) == true && KiemTraABO(cha, me, con) == true){
            return true;
        }
        else{
            return false;
        }
    }

};

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    DanhSach ds;

    ds.NhapDanhSach();

    int x = ds.ChonNguoi();

    ds.LietKeNguoiChoMau(ds.LayNguoi(x)); //LayNguoi(x) lúc này trở thành nguoiNhan

    return 0;
}