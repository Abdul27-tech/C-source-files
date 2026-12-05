// Q1(c) Vendor ranking component - 2205 ST Data Structures and Algorithms
// Name: ______________   Reg No: ______________
// Build: g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined q1_ranking.cpp -o q1_ranking
#include <algorithm>   // std::stable_sort is used ONLY in main() as an independent check
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct Vendor {
    int id;
    std::string name;
    int dues;            // thousands of shillings
};

// ---------- Stable top-down merge sort (own implementation) ----------
// 'before(x, y)' is true when x must come strictly before y.
// Design decision: on a tie we take from the LEFT run, which keeps equal
// elements in their original (payment) order => the sort is stable.
template <typename T, typename Before>
void mergeRuns(std::vector<T>& a, std::vector<T>& tmp, std::size_t lo,
               std::size_t mid, std::size_t hi, Before before, long long& cmp) {
    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        ++cmp;
        if (before(a[j], a[i])) tmp[k++] = a[j++];   // right strictly first
        else                    tmp[k++] = a[i++];   // tie or left first
    }
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi)  tmp[k++] = a[j++];
    for (k = lo; k < hi; ++k) a[k] = tmp[k];
}

template <typename T, typename Before>
void mergeSortRec(std::vector<T>& a, std::vector<T>& tmp, std::size_t lo,
                  std::size_t hi, Before before, long long& cmp) {
    if (hi - lo < 2) return;                          // 0 or 1 element: sorted
    std::size_t mid = lo + (hi - lo) / 2;
    mergeSortRec(a, tmp, lo, mid, before, cmp);
    mergeSortRec(a, tmp, mid, hi, before, cmp);
    mergeRuns(a, tmp, lo, mid, hi, before, cmp);
}

// Returns the number of key comparisons made. Works on an empty vector.
template <typename T, typename Before>
long long mergeSort(std::vector<T>& a, Before before) {
    long long cmp = 0;
    if (a.size() < 2) return cmp;
    std::vector<T> tmp(a.size());                     // O(n) auxiliary space
    mergeSortRec(a, tmp, 0, a.size(), before, cmp);
    return cmp;
}

