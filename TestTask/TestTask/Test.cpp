#include "interval_map.h"

#include <gtest/gtest.h>
#include <array>
#include <limits>
#include <random>

TEST(IntervalMapTest, IntervalsWithSameValue) {
    interval_map<int, char> map('A');
    map.assign(1, 20, 'A');
    map.assign(3, 14, 'A');
    map.assign(std::numeric_limits<int>::min(), 7, 'A');
    EXPECT_EQ(map.size(), 0);
    EXPECT_EQ(map[0], 'A'); // 0 => 'A'
    EXPECT_EQ(map[1], 'A'); // 1-2 => 'A'
    EXPECT_EQ(map[15], 'A'); // 15 => 'A'
    EXPECT_EQ(map[21], 'A'); // 21 => 'A'

    map.assign(700, 720, 'G');
    map.assign(703, 733, 'G');
    map.assign(670, 705, 'G');
    EXPECT_EQ(map[670], 'G');
    EXPECT_EQ(map[732], 'G');
    EXPECT_EQ(map[733], 'A');
    EXPECT_EQ(map.size(), 2);
}

TEST(IntervalMapTest, OverlappingAssignments) {
    interval_map<int, char> map('A');

    map.assign(1, 5, 'B');
    map.assign(3, 8, 'C');
    map.assign(2, 5, 'D');

    EXPECT_EQ(map[1], 'B'); // 1 => 'B'
    EXPECT_EQ(map[2], 'D'); // 2-4 => 'D'
    EXPECT_EQ(map[6], 'C'); // 6 => 'C'
}

TEST(IntervalMapTest, BoundaryAssignments) {
    interval_map<int, char> map('A');

    map.assign(std::numeric_limits<int>::min(), std::numeric_limits<int>::min() + 20, 'B');
    EXPECT_EQ(map[std::numeric_limits<int>::min()], 'B'); // Min to Min+19 => 'B'
    EXPECT_EQ(map[std::numeric_limits<int>::min() + 20], 'A'); // Above the assigned range

    map.assign(std::numeric_limits<int>::max() - 10, std::numeric_limits<int>::max(), 'F');
    EXPECT_EQ(map[std::numeric_limits<int>::max() - 11], 'A'); // Below the assigned range
    EXPECT_EQ(map[std::numeric_limits<int>::max() - 10], 'F'); // Max-10 to Max => 'F'
    EXPECT_EQ(map[std::numeric_limits<int>::max()], 'A'); // Above maximum bound
}

TEST(IntervalMapTest, MoreAssignments) {
    interval_map<int, char> map('A');
    map.assign(1, 20, 'd');

    map.assign(1, 19, 'P');
    EXPECT_EQ(map[0], 'A'); // 0 => 'A'
    EXPECT_EQ(map[1], 'P'); // 1 => 'P'
    EXPECT_EQ(map[2], 'P'); // 2 => 'P'
    EXPECT_EQ(map[20], 'A'); // 20 => 'A'
    EXPECT_EQ(map[21], 'A'); // 21 => 'A'

    map.assign(20, 22, 'P');
    EXPECT_EQ(map[19], 'd'); // 19 => 'd'
    EXPECT_EQ(map[20], 'P'); // 20-22 => 'P'
    EXPECT_EQ(map[23], 'A'); // 23 => 'A'

    map.assign(19, 29, 'P');
    EXPECT_EQ(map[18], 'P'); // 18 => 'P'
    EXPECT_EQ(map[19], 'P'); // 19 => 'P'
    EXPECT_EQ(map[20], 'P'); // 20-22 => 'P'
    EXPECT_EQ(map[29], 'A'); // 29 => 'A'
    EXPECT_EQ(map[30], 'A'); // 30 => 'A'

    map.assign(1, 5, 'B');
    EXPECT_EQ(map[0], 'A'); // 0 => 'A'
    EXPECT_EQ(map[1], 'B'); // 1-4 => 'B'
    EXPECT_EQ(map[6], 'P'); // 6-19 => 'P'
    EXPECT_EQ(map[20], 'P'); // 20-22 => 'P'
    EXPECT_EQ(map[29], 'A'); // 29 => 'A'

    map.assign(3, 8, 'C');
    EXPECT_EQ(map[0], 'A'); // 0 => 'A'
    EXPECT_EQ(map[1], 'B'); // 1 => 'B'
    EXPECT_EQ(map[3], 'C'); // 3-8 => 'C'
    EXPECT_EQ(map[8], 'P'); // 8 is outside the new interval

    map.assign(2, 5, 'D');
    EXPECT_EQ(map[1], 'B'); // 1 => 'B'
    EXPECT_EQ(map[2], 'D'); // 2-4 => 'D'
    EXPECT_EQ(map[6], 'C'); // 6 => 'C'
}

