#include <iostream>
#include <vector>

std::vector<int> Sieve(int n) {
    std::vector<bool> is_prime(n+1, true);
    is_prime[0] = is_prime[1] = false;

    for (int i = 2; i*i <= n; ++i) {
        if (is_prime[i]) {
            for (int j = i*i; j <= n; j += i) {
                is_prime[j] = false;
            }
        }
    }

    std::vector<int> primes;
    for (int i = 2; i <= n; ++i) {
        if (is_prime[i]) primes.emplace_back(i);
    }

    return primes;
}

int main() {
    std::vector<int> primes = Sieve(100000000);
    std::cout << primes.size() << std::endl;
}