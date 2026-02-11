#include <iostream>
#include <string>
#include <stdexcept>
#include <cctype>
#include <cmath>
#include <vector>
#include <variant>
#include <sstream>
#include <algorithm>
#include <cstdint>

// ==================== BigInt ====================

class BigInt {
    static constexpr uint64_t BASE = 1000000000ULL;
    static constexpr int BDIG = 9;
    std::vector<uint32_t> d; // base 10^9, LSB first
    bool neg = false;

    void trim() {
        while (d.size() > 1 && d.back() == 0) d.pop_back();
        if (d.size() == 1 && d[0] == 0) neg = false;
    }

public:
    BigInt() : d{0} {}
    BigInt(long long v) {
        if (v < 0) { neg = true; v = -v; }
        do { d.push_back(v % BASE); v /= BASE; } while (v > 0);
    }

    static BigInt fromStr(const std::string& s) {
        BigInt r; r.d.clear();
        for (int i = s.size(); i > 0; i -= BDIG) {
            int b = std::max(0, i - BDIG);
            r.d.push_back(std::stoul(s.substr(b, i - b)));
        }
        r.trim(); return r;
    }

    bool isZero() const { return d.size() == 1 && d[0] == 0; }
    bool isNeg() const { return neg; }

    BigInt operator-() const {
        BigInt r = *this;
        if (!r.isZero()) r.neg = !r.neg;
        return r;
    }

    int cmpAbs(const BigInt& o) const {
        if (d.size() != o.d.size()) return d.size() < o.d.size() ? -1 : 1;
        for (int i = d.size() - 1; i >= 0; --i)
            if (d[i] != o.d[i]) return d[i] < o.d[i] ? -1 : 1;
        return 0;
    }

    BigInt addAbs(const BigInt& o) const {
        BigInt r; size_t n = std::max(d.size(), o.d.size());
        r.d.resize(n + 1, 0); uint64_t c = 0;
        for (size_t i = 0; i <= n; ++i) {
            uint64_t s = c + (i < d.size() ? d[i] : 0) + (i < o.d.size() ? o.d[i] : 0);
            r.d[i] = s % BASE; c = s / BASE;
        }
        r.trim(); return r;
    }

    BigInt subAbs(const BigInt& o) const { // |this| >= |o|
        BigInt r; r.d.resize(d.size(), 0); int64_t borrow = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            int64_t diff = (int64_t)d[i] - borrow - (i < o.d.size() ? o.d[i] : 0);
            if (diff < 0) { diff += BASE; borrow = 1; } else borrow = 0;
            r.d[i] = diff;
        }
        r.trim(); return r;
    }

    BigInt operator+(const BigInt& o) const {
        if (neg == o.neg) { BigInt r = addAbs(o); r.neg = neg; r.trim(); return r; }
        int c = cmpAbs(o);
        if (c == 0) return BigInt(0);
        if (c > 0) { BigInt r = subAbs(o); r.neg = neg; return r; }
        BigInt r = o.subAbs(*this); r.neg = o.neg; return r;
    }

    BigInt operator-(const BigInt& o) const { return *this + (-o); }

    BigInt operator*(const BigInt& o) const {
        BigInt r; r.d.assign(d.size() + o.d.size(), 0);
        for (size_t i = 0; i < d.size(); ++i) {
            uint64_t c = 0;
            for (size_t j = 0; j < o.d.size(); ++j) {
                uint64_t p = (uint64_t)d[i] * o.d[j] + r.d[i + j] + c;
                r.d[i + j] = p % BASE; c = p / BASE;
            }
            r.d[i + o.d.size()] += c;
        }
        r.neg = neg != o.neg; r.trim(); return r;
    }

    BigInt mulScalar(uint32_t s) const {
        BigInt r; r.d.resize(d.size() + 1, 0); r.neg = neg;
        uint64_t c = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            uint64_t p = (uint64_t)d[i] * s + c;
            r.d[i] = p % BASE; c = p / BASE;
        }
        r.d[d.size()] = c; r.trim(); return r;
    }

    BigInt divmod(const BigInt& den, BigInt* rem) const {
        if (den.isZero()) throw std::runtime_error("division by zero");
        int c = cmpAbs(den);
        if (c < 0) { if (rem) *rem = *this; return BigInt(0); }
        if (c == 0) { if (rem) *rem = BigInt(0); return BigInt(neg != den.neg ? -1 : 1); }
        BigInt absDen = den; absDen.neg = false;
        BigInt cur(0), quot; quot.d.assign(d.size(), 0);
        for (int i = (int)d.size() - 1; i >= 0; --i) {
            cur.d.insert(cur.d.begin(), d[i]); cur.trim();
            uint32_t lo = 0, hi = (uint32_t)(BASE - 1);
            while (lo < hi) {
                uint32_t mid = lo + (hi - lo + 1) / 2;
                if (absDen.mulScalar(mid).cmpAbs(cur) <= 0) lo = mid; else hi = mid - 1;
            }
            quot.d[i] = lo;
            if (lo > 0) cur = cur - absDen.mulScalar(lo);
        }
        quot.neg = neg != den.neg; quot.trim();
        if (rem) { *rem = cur; rem->neg = neg && !cur.isZero(); }
        return quot;
    }

    BigInt operator/(const BigInt& o) const { return divmod(o, nullptr); }
    BigInt operator%(const BigInt& o) const { BigInt r; divmod(o, &r); return r; }

    double toDouble() const {
        double r = 0, b = 1;
        for (auto x : d) { r += x * b; b *= BASE; }
        return neg ? -r : r;
    }

    bool fitsLL() const {
        return cmpAbs(BigInt(std::numeric_limits<long long>::max())) <= 0;
    }

    long long toLL() const {
        uint64_t v = 0, b = 1;
        for (size_t i = 0; i < d.size(); ++i) { v += (uint64_t)d[i] * b; b *= BASE; }
        return neg ? -(long long)v : (long long)v;
    }

    std::string str() const {
        std::string r;
        if (neg) r += '-';
        r += std::to_string(d.back());
        for (int i = (int)d.size() - 2; i >= 0; --i) {
            std::string p = std::to_string(d[i]);
            r += std::string(BDIG - p.size(), '0') + p;
        }
        return r;
    }
};

