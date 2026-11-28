#include <iostream>
using namespace std;

class HocSinh{
private:
    int mssv;
    string hoTen;

    static int demHS;

public:
    HocSinh(){
        demHS++;
    };

    static int getDemHS(){
        return demHS;
    }
};

int main()
{
    HocSinh hs1;
    HocSinh hs2;
    HocSinh hs3;

    cout << HocSinh::getDemHS();

    return 0;
}

int HocSinh::demHS = 0;