#include <iostream>
using namespace std;

class Quote{
private:
    string bookNo; //mã số sách
protected:
    double price;
public:
    Quote(const string& book, double salesPrice) 
        : bookNo(book), price(salesPrice){};

    string getBookNo(){
        return bookNo;
    }

    virtual double NetPrice(int n){
        return price * n;
    }
};

class BulkQuote : public Quote{
private:
    double discount;
    int minQty; //số lượng sách tối thiểu để nhận ưu đãi

public:
    BulkQuote(const string& book, double salesPrice, double disc, int cnt)
        : Quote(book, salesPrice), discount(disc), minQty(cnt){};
    
    double NetPrice(int n) override{
        if(n >= minQty){
            return n * price * (1 - discount);
        }
        return n * price;
    }
};

int main()
{
    Quote sachThuong("Book1", 100.0);

    BulkQuote sachGiamGia("Book2", 100.0, 0.2, 5);

    //mua 10 quyển sách thường
    cout << "Gia mua 10 quyen " << sachThuong.getBookNo() 
         << ": " << sachThuong.NetPrice(10) << '\n';

    //mua 10 quyển sách giảm giá
    cout << "Gia mua 10 quyen " << sachGiamGia.getBookNo()
         << ": " << sachGiamGia.NetPrice(10) << '\n';

    return 0;
}