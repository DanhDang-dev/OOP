#include <iostream>
using namespace std;

class HocSinh{
private:
    int mssv;

public:
    HocSinh(){
        mssv = 0;
    }
};

class LopHoc{
private:
    HocSinh* arr;
    int size;

public:
    LopHoc(int size);
    ~LopHoc();
};

int main()
{
    LopHoc lop(70);

    return 0;
}

LopHoc::LopHoc(int size){
    this->size = size;

    arr = new HocSinh[size];
}

LopHoc::~LopHoc() {
    delete[] arr;
}