// ==================== Value ====================

class Value {
    std::variant<BigInt, double> v;

public:
    Value(BigInt i) : v(std::move(i)) {}
    Value(double d) : v(d) {}
    Value(long long i) : v(BigInt(i)) {}

    bool isInt() const { return std::holds_alternative<BigInt>(v); }
    const BigInt& asInt() const { return std::get<BigInt>(v); }
    double asDbl() const { return isInt() ? asInt().toDouble() : std::get<double>(v); }

    Value operator-() const {
        if (isInt()) return -asInt();
        return -std::get<double>(v);
    }
    Value operator+(const Value& o) const {
        if (isInt() && o.isInt()) return asInt() + o.asInt();
        return asDbl() + o.asDbl();
    }
    Value operator-(const Value& o) const {
        if (isInt() && o.isInt()) return asInt() - o.asInt();
        return asDbl() - o.asDbl();
    }
    Value operator*(const Value& o) const {
        if (isInt() && o.isInt()) return asInt() * o.asInt();
        return asDbl() * o.asDbl();
    }
    Value div(const Value& o) const {
        if (isInt() && o.isInt()) {
            if (o.asInt().isZero()) throw std::runtime_error("division by zero");
            BigInt rem; auto q = asInt().divmod(o.asInt(), &rem);
            if (rem.isZero()) return q;
            double dd = asDbl(), od = o.asDbl();
            if (std::isfinite(dd) && std::isfinite(od)) return dd / od;
            return q; // integer division for very large numbers
        }
        double d = o.asDbl();
        if (d == 0) throw std::runtime_error("division by zero");
        return asDbl() / d;
    }
    Value mod(const Value& o) const {
        if (isInt() && o.isInt()) {
            if (o.asInt().isZero()) throw std::runtime_error("division by zero");
            return asInt() % o.asInt();
        }
        throw std::runtime_error("modulo requires integers");
    }
    Value power(const Value& e) const {
        if (isInt() && e.isInt() && !e.asInt().isNeg()) {
            if (!e.asInt().fitsLL()) throw std::runtime_error("exponent too large");
            long long exp = e.asInt().toLL();
            BigInt base = asInt(), result(1);
            while (exp > 0) {
                if (exp & 1) result = result * base;
                base = base * base;
                exp >>= 1;
            }
            return result;
        }
        return std::pow(asDbl(), e.asDbl());
    }
    Value factorial() const {
        if (!isInt() || asInt().isNeg())
            throw std::runtime_error("factorial requires a non-negative integer");
        if (!asInt().fitsLL())
            throw std::runtime_error("factorial argument too large");
        long long n = asInt().toLL();
        BigInt r(1);
        for (long long i = 2; i <= n; ++i)
            r = r * BigInt(i);
        return r;
    }
    Value inc() const { return isInt() ? Value(asInt() + BigInt(1)) : Value(asDbl() + 1); }
    Value dec() const { return isInt() ? Value(asInt() - BigInt(1)) : Value(asDbl() - 1); }

    std::string str() const {
        if (isInt()) return asInt().str();
        double d = std::get<double>(v);
        if (std::abs(d) < 1e18 && d == std::floor(d))
            return std::to_string((long long)d);
        std::ostringstream os; os << d; return os.str();
    }
};

// ==================== Parser ====================

class Parser {
    const std::string expr;
    size_t pos = 0;

    void skipSpaces() {
        while (pos < expr.size() && expr[pos] == ' ') ++pos;
    }

