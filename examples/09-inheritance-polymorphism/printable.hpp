#pragma once
#include <ostream>

class Printable {
public:
    virtual ~Printable() = default;
    friend std::ostream& operator<<(std::ostream& stream,
                                    const Printable& value) {
        value.print(stream);
        return stream;
    }

private:
    virtual void print(std::ostream& stream) const = 0;
};
