#include "RangesTest.h"

#include <random>

TEST_F(RangesTests, testIfNumberInsideRange) {
    aoc::Ranges<int> ranges;
    ranges.addRange(3, 5);
    ranges.addRange(10, 14);
    ranges.addRange(16, 20);
    ranges.addRange(12, 18);
    ASSERT_TRUE(ranges.isInRange(5));
    ASSERT_TRUE(ranges.isInRange(11));
    ASSERT_TRUE(ranges.isInRange(17));
    ASSERT_FALSE(ranges.isInRange(1));
    ASSERT_FALSE(ranges.isInRange(8));
    ASSERT_FALSE(ranges.isInRange(32));
}

TEST_F(RangesTests, testCount) {
    aoc::Ranges<int> ranges;
    ranges.addRange(3, 5);
    ranges.addRange(10, 14);
    ranges.addRange(16, 20);
    ranges.addRange(12, 18);
    ASSERT_EQ(ranges.count(), 14);
}

using Set = aoc::Ranges<int>;
using Pairs = std::vector<std::pair<int, int>>;

TEST_F(RangesTests, testAddMergesOverlappingAndAdjacentRanges) {
    Set ranges{{10, 14}, {3, 5}, {6, 8}, {12, 18}, {30, 30}};
    ASSERT_EQ(ranges.ranges(), (Pairs{{3, 8}, {10, 18}, {30, 30}}));

    ranges.addRange(9, 29);
    ASSERT_EQ(ranges.ranges(), (Pairs{{3, 30}}));

    ranges.addRange(5, 4);
    ASSERT_EQ(ranges.ranges(), (Pairs{{3, 30}}));
}

TEST_F(RangesTests, testAddOtherSet) {
    Set ranges{{1, 3}, {10, 12}};
    ranges.add(Set{{2, 5}, {20, 21}});
    ASSERT_EQ(ranges.ranges(), (Pairs{{1, 5}, {10, 12}, {20, 21}}));
}

TEST_F(RangesTests, testRemoveRange) {
    Set ranges{{1, 10}, {20, 30}};
    ASSERT_EQ(ranges.subtract(4, 6).ranges(), (Pairs{{1, 3}, {7, 10}, {20, 30}}));
    ASSERT_EQ(ranges.subtract(1, 10).ranges(), (Pairs{{20, 30}}));
    ASSERT_EQ(ranges.subtract(8, 25).ranges(), (Pairs{{1, 7}, {26, 30}}));
    ASSERT_EQ(ranges.subtract(11, 19), ranges);
    ASSERT_TRUE(ranges.subtract(0, 100).empty());
    ASSERT_EQ(ranges.ranges(), (Pairs{{1, 10}, {20, 30}}));
}

TEST_F(RangesTests, testSubtractSet) {
    Set ranges{{1, 10}, {20, 30}};
    ASSERT_EQ(ranges.subtract(Set{{3, 4}, {9, 21}}).ranges(), (Pairs{{1, 2}, {5, 8}, {22, 30}}));
}

TEST_F(RangesTests, testIntersect) {
    Set ranges{{1, 10}, {20, 30}};
    ASSERT_EQ(ranges.intersect(5, 25).ranges(), (Pairs{{5, 10}, {20, 25}}));
    ASSERT_TRUE(ranges.intersect(11, 19).empty());
    ASSERT_EQ(ranges.intersect(Set{{0, 2}, {9, 21}, {30, 40}}).ranges(), (Pairs{{1, 2}, {9, 10}, {20, 21}, {30, 30}}));
}

