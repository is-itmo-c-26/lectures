#include <iostream>

int requests = 0;
int failures = 0;

template<int& Total, int* Errors = nullptr>
void record(bool success) {
    ++Total;
    if constexpr (Errors != nullptr) {
        if (!success) {
            ++*Errors;
        }
    }
}

int main() {
    record<requests>(true);
    record<requests, &failures>(false);
    std::cout << requests << ' ' << failures << '\n';
}