TEST(IntervalMapTest, EmptyRangesAndRevertingToDefault) {
    interval_map<int, char> map('A');
    map.assign(-2, 4, 'B');
    map.assign(4, 4, 'C');
    map.assign(5, 0, 'C');
    EXPECT_EQ(map.size(), 2);
    EXPECT_EQ(map[-2], 'B');
    EXPECT_EQ(map[4], 'A');

    map.assign(-3, 5, 'A');
    EXPECT_EQ(map.size(), 0);
    EXPECT_EQ(map[-2], 'A');
    EXPECT_EQ(map[4], 'A');
}

TEST(IntervalMapTest, ValueAndKeysCanAliasStoredValues) {
    interval_map<int, int> map(0);
    map.assign(2, 3, 1);
    map.assign(3, 4, 8);
    map.assign(map[2], map[3], map[2]);
    EXPECT_EQ(map[0], 0);
    EXPECT_EQ(map[1], 1);
    EXPECT_EQ(map[7], 1);
    EXPECT_EQ(map[8], 0);
    EXPECT_EQ(map.size(), 2);
}

namespace {
struct Key {
    explicit Key(int number) : number(number) {}
    int number;

    friend bool operator<(const Key& lhs, const Key& rhs) {
        return lhs.number < rhs.number;
    }
};

struct Value {
    explicit Value(char letter) : letter(letter) {}
    Value(const Value&) = default;
    Value& operator=(const Value&) = default;
    Value(Value&&) = delete;
    Value& operator=(Value&&) = delete;
    char letter;

    friend bool operator==(const Value& lhs, const Value& rhs) {
        return lhs.letter == rhs.letter;
    }
};
}

TEST(IntervalMapTest, UsesOnlyRequiredKeyAndValueOperations) {
    interval_map<Key, Value> map(Value{'A'});
    map.assign(Key{1}, Key{4}, Value{'B'});
    map.assign(Key{3}, Key{5}, Value{'C'});
    EXPECT_EQ(map[Key{0}].letter, 'A');
    EXPECT_EQ(map[Key{2}].letter, 'B');
    EXPECT_EQ(map[Key{3}].letter, 'C');
    EXPECT_EQ(map[Key{5}].letter, 'A');
    EXPECT_EQ(map.size(), 3);
}

TEST(IntervalMapTest, RandomAssignmentsMatchDenseModelAndStayCanonical) {
    constexpr int minPoint = -33;
    constexpr int maxPoint = 33;
    std::array<char, maxPoint - minPoint + 1> model;
    model.fill('A');
    interval_map<int, char> map('A');
    std::mt19937 random(42);
    std::uniform_int_distribution<int> endpoint(minPoint + 1, maxPoint - 1);
    std::uniform_int_distribution<int> letter(0, 3);

    for (int step = 0; step < 10000; ++step) {
        const int begin = endpoint(random);
        const int end = endpoint(random);
        const char val = static_cast<char>('A' + letter(random));
        map.assign(begin, end, val);
        for (int key = begin; key < end; ++key) {
            model[key - minPoint] = val;
        }

        std::size_t boundaries = 0;
        char previous = 'A';
        for (int key = minPoint; key <= maxPoint; ++key) {
            const char expected = model[key - minPoint];
            ASSERT_EQ(map[key], expected) << "step " << step << ", key " << key;
            if (expected != previous) {
                ++boundaries;
                previous = expected;
            }
        }
        ASSERT_EQ(map.size(), boundaries) << "step " << step;
    }
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
