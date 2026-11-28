#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

class NguoiSoHuu {
private:
    string tenNguoi;
    int namSinh;
    string cmnd;
    string diaChi;
public:
    void Nhap() {
        cout << "Nhập họ tên: ";
        getline(cin, tenNguoi);

        cout << "Nhập năm sinh: ";
        cin >> namSinh;

        cout << "Nhập số cmnd: ";
        cin >> cmnd;
        cin.ignore(1000, '\n'); // Xóa phím Enter sau khi nhập cmnd để chuẩn bị cho getline địa chỉ

        cout << "Nhập địa chỉ: ";
        getline(cin, diaChi);
    }

    void Xuat() const {
        cout << "Họ tên: " << tenNguoi << '\n';
        cout << "Năm sinh: " << namSinh << '\n';
        cout << "CMND: " << cmnd << '\n';
        cout << "Địa chỉ: " << diaChi << '\n';
    }
};

class Ngay {
private:
    int ngay;
    int thang;
    int nam;

public:
    int getNam() const {
        return nam;
    }

    void Nhap() {
        cout << "Nhập ngày cấp: ";
        cin >> ngay;

        cout << "Nhập tháng cấp: ";
        cin >> thang;

        cout << "Nhập năm cấp: ";
        cin >> nam;
    }

    void Xuat() const {
        cout << ngay << "/" << thang << "/" << nam;
    }
};

class DatDai {
protected:
    string soGiay;
    int soThua;
    int dienTich;
    string diaChiDat;
    int soTo;
    int giaThue;

    NguoiSoHuu nguoi;
    Ngay ngayCap;

public:
    virtual ~DatDai() {};

    virtual void Nhap() {
        cout << "\n***Thông tin người sở hữu***\n";
        nguoi.Nhap();

        cout << "***Thông tin ngày cấp***\n";
        ngayCap.Nhap();

        cout << "Số giấy: ";
        cin >> soGiay;

        cout << "Số thửa: ";
        cin >> soThua;

        cout << "Diện tích: ";
        cin >> dienTich;
        cin.ignore(1000, '\n'); // Xóa phím Enter sau khi nhập diện tích

        cout << "Địa chỉ đất: ";
        getline(cin, diaChiDat);

        cout << "Số tờ: ";
        cin >> soTo;

        cout << "Giá thuê: ";
        cin >> giaThue;
    }

    virtual void Xuat() const {
        cout << "\n***Thông tin người sở hữu***\n";
        nguoi.Xuat();

        cout << "Ngày cấp: ";
        ngayCap.Xuat();
        cout << '\n';

        cout << "Số giấy: " << soGiay << '\n';
        cout << "Số thửa: " << soThua << '\n';
        cout << "Diện tích: " << dienTich << '\n';
        cout << "Địa chỉ đất: " << diaChiDat << '\n';
        cout << "Số tờ: " << soTo << '\n';
        cout << "Giá thuê: " << giaThue << '\n';
    }

    virtual bool KiemTraDatNongNghiep() const = 0;

    int TinhThue() const {
        return dienTich * giaThue;
    }
};

class DatNongNghiep : public DatDai {
private:
    int ThoiGian;

public:
    void Nhap() override {
        DatDai::Nhap();

        cout << "Thời gian sử dụng (số năm): ";
        cin >> ThoiGian;
        cin.ignore(1000, '\n');
    }

    void Xuat() const override {
        DatDai::Xuat();
        cout << "Thời gian sử dụng: " << ThoiGian << " năm\n";
    }

    bool KiemTraDatNongNghiep() const override {
        return true;
    }

    bool HetHan(int namHienTai) const {
        return ngayCap.getNam() + ThoiGian <= namHienTai;
    }
};

class DatO : public DatDai {
public:
    void Nhap() override {
        DatDai::Nhap();
    }

    void Xuat() const override {
        DatDai::Xuat();
    }

    bool KiemTraDatNongNghiep() const override {
        return false;
    }
};

class DanhSachDat {
private:
    DatDai* arr[50];
    int size;
public:
    DanhSachDat() {
        size = 0;
    }

    ~DanhSachDat() {
        for (int i = 0; i < size; i++) {
            delete arr[i];
        }
    }

    void Nhap() {
        cout << "Nhập số lượng giấy chứng nhận: ";
        cin >> size;

        for (int i = 0; i < size; i++) {
            int loai;

            cout << "\n-----------------------------------\n";
            cout << "CHỌN LOẠI ĐẤT CHO THỬA ĐẤT THỨ " << i + 1 << ":\n";
            cout << "1. Đất nông nghiệp\n";
            cout << "2. Đất ở\n";
            cout << "Lựa chọn: ";
            cin >> loai;
            cin.ignore(1000, '\n');

            if (loai == 1) {
                arr[i] = new DatNongNghiep();
            }
            else if (loai == 2) {
                arr[i] = new DatO();
            }
            else {
                cout << "Loại đất không hợp lệ, vui lòng nhập lại!\n";
                i--;
                continue;
            }

            arr[i]->Nhap();
        }
    }

    DatDai* TimThueNhieuNhat() const {
        if (size == 0) return nullptr;

        DatDai* max = arr[0];
        for (int i = 1; i < size; i++) {
            if (arr[i]->TinhThue() > max->TinhThue()) {
                max = arr[i];
            }
        }
        return max;
    }

    void XuatDatNongNghiepHetHan(int namHienTai) const {
        bool hasExpired = false;
        for (int i = 0; i < size; i++) {
            DatNongNghiep* p = dynamic_cast<DatNongNghiep*>(arr[i]);

            if (p != nullptr && p->HetHan(namHienTai)) {
                p->Xuat();
                cout << "-----------------------------------\n";
                hasExpired = true;
            }
        }
        if (!hasExpired) {
            cout << "Không có đất nông nghiệp nào hết hạn trong năm " << namHienTai << ".\n";
        }
    }
};

int main() {
    SetConsoleCP(CP_UTF8); // Thiết lập UTF-8 cho cả nhập lẫn xuất

    DanhSachDat ds;
    ds.Nhap();

    cout << "\n===================================\n";
    cout << "*** THỬA ĐẤT CÓ TIỀN THUẾ CAO NHẤT ***\n";
    DatDai* maxThue = ds.TimThueNhieuNhat();
    if (maxThue != nullptr) {
        maxThue->Xuat();
        cout << "=> Tổng tiền thuế: " << maxThue->TinhThue() << " VND\n";
    } else {
        cout << "Danh sách trống!\n";
    }

    cout << "\n===================================\n";
    cout << "*** DANH SÁCH ĐẤT NÔNG NGHIỆP HẾT HẠN ***\n";
    ds.XuatDatNongNghiepHetHan(2026);

    return 0;
}