TEST_F(RangesTests, testComplement) {
    Set ranges{{3, 5}, {10, 14}};
    ASSERT_EQ(ranges.complement(0, 20).ranges(), (Pairs{{0, 2}, {6, 9}, {15, 20}}));
    ASSERT_EQ(ranges.complement(3, 14).ranges(), (Pairs{{6, 9}}));
    ASSERT_EQ(ranges.complement(4, 12).ranges(), (Pairs{{6, 9}}));
    ASSERT_EQ(ranges.complement(20, 30).ranges(), (Pairs{{20, 30}}));
    ASSERT_TRUE(ranges.complement(11, 12).empty());
    ASSERT_EQ(Set{}.complement(1, 5).ranges(), (Pairs{{1, 5}}));
}

TEST_F(RangesTests, testShiftAndMirror) {
    Set ranges{{1, 3}, {10, 12}};
    ASSERT_EQ(ranges.shift(-5).ranges(), (Pairs{{-4, -2}, {5, 7}}));
    ASSERT_EQ(ranges.mirror(20).ranges(), (Pairs{{8, 10}, {17, 19}}));
}

TEST_F(RangesTests, testContainsAndOverlaps) {
    Set ranges{{3, 8}, {10, 18}};
    ASSERT_TRUE(ranges.contains(4, 8));
    ASSERT_FALSE(ranges.contains(4, 9));
    ASSERT_FALSE(ranges.contains(8, 10));
    ASSERT_TRUE(ranges.overlaps(8, 10));
    ASSERT_TRUE(ranges.overlaps(0, 100));
    ASSERT_FALSE(ranges.overlaps(9, 9));
    ASSERT_FALSE(ranges.overlaps(19, 25));
}

TEST_F(RangesTests, testMinMaxAndEmpty) {
    Set ranges;
    ASSERT_TRUE(ranges.empty());
    ASSERT_EQ(ranges.count(), 0);
    ranges.addRange(-5, 3);
    ranges.addRange(10, 12);
    ASSERT_EQ(ranges.min(), -5);
    ASSERT_EQ(ranges.max(), 12);
    ASSERT_EQ(ranges.count(), 12);
}

TEST_F(RangesTests, testUnsignedLimits) {
    aoc::Ranges<unsigned long long> ranges{{0, 4}, {10, std::numeric_limits<unsigned long long>::max()}};
    ASSERT_EQ(ranges.complement(0, std::numeric_limits<unsigned long long>::max()).ranges().size(), 1);
    ASSERT_EQ(ranges.subtract(0, 4).ranges().front().first, 10ULL);
    ASSERT_TRUE(ranges.isInRange(std::numeric_limits<unsigned long long>::max()));
}
TEST_F(RangesTests, testSetOperationsMatchBruteForce) {
    std::mt19937 generator(2026);
    auto randomSet = [&](std::vector<bool>& bits) {
        Set set;
        bits.assign(100, false);
        for (int k = 0; k < 8; ++k) {
            const int a = generator() % 100;
            const int b = std::min(99, a + static_cast<int>(generator() % 12));
            set.addRange(a, b);
            for (int i = a; i <= b; ++i) bits[i] = true;
        }
        return set;
    };
    auto matches = [](const Set& set, const std::vector<bool>& bits) {
        for (int i = 0; i < 100; ++i) {
            if (set.isInRange(i) != bits[i]) return false;
        }
        return set.count() == static_cast<unsigned long long>(std::count(bits.begin(), bits.end(), true));
    };

    for (int round = 0; round < 200; ++round) {
        std::vector<bool> a, b;
        const Set first = randomSet(a);
        const Set second = randomSet(b);
        std::vector<bool> expectedUnion(100), expectedIntersection(100), expectedDifference(100);
        for (int i = 0; i < 100; ++i) {
            expectedUnion[i] = a[i] || b[i];
            expectedIntersection[i] = a[i] && b[i];
            expectedDifference[i] = a[i] && !b[i];
        }
        Set merged = first;
        merged.add(second);
        ASSERT_TRUE(matches(merged, expectedUnion));
        ASSERT_TRUE(matches(first.intersect(second), expectedIntersection));
        ASSERT_TRUE(matches(first.subtract(second), expectedDifference));
    }
}
