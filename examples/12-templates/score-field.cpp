struct Score {
    int exam;
    int project;
};

template<int Score::* Field>
constexpr bool passed(const Score& score) {
    return score.*Field >= 60;
}

int main() {
    constexpr Score score{75, 50};
    static_assert(passed<&Score::exam>(score));
    static_assert(!passed<&Score::project>(score));
}
