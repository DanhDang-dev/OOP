#include <iostream>
using namespace std;

class HocSinh{
private:
    double diemToan;

public:
    HocSinh(){
        diemToan = 9;
    }

    //Hàm bạn vẫn là một hàm bình thường, chỉ được cấp thêm quyền truy cập
    friend void Xuat(HocSinh hs); 
    
    friend class GiaoVien;
};

class GiaoVien{
public:
    void XemDiem(HocSinh hs);
};

int main()
{
    HocSinh hs;
    Xuat(hs);

    cout << '\n';

    GiaoVien gv;
    gv.XemDiem(hs);

    return 0;
}

void Xuat(HocSinh hs){
    cout << hs.diemToan;
}

void GiaoVien::XemDiem(HocSinh hs){
    cout << hs.diemToan;
}