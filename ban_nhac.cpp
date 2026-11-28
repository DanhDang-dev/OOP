#include <iostream>
using namespace std;

class KyHieu{
protected:
    double truongDo;

public:
    KyHieu(){   
        truongDo = 0;
    }
    virtual ~KyHieu(){};

    virtual void Nhap(){
        cout << " Chon hinh not/dau lang (1-Tron, 2-Trang, 3-Den, 4-Moc Don, 5-Moc Doi, 6-Moc Ba, 7-Moc Tu): ";
        int loai;
        cin >> loai;
        switch (loai){
            case 1:
                truongDo = 4.0;
                break;
            case 2:
                truongDo = 2.0;
                break;
            case 3:
                truongDo = 1.0;
                break;
            case 4:
                truongDo = 0.5;
                break;
            case 5:
                truongDo = 0.25;
                break;
            case 6:
                truongDo = 0.125;
                break;
            case 7:
                truongDo = 0.0625;
                break;
            default:
                truongDo = 1.0;
                break;
        }
    }

    double GetTruongDo() const{
        return truongDo;
    }

    virtual int LayCaoDo() const{
        return 0;
    }

    virtual bool LaDauLangDen() const{
        return false;
    }
};

class NotNhac : public KyHieu{
private:
    int caoDo;

public:
    void Nhap() override{
        cout << "[Nhap not nhac]" << '\n';
        cout << "  Chon cao do (1-Do, 2-Re, 3-Mi, 4-Fa, 5-Sol, 6-La, 7-Si): ";
        cin >> caoDo;
        KyHieu::Nhap();
    }

    int LayCaoDo() const override {
        return caoDo;
    }
};

class DauLang : public KyHieu{
public:
    void Nhap() override{
        cout << "[Nhap Dau Lang]" << '\n';
        KyHieu::Nhap();
    }

    bool LaDauLangDen() const override{
        return truongDo == 1.0;
    }
};

class BanNhac{
private:
    KyHieu* danhSach[1000];
    int n;

public:
    BanNhac(){
        n = 0;
    }

    ~BanNhac() {
        for(int i = 0; i < n; i++){
            delete danhSach[i];
        }
    }

    void SoanBanNhac(){
        cout << "Nhap so luong ky hieu am nhac trong ban nhac: ";
        cin >> n;

        for(int i = 0; i < n; i++){
            cout << "   Nhap ky hieu thu " << i + 1 << '\n';
            cout << "Chon loai ky hieu (1 - Not Nhac, 2 - Dau lang): ";
            
            int chon;
            cin >> chon;

            if(chon == 1){
                danhSach[i] = new NotNhac();
            }
            else if(chon == 2){
                danhSach[i] = new DauLang();
            }
            else{
                cout << "Nhập sai";
            }

            danhSach[i]->Nhap(); //gọi hàm Nhap() của NotNhac hoặc DauLang
        }
    }

    int DemDauLangDen() const{
        int count = 0;
        for(int i = 0; i < n; i++){
            if(danhSach[i]->LaDauLangDen()){
                count++;
            }
        }
        
        return count;
    }

    void InNotCaoNhat() const{
        int maxCaoDo = 0;
        for(int i = 0; i < n; i++){
            if(danhSach[i]->LayCaoDo() > maxCaoDo){
                maxCaoDo = danhSach[i]->LayCaoDo();
            }
        }

        if(maxCaoDo == 0){
            cout << "Ban nhac khong co not nhac nao!" << '\n';
            return;
        }

        string tenCaoDo[] = {"", "C", "D", "E", "F", "G", "A", "B"};
        cout << "Cao do cao nhat trong ban nhac la: " << tenCaoDo[maxCaoDo] << '\n';
    }
};

int main()
{
    BanNhac bn;

    bn.SoanBanNhac();

    cout << '\n';

    cout << "So luong dau lang den trong ban nhac: " << bn.DemDauLangDen() << '\n';

    bn.InNotCaoNhat();

    return 0;
}