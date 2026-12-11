#include <iostream>

class Wallet {
public:
    explicit Wallet(int money) : money_(money) {}

    friend void PrintMoney(const Wallet& wallet);  // друг класса

private:
    int money_;
};

void PrintMoney(const Wallet& wallet) {
    std::cout << wallet.money_ << '\n';  // закрытое поле
}

int main() {
    const Wallet wallet{100};
    PrintMoney(wallet);
}
