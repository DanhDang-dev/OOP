#include <iostream>
#include <windows.h>
using namespace std;

class Ngay{
private:
    int ngay;
    int Thang;
    int nam;

public:
    friend istream& operator>>(istream& is, Ngay& a){
        cout << '\n';

        cout << "Nhập ngày: ";
        is >> a.ngay;

        cout << "Nhập tháng: ";
        is >> a.Thang;

        cout << "Nhập năm: ";
        is >> a.nam;

        return is;
    };

    int operator-(Ngay a){
        int tong1 = 0;
        int tong2 = 0;

        int thang[] = {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31
        };

        tong1 = (nam - 1) * 365;

        for(int i = 0;  i < Thang - 1; i++){
            tong1 += thang[i];
        }

        tong1 += ngay;

        tong2 = (a.nam - 1) * 365;

        for(int i = 0; i < a.Thang - 1; i++){
            tong2 += thang[i];
        }

        tong2 += a.ngay;

        return tong1 - tong2;
    }
};

class HopDong{
protected:
    string TenDoiTac;
    string TenPhanMem;
    Ngay NgayHoanThanhDuKien;
    string LinhVuc;
    string NenTangKyThuat;
    float ChiPhiChung;
    float ChiPhiBanDau;
    int ThoiGianGiaCong;
    float LuongNhanSu;

public:
    
    enum LOAI{
        CHUNG,
        TRONGOI,
        PHATTRIEN,
        TAICHO,
    };
    
    LOAI LoaiHopDong;

    HopDong(){
        LoaiHopDong = CHUNG;
    }

    virtual void Nhap(){
        cout << "Nhập tên đối tác: ";
        getline(cin, TenDoiTac);

        cout << "Nhập tên phần mềm: ";
        getline(cin, TenPhanMem);

        cout << "***Thời gian hoàn thành dự kiến***";
        cin >> NgayHoanThanhDuKien;

        cin.ignore();
        
        cout << "Nhập tên lĩnh vực: ";
        getline(cin, LinhVuc);

        cout << "Chi phí chung: ";
        cin >> ChiPhiChung;

        cout << "Chi phí ban đầu: ";
        cin >> ChiPhiBanDau;

        cout << "Thời gian gia công: ";
        cin >> ThoiGianGiaCong;

        cout << "Lương nhân sự: ";
        cin >> LuongNhanSu;
    }

    virtual float LoiNhuan() = 0;

    virtual ~HopDong(){};
};

class HopDongTronGoi : public HopDong{
protected:
    float GiaTri;
    float TienPhat;
    Ngay NgayHoanThanh;

public: 
    HopDongTronGoi(){
        LoaiHopDong = TRONGOI;
    }

    void Nhap() override{
        HopDong::Nhap();
        
        cout << "Giá trị hợp đồng: ";
        cin >> GiaTri;

        cout << "***Thời gian hoàn thành***";
        cin >> NgayHoanThanh;
    }

    float tienphat(){
        int soNgayTre = NgayHoanThanh - NgayHoanThanhDuKien;

        if(soNgayTre >= 15 && soNgayTre <= 90){
             return GiaTri -= (GiaTri * 0.1);
        }
        else if(soNgayTre >= 90){
            return GiaTri -= (GiaTri * 0.3);
        }

        return 0;
    }

    float LoiNhuan() override{
        float LoiNhuan = GiaTri - ((LuongNhanSu + ChiPhiChung) * ThoiGianGiaCong) - ChiPhiBanDau;

        return LoiNhuan;
    }
};

class HopDongTaiCho : public HopDongTronGoi{
private:
    float PhiSinhHoat;

public:
    HopDongTaiCho(){
        LoaiHopDong = TAICHO;
    }

    void Nhap() override{
        HopDongTronGoi::Nhap();

        cout << "Phí sinh hoạt: ";
        cin >> PhiSinhHoat;
    }

    float LoiNhuan() override{
        float LoiNhuan = (HopDongTronGoi::LoiNhuan()) - (PhiSinhHoat * ThoiGianGiaCong);
        
        return LoiNhuan;
    }
};

class HopDongNghienCuu : public HopDong{
private:
    float ChiPhiNhanSu;

public:
    HopDongNghienCuu(){
        LoaiHopDong = PHATTRIEN;
    }

    void Nhap() override{
        HopDong::Nhap();

        cout << "Chi phí nhân sự: ";
        cin >> ChiPhiNhanSu;    
    }

    float LoiNhuan() override{
        float LoiNhuan = ((ChiPhiNhanSu - LuongNhanSu - ChiPhiChung) * ThoiGianGiaCong) - ChiPhiBanDau;

        return LoiNhuan;
    }
};

class DSHopDong{
private:
    HopDong* ds[1000];
    int size;

public:
    DSHopDong(){
        size = 0;
    }

    ~DSHopDong(){
        for(int i = 0; i < size; i++){
            delete ds[i];
        }
    }

    void Nhap(){
        cout << "Nhập số lượng hợp đồng: ";
        cin >> size;

        for(int i = 0; i < size; i++){
            int loai;

            cout << "***Chọn loại hợp đồng***" << '\n';
            cout << "1. Trọn gói" << '\n';
            cout << "2. Phát triển" << '\n';
            cout << "3. Tại chỗ" << '\n';
            cin >> loai;

            if(loai == 1){
                ds[i] = new HopDongTronGoi;
            }
            else if(loai == 2){
                ds[i] = new HopDongNghienCuu;
            }
            else if(loai == 3){
                ds[i] = new HopDongTaiCho;
            }

            cin.ignore();

            ds[i]->Nhap();  
        }
    }

    float TongLoiNhuan(){
        float tong = 0;

        for(int i = 0; i < size; i++){
            tong += ds[i]->LoiNhuan();
        }

        cout << "TỔNG LỢI NHUẬN: " << tong << '\n';

        return tong;
    }

    void LoiNhuanCaoNhat(){
        float max = ds[0]->LoiNhuan();

        for(int i = 0; i < size; i++){
            if(ds[i]->LoiNhuan() > max ){
                max = ds[i]->LoiNhuan();
            }
        }

        cout << "***Thông tin hợp đồng có lợi nhuận cao nhất***" << '\n';

        for(int i = 0; i < size; i++){
            int a;

            if(max == ds[i]->LoiNhuan()){
                int a = ds[i]->LoaiHopDong;

                if(a == 1){
                    cout << "Hợp đồng trọn gói" << '\n';
                }
                else if(a == 2){
                    cout << "Hợp đồng nghiên cứu" << '\n';
                }
                else if(a == 3){
                    cout << "Hợp đồng tại chỗ" << '\n';
                }
            }
        }
    }
};

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    DSHopDong hopdong;

    hopdong.Nhap();

    hopdong.TongLoiNhuan();

    hopdong.LoiNhuanCaoNhat();

    return 0;
}