#include <iostream>

long long Aimanter(long long p, long long q) {
    if (q == 0) {
        return p;
    }
    long long a = p < 0 ? -p : p;
    long long r = ((2 * a + q) / (2 * q)) * q;
    return p < 0 ? -r : r;
}

int main() {
    long long pasA = 0;
    long long pasB = 0;
    int n = 0;
    std::cin >> pasA >> pasB >> n;

    int deplaces = 0;
    long long ecart = 0;

    for (int i = 0; i < n; ++i) {
        long long p = 0;
        std::cin >> p;
        long long a = Aimanter(p, pasA);
        long long b = Aimanter(p, pasB);

        std::cout << p << ' ' << a << ' ' << b << '\n';

        if (a != p) {
            ++deplaces;
        }
        ecart += a > p ? a - p : p - a;
    }

    std::cout << "DEPLACES " << deplaces << '\n';
    std::cout << "ECART " << ecart << '\n';
    return 0;
}
