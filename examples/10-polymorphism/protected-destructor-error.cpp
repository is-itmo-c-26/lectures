#include "protected-destructor.hpp"

void destroy(Base* object) {
    delete object;  // Ошибка: деструктор Base защищён.
}
