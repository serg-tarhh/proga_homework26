#include "sort.hpp"
#include <algorithm>
#include <memory>
#include <limits>

namespace biv {
void bubble_sort_classic(int* a, int n) {
    for (int end = n - 1; end > 0; --end)
        for (int i = 0; i < end; ++i)
            if (a[i] > a[i + 1]) std::swap(a[i], a[i + 1]);
}

// Индекс слева от последнего обмена, либо -1, если обменов не было.
static int forward_pass(int* a, int left, int right) {
    int last = -1;
    for (int i = left; i < right; ++i) {
        if (a[i] > a[i + 1]) {
            std::swap(a[i], a[i + 1]);
            last = i;
        }
    }
    return last;
}

void bubble_early(int* a, int n) {
    for (int end = n - 1; end > 0; --end)
        if (forward_pass(a, 0, end) < 0) break;
}

void bubble_last(int* a, int n) {
    int end = n - 1;
    while (end > 0) end = forward_pass(a, 0, end);
}

static void shake(int* a, int n, bool shorten_right) {
    int left = 0, right = n - 1;
    while (left < right) {
        const int last = forward_pass(a, left, right);
        if (last < 0) break;
        right = shorten_right ? last : right - 1;
        for (int i = right; i > left; --i)
            if (a[i] < a[i - 1]) std::swap(a[i], a[i - 1]);
        ++left;
    }
}

void shaker(int* a, int n) { shake(a, n, false); }
void shaker_last(int* a, int n) { shake(a, n, true); }

void odd_even(int* a, int n) {
    bool changed;
    do {
        changed = false;
        for (int parity = 0; parity < 2; ++parity) {
            for (int i = parity; i < n - 1; i += 2) {
                if (a[i] > a[i + 1]) {
                    std::swap(a[i], a[i + 1]);
                    changed = true;
                }
            }
        }
    } while (changed);
}

void comb(int* a, int n) {
    int gap = n;
    bool changed;
    do {
        gap = std::max(1, int(gap / 1.3));
        changed = false;
        for (int i = 0; i < n - gap; ++i) {
            if (a[i] > a[i + gap]) {
                std::swap(a[i], a[i + gap]);
                changed = true;
            }
        }
    } while (gap > 1 || changed);
}

void selection(int* a, int n) {
    for (int i = 0; i < n - 1; ++i) {
        int pos = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[pos]) pos = j;
        std::swap(a[pos], a[i]);
    }
}

static void insert_with_gap(int* a, int n, int gap) {
    for (int i = gap; i < n; ++i) {
        const int value = a[i];
        int j = i;
        while (j >= gap && a[j - gap] > value) {
            a[j] = a[j - gap];
            j -= gap;
        }
        a[j] = value;
    }
}

void insertion(int* a, int n) { insert_with_gap(a, n, 1); }

void binary_insertion(int* a, int n) {
    for (int i = 1; i < n; ++i) {
        const int value = a[i];
        int lo = 0, hi = i;
        while (lo < hi) {
            const int mid = lo + (hi - lo) / 2;
            if (a[mid] <= value) lo = mid + 1;
            else hi = mid;
        }
        for (int j = i; j > lo; --j) a[j] = a[j - 1];
        a[lo] = value;
    }
}

void shell(int* a, int n) {
    for (int gap = n / 2; gap > 0; gap /= 2)
        insert_with_gap(a, n, gap);
}

static void sift_down(int* a, int n, int root) {
    while (root < n / 2) {
        int child = root * 2 + 1;
        if (child + 1 < n && a[child + 1] > a[child]) ++child;
        if (a[root] >= a[child]) break;
        std::swap(a[root], a[child]);
        root = child;
    }
}

void heap(int* a, int n) {
    for (int i = n / 2 - 1; i >= 0; --i) sift_down(a, n, i);
    for (int i = n - 1; i > 0; --i) {
        std::swap(a[0], a[i]);
        sift_down(a, i, 0);
    }
}

static int median(int x, int y, int z) {
    if (x > y) std::swap(x, y);
    return std::max(x, std::min(y, z));
}

// depth == -1 отключает ограничение глубины для обычной быстрой сортировки.
static void partition_sort(int* a, int n, int depth) {
    while (n > 1) {
        if (depth == 0) return heap(a, n);
        if (depth > 0) {
            if (n <= 16) return insertion(a, n);
            --depth;
        }
        const int pivot = median(a[0], a[n / 2], a[n - 1]);
        int lo = 0, i = 0, hi = n;
        while (i < hi) {
            if (a[i] < pivot) std::swap(a[lo++], a[i++]);
            else if (a[i] > pivot) std::swap(a[i], a[--hi]);
            else ++i;
        }
        // Равные опорному уже на месте. Рекурсия только для меньшей части.
        if (lo < n - hi) {
            partition_sort(a, lo, depth);
            a += hi;
            n -= hi;
        } else {
            partition_sort(a + hi, n - hi, depth);
            n = lo;
        }
    }
}

void quick(int* a, int n) { partition_sort(a, n, -1); }

void intro(int* a, int n) {
    int limit = 0;
    for (int size = n; size > 1; size /= 2) limit += 2;
    partition_sort(a, n, limit);
}

static void merge_parts(int* a, int n, int* buffer) {
    if (n < 2) return;
    const int mid = n / 2;
    merge_parts(a, mid, buffer);
    merge_parts(a + mid, n - mid, buffer);
    int left = 0, right = mid;
    for (int i = 0; i < n; ++i) {
        if (right == n || (left < mid && a[left] <= a[right]))
            buffer[i] = a[left++];
        else buffer[i] = a[right++];
    }
    std::copy_n(buffer, n, a);
}

void merge(int* a, int n) {
    if (n < 2) return;
    auto buffer = std::make_unique<int[]>(n);
    merge_parts(a, n, buffer.get());
}

constexpr int bits = std::numeric_limits<unsigned>::digits;

// Инверсия знакового бита ставит отрицательные ключи перед положительными.
static unsigned key(int value) {
    return static_cast<unsigned>(value) ^ (1u << (bits - 1));
}

static void split_bit(int* a, int n, unsigned mask) {
    if (n < 2 || !mask) return;
    int left = 0, right = n;
    while (left < right) {
        if (key(a[left]) & mask) std::swap(a[left], a[--right]);
        else ++left;
    }
    split_bit(a, left, mask >> 1);
    split_bit(a + left, n - left, mask >> 1);
}

void msd(int* a, int n) { split_bit(a, n, 1u << (bits - 1)); }

void lsd(int* a, int n) {
    if (n < 2) return;
    auto buffer = std::make_unique<int[]>(n);
    constexpr int radix = 256;
    for (int shift = 0; shift < bits; shift += 8) {
        int next[radix] = {};
        for (int i = 0; i < n; ++i) ++next[(key(a[i]) >> shift) & 255u];
        int start = 0;
        for (int& count : next) {
            const int size = count;
            count = start;
            start += size;
        }
        for (int i = 0; i < n; ++i)
            buffer[next[(key(a[i]) >> shift) & 255u]++] = a[i];
        std::copy_n(buffer.get(), n, a);
    }
}
}
