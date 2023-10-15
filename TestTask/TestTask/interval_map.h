#pragma once

#include <cstddef>
#include <iterator>
#include <map>

template <typename K, typename V>
class interval_map {
    std::map<K, V> m_map;
    V m_valBegin;

public:
    interval_map(V const& val) : m_valBegin(val) {}

    V const& operator[](K const& key) const {
        auto after = m_map.upper_bound(key);
        return after == m_map.begin() ? m_valBegin : std::prev(after)->second;
    }

    void assign(K const& keyBegin, K const& keyEnd, V const& val) {
        if (!(keyBegin < keyEnd)) {
            return;
        }

        auto end = m_map.lower_bound(keyEnd);
        auto first = end;
        while (first != m_map.begin()) {
            auto previous = std::prev(first);
            if (previous->first < keyBegin) {
                break;
            }
            first = previous;
        }

        const bool hasEnd = end != m_map.end() && !(keyEnd < end->first);
        const V& beforeBegin = first == m_map.begin() ? m_valBegin : std::prev(first)->second;
        const V& afterEnd = hasEnd ? end->second
            : end == m_map.begin() ? m_valBegin : std::prev(end)->second;
        const bool changesAtEnd = !(val == afterEnd);

        // Prepare the new nodes before erasing any values the arguments can refer to.
        std::map<K, V> boundaries;
        if (!(beforeBegin == val)) {
            boundaries.emplace_hint(boundaries.end(), keyBegin, val);
        }
        if (!hasEnd && changesAtEnd) {
            boundaries.emplace_hint(boundaries.end(), keyEnd, afterEnd);
        }

        if (hasEnd && !changesAtEnd) {
            ++end;
        }
        while (first != end) {
            first = m_map.erase(first);
        }

        // Insert right to left so each node goes immediately before its hint.
        while (!boundaries.empty()) {
            end = m_map.insert(end, boundaries.extract(std::prev(boundaries.end())));
        }
    }

    std::size_t size() const {
        return m_map.size();
    }
};