// ---------- Binary search on a vector sorted ascending by id ----------
// Returns the index, or -1 when the id is absent (or the vector is empty).
long binarySearchById(const std::vector<Vendor>& v, int id) {
    long lo = 0, hi = static_cast<long>(v.size()) - 1;
    while (lo <= hi) {
        long mid = lo + (hi - lo) / 2;                // avoids overflow
        if (v[mid].id == id) return mid;
        if (v[mid].id < id) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

// ---------- Register ----------
// byPayment_ keeps records in the order payments arrived (the tie-break order).
// byId_ is an id-sorted copy, rebuilt lazily, so lookups are O(log n).
// Assumption: vendor IDs are unique.
class VendorRegister {
    std::vector<Vendor> byPayment_;
    mutable std::vector<Vendor> byId_;
    mutable bool idIndexStale_ = true;
public:
    void add(const Vendor& v) { byPayment_.push_back(v); idIndexStale_ = true; }
    std::size_t size() const { return byPayment_.size(); }
    bool empty() const { return byPayment_.empty(); }

    // Highest dues first; equal dues keep payment order (stable).
    std::vector<Vendor> rank(long long* comparisons = nullptr) const {
        std::vector<Vendor> r = byPayment_;
        long long c = mergeSort(r, [](const Vendor& x, const Vendor& y) { return x.dues > y.dues; });
        if (comparisons) *comparisons = c;
        return r;
    }

    // Pointer is valid until the next add().
    const Vendor* findById(int id) const {
        if (idIndexStale_) {
            byId_ = byPayment_;
            mergeSort(byId_, [](const Vendor& x, const Vendor& y) { return x.id < y.id; });
            idIndexStale_ = false;
        }
        long pos = binarySearchById(byId_, id);
        return pos < 0 ? nullptr : &byId_[static_cast<std::size_t>(pos)];
    }
};

static void printRanking(const std::vector<Vendor>& r) {
    if (r.empty()) { std::cout << "  (register is empty - nothing to rank)\n"; return; }
    int rank = 1;
    for (const Vendor& v : r)
        std::cout << "  " << std::setw(2) << rank++ << ". " << std::left << std::setw(8) << v.name
                  << std::right << " id=" << std::setw(4) << v.id << "  dues=" << v.dues << "\n";
}

int main() {
    bool allOk = true;
    auto check = [&](bool cond, const char* what) {
        std::cout << (cond ? "[PASS] " : "[FAIL] ") << what << "\n";
        if (!cond) allOk = false;
    };

    // ---- Test 1: the eight checking records (payment order) ----
    VendorRegister reg;
    reg.add({305, "Akello", 45});  reg.add({112, "Babirye", 20});
    reg.add({478, "Ochieng", 35}); reg.add({221, "Dembe", 20});
    reg.add({590, "Ekwaru", 50});  reg.add({143, "Faith", 10});
    reg.add({367, "Gulu", 35});    reg.add({254, "Hassan", 15});

    long long cmp = 0;
    std::vector<Vendor> r = reg.rank(&cmp);
    std::cout << "Ranking of the 8 check records (" << cmp << " comparisons):\n";
    printRanking(r);
    const char* expected[] = {"Ekwaru", "Akello", "Ochieng", "Gulu", "Babirye", "Dembe", "Hassan", "Faith"};
    bool same = r.size() == 8;
    for (std::size_t i = 0; same && i < 8; ++i) same = (r[i].name == expected[i]);
    check(same, "ranking matches hand trace (stable: Ochieng before Gulu, Babirye before Dembe)");
    check(cmp == 16, "merge sort made 16 comparisons, as in the hand trace");

    // ---- Test 2: binary search by ID ----
    const Vendor* f = reg.findById(478);
    check(f && f->name == "Ochieng", "findById(478) -> Ochieng");
    check(reg.findById(112) && reg.findById(112)->name == "Babirye", "findById(112) -> Babirye (smallest id)");
    check(reg.findById(590) && reg.findById(590)->name == "Ekwaru", "findById(590) -> Ekwaru (largest id)");
    check(reg.findById(999) == nullptr, "findById(999) -> not found");

    // ---- Test 3: empty register must not fail ----
    VendorRegister empty;
    std::cout << "Empty register:\n";
    printRanking(empty.rank());
    check(empty.rank().empty(), "rank() of an empty register returns an empty list");
    check(empty.findById(1) == nullptr, "findById on an empty register returns not found");

    // ---- Test 4: single record ----
    VendorRegister one; one.add({7, "Solo", 5});
    check(one.rank().size() == 1 && one.findById(7) != nullptr, "single-record register works");

    // ---- Test 5: 5000 random vendors against std::stable_sort (independent check) ----
    std::mt19937 gen(2026);
    std::uniform_int_distribution<int> duesDist(0, 100);
    VendorRegister big;
    std::vector<Vendor> copy;
    for (int i = 0; i < 5000; ++i) {
        Vendor v{10000 + i * 3, "V" + std::to_string(i), duesDist(gen)};
        big.add(v); copy.push_back(v);
    }
    std::stable_sort(copy.begin(), copy.end(), [](const Vendor& a, const Vendor& b) { return a.dues > b.dues; });
    std::vector<Vendor> mine = big.rank();
    bool identical = mine.size() == copy.size();
    for (std::size_t i = 0; identical && i < mine.size(); ++i)
        identical = (mine[i].id == copy[i].id);       // same order, including ties
    check(identical, "5000 random vendors: identical to std::stable_sort (so stable)");
    bool allFound = true;
    for (int i = 0; i < 5000 && allFound; i += 7) allFound = big.findById(10000 + i * 3) != nullptr;
    check(allFound && big.findById(10001) == nullptr, "5000 vendors: every sampled id found, a missing id rejected");

    std::cout << (allOk ? "ALL TESTS PASSED\n" : "SOME TESTS FAILED\n");
    return allOk ? 0 : 1;
}
