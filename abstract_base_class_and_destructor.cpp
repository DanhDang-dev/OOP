#include <iostream>
#include <cmath>
using namespace std;

// Lớp cơ sở trừu tượng
class Shape{
protected:
    string name;

public:
    Shape(const string& n) : name(n){};

    //Hàm thuần ảo (=0): Bắt buộc lớp con phải định nghĩa lại
    virtual void Draw() = 0;

    //Destructor của lớp cha
    ~Shape(){};
};

class Square : public Shape{
private:
    int edgeLength;

public:
    int area(){
        return pow(edgeLength, 2);
    }

    Square(const string& n, int edge) : Shape(n), edgeLength(edge){};

    void Draw() override{
        cout << name << " voi canh bang " << edgeLength << " va dien tich bang " << area();
    };

    ~Square(){};
};


int main()
{
    Square sq("Hinh vuong", 5);

    sq.Draw();

    return 0;
}