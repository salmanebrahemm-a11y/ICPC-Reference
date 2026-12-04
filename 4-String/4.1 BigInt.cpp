#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    static constexpr int BASE = 1000000000;
    static constexpr int BASE_DIGITS = 9;
    vector<int> a; // stored in little-endian (least significant block first)
    int sign = 1;

    BigInt() = default;
    BigInt(long long v) { *this = v; }
    BigInt(const string& s) { read(s); }

    BigInt& operator=(long long v) {
        sign = 1;
        if (v < 0) {
            sign = -1;
            v = -v;
        }
        a.clear();
        for (; v > 0; v /= BASE) a.push_back(v % BASE);
        return *this;
    }

    void trim() {
        while (!a.empty() && a.back() == 0) a.pop_back();
        if (a.empty()) sign = 1;
    }

    bool isZero() const { return a.empty(); }

    void read(const string& s) {
        sign = 1;
        a.clear();
        int pos = 0;
        while (pos < (int)s.size() && (s[pos] == '-' || s[pos] == '+')) {
            if (s[pos] == '-') sign = -sign;
            ++pos;
        }
        for (int i = (int)s.size() - 1; i >= pos; i -= BASE_DIGITS) {
            int x = 0;
            for (int j = max(pos, i - BASE_DIGITS + 1); j <= i; j++) {
                x = x * 10 + (s[j] - '0');
            }
            a.push_back(x);
        }
        trim();
    }

    friend istream& operator>>(istream& is, BigInt& v) {
        string s;
        is >> s;
        v.read(s);
        return is;
    }

    friend ostream& operator<<(ostream& os, const BigInt& v) {
        if (v.sign == -1 && !v.isZero()) os << '-';
        os << (v.a.empty() ? 0 : v.a.back());
        for (int i = (int)v.a.size() - 2; i >= 0; --i) {
            os << setw(BASE_DIGITS) << setfill('0') << v.a[i];
        }
        return os;
    }

    BigInt operator-() const {
        BigInt res = *this;
        if (!res.isZero()) res.sign = -sign;
        return res;
    }

    BigInt abs() const {
        BigInt res = *this;
        res.sign = 1;
        return res;
    }

    bool operator<(const BigInt& v) const {
        if (sign != v.sign) return sign < v.sign;
        if (a.size() != v.a.size()) return a.size() * sign < v.a.size() * v.sign;
        for (int i = (int)a.size() - 1; i >= 0; i--) {
            if (a[i] != v.a[i]) return a[i] * sign < v.a[i] * v.sign;
        }
        return false;
    }
    bool operator>(const BigInt& v) const { return v < *this; }
    bool operator<=(const BigInt& v) const { return !(v < *this); }
    bool operator>=(const BigInt& v) const { return !(*this < v); }
    bool operator==(const BigInt& v) const { return !(*this < v) && !(v < *this); }
    bool operator!=(const BigInt& v) const { return *this < v || v < *this; }

    BigInt operator+(const BigInt& v) const {
        if (sign == v.sign) {
            BigInt res = v;
            for (int i = 0, carry = 0; i < (int)max(a.size(), v.a.size()) || carry; ++i) {
                if (i == (int)res.a.size()) res.a.push_back(0);
                res.a[i] += carry + (i < (int)a.size() ? a[i] : 0);
                carry = res.a[i] >= BASE;
                if (carry) res.a[i] -= BASE;
            }
            return res;
        }
        return *this - (-v);
    }

    BigInt operator-(const BigInt& v) const {
        if (sign == v.sign) {
            if (abs() >= v.abs()) {
                BigInt res = *this;
                for (int i = 0, carry = 0; i < (int)v.a.size() || carry; ++i) {
                    res.a[i] -= carry + (i < (int)v.a.size() ? v.a[i] : 0);
                    carry = res.a[i] < 0;
                    if (carry) res.a[i] += BASE;
                }
                res.trim();
                return res;
            }
            return -(v - *this);
        }
        return *this + (-v);
    }

    BigInt operator*(const BigInt& v) const {
        BigInt res;
        res.sign = sign * v.sign;
        res.a.assign(a.size() + v.a.size(), 0);
        for (int i = 0; i < (int)a.size(); i++) {
            long long carry = 0;
            for (int j = 0; j < (int)v.a.size() || carry; j++) {
                long long cur = res.a[i + j] +
                                (long long)a[i] * (j < (int)v.a.size() ? v.a[j] : 0) + carry;
                res.a[i + j] = int(cur % BASE);
                carry = cur / BASE;
            }
        }
        res.trim();
        return res;
    }

    BigInt operator*(long long v) const {
        BigInt res = *this;
        if (v < 0) {
            res.sign = -res.sign;
            v = -v;
        }
        long long carry = 0;
        for (int i = 0; i < (int)res.a.size() || carry; ++i) {
            if (i == (int)res.a.size()) res.a.push_back(0);
            long long cur = res.a[i] * v + carry;
            res.a[i] = int(cur % BASE);
            carry = cur / BASE;
        }
        res.trim();
        return res;
    }

    BigInt operator/(int v) const {
        BigInt res = *this;
        if (v < 0) {
            res.sign = -res.sign;
            v = -v;
        }
        long long rem = 0;
        for (int i = (int)res.a.size() - 1; i >= 0; --i) {
            long long cur = res.a[i] + rem * BASE;
            res.a[i] = int(cur / v);
            rem = cur % v;
        }
        res.trim();
        return res;
    }

    int operator%(int v) const {
        if (v < 0) v = -v;
        long long m = 0;
        for (int i = (int)a.size() - 1; i >= 0; --i) {
            m = (a[i] + m * BASE) % v;
        }
        return int(m * sign);
    }

    friend pair<BigInt, BigInt> divmod(const BigInt& a1, const BigInt& b1) {
        int norm = BASE / (b1.a.back() + 1);
        BigInt a = a1.abs() * norm;
        BigInt b = b1.abs() * norm;
        BigInt q, r;
        q.a.resize(a.a.size());
        for (int i = (int)a.a.size() - 1; i >= 0; i--) {
            r = r * BASE + a.a[i];
            int s1 = r.a.size() <= b.a.size() ? 0 : r.a[b.a.size()];
            int s2 = r.a.size() <= b.a.size() - 1 ? 0 : r.a[b.a.size() - 1];
            int d = ((long long)BASE * s1 + s2) / b.a.back();
            r = r - b * d;
            while (r < 0) {
                r = r + b;
                --d;
            }
            q.a[i] = d;
        }
        q.sign = a1.sign * b1.sign;
        r.sign = a1.sign;
        q.trim();
        r.trim();
        return {q, r / norm};
    }

    BigInt operator/(const BigInt& v) const { return divmod(*this, v).first; }
    BigInt operator%(const BigInt& v) const { return divmod(*this, v).second; }

    BigInt& operator+=(const BigInt& v) { return *this = *this + v; }
    BigInt& operator-=(const BigInt& v) { return *this = *this - v; }
    BigInt& operator*=(const BigInt& v) { return *this = *this * v; }
    BigInt& operator/=(const BigInt& v) { return *this = *this / v; }
    BigInt& operator%=(const BigInt& v) { return *this = *this % v; }
};