    Value callFunc(const std::string& name, const Value& arg) {
        if (name == "abs") {
            if (arg.isInt()) return arg.asInt().isNeg() ? -arg : arg;
            return Value(std::abs(arg.asDbl()));
        }
        double a = arg.asDbl();
        if (!std::isfinite(a))
            throw std::runtime_error("argument too large for " + name);
        if (name == "sqrt") {
            if (a < 0) throw std::runtime_error("sqrt of negative number");
            return Value(std::sqrt(a));
        }
        if (name == "sin")  return Value(std::sin(a));
        if (name == "cos")  return Value(std::cos(a));
        if (name == "tan")  return Value(std::tan(a));
        if (name == "log")  return Value(std::log(a));
        if (name == "exp")  return Value(std::exp(a));
        throw std::runtime_error("unknown function: " + name);
    }

    Value number() {
        skipSpaces();
        if (pos >= expr.size())
            throw std::runtime_error("unexpected end of expression");

        bool negative = false;
        if (expr[pos] == '-') {
            negative = true; ++pos; skipSpaces();
        }

        Value result(0LL);

        if (std::isalpha(expr[pos])) {
            size_t start = pos;
            while (pos < expr.size() && std::isalpha(expr[pos])) ++pos;
            std::string name = expr.substr(start, pos - start);
            skipSpaces();

            if (name == "pi")        result = Value(M_PI);
            else if (name == "e")    result = Value(M_E);
            else {
                if (pos >= expr.size() || expr[pos] != '(')
                    throw std::runtime_error("unknown identifier: " + name);
                ++pos;
                Value arg = addSub();
                skipSpaces();
                if (pos >= expr.size() || expr[pos] != ')')
                    throw std::runtime_error("missing closing parenthesis for " + name);
                ++pos;
                result = callFunc(name, arg);
            }
        } else if (expr[pos] == '(') {
            ++pos;
            result = addSub();
            skipSpaces();
            if (pos >= expr.size() || expr[pos] != ')')
                throw std::runtime_error("missing closing parenthesis");
            ++pos;
        } else if (std::isdigit(expr[pos]) || expr[pos] == '.') {
            size_t start = pos;
            bool hasDot = false;
            while (pos < expr.size() && (std::isdigit(expr[pos]) || expr[pos] == '.')) {
                if (expr[pos] == '.') hasDot = true;
                ++pos;
            }
            std::string tok = expr.substr(start, pos - start);
            if (hasDot) result = Value(std::stod(tok));
            else        result = Value(BigInt::fromStr(tok));
        } else {
            throw std::runtime_error(std::string("unexpected character: ") + expr[pos]);
        }

        return negative ? -result : result;
    }

    Value postfix() {
        Value val = number();
        skipSpaces();
        while (pos < expr.size()) {
            if (expr[pos] == '!') {
                ++pos; val = val.factorial();
            } else if (pos + 1 < expr.size() && expr[pos] == '+' && expr[pos + 1] == '+') {
                pos += 2; val = val.inc();
            } else if (pos + 1 < expr.size() && expr[pos] == '-' && expr[pos + 1] == '-') {
                pos += 2; val = val.dec();
            } else break;
            skipSpaces();
        }
        return val;
    }

    Value power() {
        Value base = postfix();
        skipSpaces();
        if (pos + 1 < expr.size() && expr[pos] == '*' && expr[pos + 1] == '*') {
            pos += 2;
            return base.power(power());
        }
        return base;
    }

    Value mulDiv() {
        Value left = power();
        while (true) {
            skipSpaces();
            if (pos >= expr.size()) break;
            char op = expr[pos];
            if (op == '*' && pos + 1 < expr.size() && expr[pos + 1] == '*') break;
            if (op != '*' && op != '/' && op != '%') break;
            ++pos;
            Value right = power();
            if (op == '*')      left = left * right;
            else if (op == '/') left = left.div(right);
            else                left = left.mod(right);
        }
        return left;
    }

    Value addSub() {
        Value left = mulDiv();
        while (true) {
            skipSpaces();
            if (pos >= expr.size()) break;
            char op = expr[pos];
            if (op != '+' && op != '-') break;
            ++pos;
            Value right = mulDiv();
            if (op == '+') left = left + right;
            else           left = left - right;
        }
        return left;
    }

public:
    Parser(const std::string& expression) : expr(expression) {}

    Value parse() {
        Value result = addSub();
        skipSpaces();
        if (pos < expr.size())
            throw std::runtime_error(std::string("unexpected character: ") + expr[pos]);
        return result;
    }
};

// ==================== main ====================

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " \"expression\"" << std::endl;
        std::cerr << "Example: " << argv[0] << " \"2 + 3 * (4 - 1)\"" << std::endl;
        return 1;
    }

    try {
        std::cout << Parser(argv[1]).parse().str() << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
