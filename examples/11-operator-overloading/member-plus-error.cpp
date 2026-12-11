class Rational {
public:
    Rational(int numerator = 0, int denominator = 1)  // не explicit
        : numerator_(numerator), denominator_(denominator) {}

    Rational operator+(const Rational& other) const;  // метод

private:
    int numerator_;
    int denominator_;
};

Rational AddRight(const Rational& number) {
    return number + 1;  // number.operator+(Rational{1})
}

Rational AddLeft(const Rational& number) {
    return 1 + number;  // ошибка: у int нет метода operator+
}
