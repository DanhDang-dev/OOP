#include <iostream>
#include <windows.h>
using namespace std;

class SanPham{
private:
    long long gia;
    string maSo;
    string tieuDe;

public:
    virtual ~SanPham() {};

    virtual void Nhap(){
        cout << "Giá sản phẩm: ";
        cin >> gia;

        cout << "Mã số sản phẩm: ";
        cin >> maSo;

        cin.ignore();

        cout << "Tiêu đề sản phẩm: ";
        getline(cin, tieuDe);
    }

    virtual void Xuat() const{
        cout << "Giá: " << gia << '\n';
        cout << "Mã số: " << maSo << '\n';
        cout << "Tiêu đề: " << tieuDe << '\n';
    }

    long long getGia() const{
        return gia;
    }
};

class Tranh : public SanPham{
private:
    int cao;
    int rong;
    string hoaSi;

public:
    void Nhap() override{
        SanPham::Nhap();

        cout << "Chiều cao: ";
        cin >> cao;

        cout << "Chiều rộng: ";
        cin >> rong;

        cin.ignore();

        cout << "Tên họa sĩ: ";
        getline(cin, hoaSi);
    }

    void Xuat() const override{
        SanPham::Xuat();

        cout << "Chiều cao: " << cao << '\n';
        cout << "Chiều rộng: " << rong << '\n';
        cout << "Tên họa sĩ: " << hoaSi << '\n';
    }
};

class CD : public SanPham{
private:
    string caSi;
    string donVi;

public:
    void Nhap() override{
        SanPham::Nhap();

        cout << "Tên ca sĩ: ";
        getline(cin, caSi);

        cout << "Tên đơn vị: ";
        cin >> donVi;
    }

    void Xuat() const override{
        SanPham::Xuat();

        cout << "Tên ca sĩ: " << caSi << '\n';
        cout << "Tên đơn vị: " << donVi << '\n';
    }
};

class Nguoi{
private:
    int maKhach;
    string ten;
    string SDT;

public:
    void Nhap(){
        cout << "Nhập mã khác hàng: ";
        cin >> maKhach;

        cin.ignore();

        cout << "Nhập tên khác hàng: ";
        getline(cin, ten);

        cout << "Nhập SDT: ";
        cin >> SDT;
    }

    void Xuat(){
        cout << "Mã khách hàng: " << maKhach << '\n';
        cout << "Tên khách hàng: " << ten << '\n';
        cout << "SDT: " << SDT << '\n';
    }

    int getMaKhach(){
        return maKhach;
    }
};

class Ngay{
private:
    int ngay;
    int thang;
    int nam;

public:
    void Nhap(){
        cout << "Ngày: ";
        cin >> ngay;

        cout << "Tháng: ";
        cin >> thang;

        cout << "Năm: ";
        cin >> nam;
    }

    void Xuat(){
        cout << ngay << "/" << thang << "/" << nam;
    }
};

class HoaDon{
private:
    string maDon;
    Nguoi Khach;
    Ngay NgayCap;
    int n;
    SanPham* hd[100];
    long long tongGia;

public:
    HoaDon(){
        n = 0;
        tongGia = 0;

        for(int i = 0; i < 100; i++){
            hd[i] = nullptr;
        }
    }

    ~HoaDon(){
        for(int i = 0; i < n; i++){
            delete hd[i];
        }
    }

    void Nhap(){
        cout << "Mã đơn: ";
        cin >> maDon;

        cout << "***Thông tin khách hàng***" << '\n';
        Khach.Nhap();
        cout << "***Thông tin ngày cấp***" << '\n';
        NgayCap.Nhap();
        
        cout << "Nhập số lượng sản phẩm: ";
        cin >> n;

        for(int i = 0; i < n; i++){
            int loai;

            cout << "***Chọn loại sản phẩm***" << '\n';
            cout << "1.Tranh" << '\n';
            cout << "2. CD" << '\n';
            cin >> loai;

            if(loai == 1){
                hd[i] = new Tranh();
            }
            else if(loai == 2){
                hd[i] = new CD();
            }
            else{
                cout << "Nhập không hợp lệ!" << '\n';
                i--;
                continue;
            }

            hd[i]->Nhap();

            tongGia = tongGia + hd[i]->getGia();
        }
    }

    void Xuat(){
        cout << "Mã đơn: " << maDon << '\n';

        cout << "***Thông tin khách hàng***" << '\n';
        Khach.Xuat();
        cout << "***Thông tin ngày cấp***" << '\n';
        NgayCap.Xuat();

        cout << "***Danh sách sản phẩm***" << '\n';
        for(int i = 0; i < n; i++){
            cout << "Danh sách thứ " << i + 1 << '\n';
            hd[i]->Xuat();
        }

        cout << "Tổng giá hóa đơn: " << tongGia << '\n';
    }

    long long getTongGia() const{
        return tongGia;
    }  

    Nguoi getKhach() const{
        return Khach;
    }
};

class DanhSach{
private:
    int size;
    HoaDon ds[100]; //HoaDon không có con trỏ vì class HoaDon chỉ có một loại còn class SanPham có nhiều loại sản phẩm

public:
    DanhSach(){
        size = 0;
    }

    void Nhap(){
        cout << "Nhập số lượng hóa đơn: ";
        cin >> size;

        for(int i = 0; i < size; i++){
            cout << "***Hóa đơn " << i + 1 << " " << "***" << '\n';
            ds[i].Nhap();
        }
    }

    void Xuat(){
        for(int i = 0; i < size; i++){
            cout << "***Hóa đơn " << i + 1 << " " << "***" << '\n';
            ds[i].Xuat();
        }
    }

    void TimKiemMax(){
        long long max = ds[0].getTongGia();

        for(int i = 0; i < size; i++){
            if(ds[i].getTongGia() > max){
                max = ds[i].getTongGia();
            }
        }

        cout << "***Khách hàng mua nhiều nhất***" << '\n';

        for(int i = 0; i < size; i++){
            if(ds[i].getTongGia() == max){
                Nguoi Khach = ds[i].getKhach();

                Khach.Xuat();

                cout << "Tổng tiền mua hàng: " << max << '\n';
            }
        }
    }

    void ThuNhap(){
        int thuNhap = 0;

        for(int i = 0; i < size; i++){
            thuNhap = thuNhap + ds[i].getTongGia();
        }

        cout << "Tổng thu nhập: " << thuNhap;
    }
};

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    DanhSach ds;

    ds.Nhap();

    ds.Xuat();

    ds.TimKiemMax();

    ds.ThuNhap();

    return 0;
}
