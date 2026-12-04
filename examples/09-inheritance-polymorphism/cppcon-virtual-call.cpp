#include <iostream>

struct Object {
    explicit Object(unsigned id) : id(id) {}
    virtual unsigned get_id3() const { return id + 3; }
    virtual ~Object() = default;
    unsigned id;
};

struct Item : Object {
    explicit Item(unsigned id) : Object(id) {}
    unsigned get_id3() const override { return id + 3; }
};

int main() {
    Item first{1}, second{3};
    const Object* objects[]{&first, &second};
    unsigned sum = 0;
    for (const Object* object : objects) sum += object->get_id3();
    std::cout << sum << '\n';
}
