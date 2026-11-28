
#include <iostream>
#include <iomanip>

int main()
{
    int R, G, B;
    std::cin >> R >> G >> B;

    double Y = 0.299* static_cast<double>(R) + 0.587* static_cast<double>(G) + 0.114*static_cast<double>(B);

    std::cout << "Gia tri grayscale: " << std::fixed << std::setprecision(2) << Y;
    
    return 0;
}
