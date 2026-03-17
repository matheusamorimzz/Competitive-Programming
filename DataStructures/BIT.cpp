struct BIT {
    vector<int> bit, arr;
    int _n;

    // Construtor vazio: O(N)
    BIT(int n) : _n(n) {
        bit.assign(n + 1, 0);
        arr.assign(n + 1, 0);
    }

    // Construtor a partir de um vetor: O(N log N)
    BIT(const vector<int>& a) : BIT(a.size()) {
        for (size_t i = 0; i < a.size(); i++) {
            set(i, a[i]);
        }
    }

    // Point Add: O(log N)
    void add(int idx, int delta) {
        arr[idx] += delta;
        for (++idx; idx <= _n; idx += (idx & -idx)) {
            bit[idx] += delta;
        }
    }

    // Point Update: O(log N)
    void set(int idx, int val) { 
        add(idx, val - arr[idx]); 
    }

    // Prefix Sum: O(log N)
    int sum(int idx) {
        int ret = 0;
        for (++idx; idx > 0; idx -= (idx & -idx)) {
            ret += bit[idx];
        }
        return ret;
    }

    // Range Query: O(log N)
    int sum(int l, int r) {
        if (l > r) return 0;
        return sum(r) - sum(l - 1);
    }
};
