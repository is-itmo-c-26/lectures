#include "protected-destructor.hpp"

int main() {
    Derived object;
    const Base& reference = object;
    reference.identify();
}
