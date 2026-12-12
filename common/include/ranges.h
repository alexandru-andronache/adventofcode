#pragma once
#include <algorithm>
#include <initializer_list>
#include <iterator>
#include <utility>
#include <vector>

namespace aoc {
    // A set of integers stored as sorted, non-overlapping and non-adjacent closed ranges [first, second]
    template<typename T>
    class Ranges {
    public:
        using range = std::pair<T, T>;

        Ranges() = default;
        Ranges(std::initializer_list<range> ranges) {
            for (const auto& r : ranges) {
                addRange(r.first, r.second);
            }
        }

        // adds [start, end]; ranges that overlap or touch it are merged
        void addRange(T start, T end) {
            if (start > end) {
                return;
            }
            std::vector<range> result;
            result.reserve(mRanges.size() + 1);
            bool placed = false;
            for (const auto& r : mRanges) {
                if (r.second < start && r.second + 1 != start) {
                    result.push_back(r);
                }
                else if (r.first > end && r.first - 1 != end) {
                    if (!placed) {
                        result.emplace_back(start, end);
                        placed = true;
                    }
                    result.push_back(r);
                }
                else {
                    start = std::min(start, r.first);
                    end = std::max(end, r.second);
                }
            }
            if (!placed) {
                result.emplace_back(start, end);
            }
            mRanges = std::move(result);
        }

        // linear merge of two sorted sets
        void add(const Ranges& other) {
            std::vector<range> sorted;
            sorted.reserve(mRanges.size() + other.mRanges.size());
            std::ranges::merge(mRanges, other.mRanges, std::back_inserter(sorted));

            std::vector<range> result;
            for (const auto& r : sorted) {
                if (!result.empty() && (r.first <= result.back().second || r.first - 1 == result.back().second)) {
                    result.back().second = std::max(result.back().second, r.second);
                }
                else {
                    result.push_back(r);
                }
            }
            mRanges = std::move(result);
        }

        // removes [start, end]
        void removeRange(T start, T end) {
            if (start > end) {
                return;
            }
            std::vector<range> result;
            for (const auto& r : mRanges) {
                if (r.second < start || r.first > end) {
                    result.push_back(r);
                    continue;
                }
                if (r.first < start) {
                    result.emplace_back(r.first, start - 1);
                }
                if (r.second > end) {
                    result.emplace_back(end + 1, r.second);
                }
            }
            mRanges = std::move(result);
        }

        [[nodiscard]] Ranges subtract(T start, T end) const {
            Ranges result = *this;
            result.removeRange(start, end);
            return result;
        }

        [[nodiscard]] Ranges subtract(const Ranges& other) const {
            Ranges result;
            size_t j = 0;
            for (const auto& r : mRanges) {
                T start = r.first;
                bool consumed = false;
                while (j < other.mRanges.size() && other.mRanges[j].second < start) {
                    j++;
                }
                // other ranges overlapping r cut it into pieces; the last one may also cut the next range
                size_t k = j;
                while (k < other.mRanges.size() && other.mRanges[k].first <= r.second) {
                    if (other.mRanges[k].first > start) {
                        result.mRanges.emplace_back(start, other.mRanges[k].first - 1);
                    }
                    if (other.mRanges[k].second >= r.second) {
                        consumed = true;
                        break;
                    }
                    start = other.mRanges[k].second + 1;
                    k++;
                }
                if (!consumed) {
                    result.mRanges.emplace_back(start, r.second);
                }
                j = k;
            }
            return result;
        }

        [[nodiscard]] Ranges intersect(T start, T end) const {
            Ranges result;
            for (const auto& r : mRanges) {
                if (std::max(r.first, start) <= std::min(r.second, end)) {
                    result.mRanges.emplace_back(std::max(r.first, start), std::min(r.second, end));
                }
            }
            return result;
        }

        [[nodiscard]] Ranges intersect(const Ranges& other) const {
            Ranges result;
            size_t i = 0, j = 0;
            while (i < mRanges.size() && j < other.mRanges.size()) {
                const T lo = std::max(mRanges[i].first, other.mRanges[j].first);
                const T hi = std::min(mRanges[i].second, other.mRanges[j].second);
                if (lo <= hi) {
                    result.mRanges.emplace_back(lo, hi);
                }
                if (mRanges[i].second < other.mRanges[j].second) {
                    i++;
                }
                else {
                    j++;
                }
            }
            return result;
        }

        // everything inside [lower, upper] that is not in the set
        [[nodiscard]] Ranges complement(T lower, T upper) const {
            Ranges result;
            if (lower > upper) {
                return result;
            }
            T next = lower;
            bool reachedEnd = false;
            for (const auto& r : mRanges) {
                if (r.second < lower) {
                    continue;
                }
                if (r.first > upper) {
                    break;
                }
                if (r.first > next) {
                    result.mRanges.emplace_back(next, r.first - 1);
                }
                if (r.second >= upper) {
                    reachedEnd = true;
                    break;
                }
                next = r.second + 1;
            }
            if (!reachedEnd) {
                result.mRanges.emplace_back(next, upper);
            }
            return result;
        }

        // every value moved by offset
        [[nodiscard]] Ranges shift(T offset) const {
            Ranges result;
            for (const auto& r : mRanges) {
                result.mRanges.emplace_back(r.first + offset, r.second + offset);
            }
            return result;
        }

        // every value x replaced by center - x
        [[nodiscard]] Ranges mirror(T center) const {
            Ranges result;
            for (auto it = mRanges.rbegin(); it != mRanges.rend(); ++it) {
                result.mRanges.emplace_back(center - it->second, center - it->first);
            }
            return result;
        }

        [[nodiscard]] bool isInRange(T value) const {
            auto it = std::ranges::lower_bound(mRanges, value, {}, &range::second);
            return it != mRanges.end() && it->first <= value;
        }

        // true if every value of [start, end] is in the set
        [[nodiscard]] bool contains(T start, T end) const {
            auto it = std::ranges::lower_bound(mRanges, start, {}, &range::second);
            return it != mRanges.end() && it->first <= start && end <= it->second;
        }

        // true if at least one value of [start, end] is in the set
        [[nodiscard]] bool overlaps(T start, T end) const {
            auto it = std::ranges::lower_bound(mRanges, start, {}, &range::second);
            return it != mRanges.end() && it->first <= end;
        }

        // number of values in the set
        [[nodiscard]] unsigned long long count() const {
            unsigned long long count = 0;
            for (const auto& r : mRanges) {
                count += static_cast<unsigned long long>(r.second - r.first) + 1;
            }
            return count;
        }

        [[nodiscard]] bool empty() const { return mRanges.empty(); }
        // smallest and largest value, the set must not be empty
        [[nodiscard]] T min() const { return mRanges.front().first; }
        [[nodiscard]] T max() const { return mRanges.back().second; }
        [[nodiscard]] const std::vector<range>& ranges() const { return mRanges; }

        bool operator==(const Ranges& other) const = default;

    private:
        std::vector<range> mRanges;
    };
}
