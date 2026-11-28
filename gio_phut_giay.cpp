#include <iostream>
using namespace std;

int main()
{
    int T;
    cin >> T;

    cout << T << " giay" << " = " 
         << (T/3600) % 3600 << " gio "
         << (T/60) % 60 << " phut "
         << T - ( ((T/3600) % 3600) * 3600 + ((T/60) % 60) * 60 ) << " giay";
         
    

    return 0;
}

