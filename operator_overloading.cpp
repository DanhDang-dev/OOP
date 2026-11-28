#include <iostream>
using namespace std;

class PhanSo{
private:
    int tu;
    int mau;

public:
    PhanSo(int a = 0, int b = 1){
        tu = a;
        mau = b;
    }

    PhanSo operator+(const PhanSo& ps){
        PhanSo kq;

        kq.tu = tu * ps.mau + ps.tu * mau;
        kq.mau = mau * ps.mau;

        return kq;
    }

    void Xuat(){
        cout << tu << "/" << mau;
    }
};

int main()
{
    PhanSo a(1, 4);
    PhanSo b(2, 3);

    PhanSo c = a + b;

    c.Xuat();

    return 0;
}

