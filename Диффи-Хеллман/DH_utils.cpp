#include "DH_utils.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <random>
#include <vector>
#include <algorithm>

//5^1 mod 7 = 5
//5 ^ 2 mod 7 = 4
//5 ^ 4 mod 7 = 2
//5 ^ 8 mod 7 = 4
//5 ^ 13 = 5 ^ 8 * 5 ^ 4 * 5 ^ 1 = 4 * 2 * 5 = 40 mod 7 = 5
uint64_t DHUtils::modPow(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1; //Начальное значение результата. Любое число в степени 0 равно 1
    base = base % mod;

    while (exp > 0) {
        if (exp & 1) {
            // Безопасное умножение с проверкой переполнения
            result = mulmod(result, base, mod);
        }
        base = mulmod(base, base, mod);
        exp >>= 1;
    }
    return result;
}

// Отдельная функция для безопасного умножения по модулю
uint64_t DHUtils::mulmod(uint64_t a, uint64_t b, uint64_t mod) {

    uint64_t result{0};
    a = a % mod;

    while (b > 0) {
        if (b & 1) {
            // result = (result + a) % mod
            if (result > mod - a) {
                result -= mod - a;
            }
            else {
                result += a;
            }
        }
        // a = (a * 2) % mod
        if (a > mod - a) {
            a = a - (mod - a);
        }
        else {
            a = a + a;
        }
        b >>= 1;
    }
    return result;
}

bool DHUtils::isPrime(uint64_t n) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;

    uint64_t smallPrimes[] = { 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37 };
    for (uint64_t p : smallPrimes) {
        if (p >= n) break;
        if (n % p == 0) return false;
    }

    uint64_t d = n - 1;
    int r = 0;
    while (d % 2 == 0) {
        d /= 2;
        r++;
    }

    for (int i = 0; i < 10; i++) {
        uint64_t a = 2 + (rand() % (n - 3));

        uint64_t x = modPow(a, d, n);

        if (x == 1 || x == n - 1) continue;

        bool composite = true;
        for (int j = 0; j < r - 1; j++) {
            x = (x * x) % n;
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

uint64_t DHUtils::randomInRange(uint64_t min, uint64_t max) {
    static bool initialized = false;
    if (!initialized) {
        srand(time(nullptr));
        initialized = true;
    }
    return min + (rand() % (max - min + 1));
}

uint64_t DHUtils::generatePrime() {
    static const uint64_t primes[] = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97,
        101, 103, 107, 109, 113, 127, 131, 137, 139, 149, 151, 157, 163, 167, 173, 179, 181, 191, 193, 197, 199,
        211, 223, 227, 229, 233, 239, 241, 251, 257, 263, 269, 271, 277, 281, 283, 293,
        307, 311, 313, 317, 331, 337, 347, 349, 353, 359, 367, 373, 379, 383, 389, 397,
        401, 409, 419, 421, 431, 433, 439, 443, 449, 457, 461, 463, 467, 479, 487, 491, 499,
        503, 509, 521, 523, 541, 547, 557, 563, 569, 571, 577, 587, 593, 599,
        601, 607, 613, 617, 619, 631, 641, 643, 647, 653, 659, 661, 673, 677, 683, 691,
        701, 709, 719, 727, 733, 739, 743, 751, 757, 761, 769, 773, 787, 797,
        809, 811, 821, 823, 827, 829, 839, 853, 857, 859, 863, 877, 881, 883, 887,
        907, 911, 919, 929, 937, 941, 947, 953, 967, 971, 977, 983, 991, 997
    };

    // Инициализация случайного генератора
    static bool initialized = false;
    static std::mt19937_64 gen;//64-битный генератор Mersenne Twister — один из лучших генераторов псевдослучайных чисел

    if (!initialized) {
        // Используем несколько источников энтропии
        std::random_device rd;
        unsigned int seed = rd();
        seed ^= static_cast<unsigned int>(time(nullptr));
        seed ^= static_cast<unsigned int>(clock());
        gen.seed(seed);
        initialized = true;
    }

    // Выбираем случайное простое число из списка
    std::uniform_int_distribution<size_t> dist(0, sizeof(primes) / sizeof(primes[0]) - 1);

    return primes[dist(gen)];
}

std::vector<uint64_t> DHUtils::getPrimeFactors(uint64_t n) {
    std::vector<uint64_t> factors;

    // Проверяем делимость на 2
    while (n % 2 == 0) {
        if (std::find(factors.begin(), factors.end(), 2) == factors.end()) {
            factors.push_back(2);
        }
        n /= 2;
    }

    // Проверяем нечетные делители
    for (uint64_t i = 3; i * i <= n; i += 2) {
        while (n % i == 0) {
            if (std::find(factors.begin(), factors.end(), i) == factors.end()) {
                factors.push_back(i);
            }
            n /= i;
        }
    }

    // Если осталось простое число больше 2
    if (n > 2) {
        factors.push_back(n);
    }

    return factors;
}

uint64_t DHUtils::gcd(uint64_t a, uint64_t b) {
    while (b != 0) {
        uint64_t temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Проверка, является ли g первообразным корнем по модулю p
bool DHUtils::isPrimitiveRoot(uint64_t g, uint64_t p) {
    // Проверяем базовые условия
    if (g == 0 || g == 1 || g >= p) {
        return false;
    }

    uint64_t gcdValue = gcd(g, p);
    if (gcdValue != 1) {
        std::cout << "g и p не взаимно просты (НОД = " << gcdValue << ")" << '\n';
        return false;
    }

    // Получаем простые множители p-1
    uint64_t phi = p - 1;
    auto factors = getPrimeFactors(phi);

    // Проверяем условие первообразного корня
    // Для каждого простого делителя q числа (p-1):
    // g^((p-1)/q) mod p != 1
    for (uint64_t q : factors) {
        uint64_t exponent = phi / q;
        if (modPow(g, exponent, p) == 1) {
            return false;
        }
    }

    return true;
}

// Поиск первообразного корня для заданного p
uint64_t DHUtils::findPrimitiveRoot(uint64_t p) {
    // Для простых чисел первообразные корни существуют
    // Проверяем кандидаты, начиная с 2
    for (uint64_t g = 2; g < p; g++) {
        if (isPrimitiveRoot(g, p)) {
            return g;
        }
    }

    // Если не нашли, возвращаем 2 (часто работает для больших простых)
    return 2;
}

// Генерация первообразного корня
uint64_t DHUtils::generatePrimitiveRoot(uint64_t p) {
    // Быстрая проверка для небольших простых чисел
    if (p < 10) {
        // Таблица первообразных корней для малых простых
        switch (p) {
        case 2: return 1;
        case 3: return 2;
        case 5: return 2;
        case 7: return 3;
        case 11: return 2;
        case 13: return 2;
        case 17: return 3;
        case 19: return 2;
        default: break;
        }
    }

    // Для больших простых чисел
    std::random_device rd;//класс в C++, который обращается к аппаратному генератору случайных чисел вашего компьютера.
    std::mt19937_64 gen(rd());//Создание генератора псевдослучайных чисел Mersenne Twister 64-битной версии.
    std::uniform_int_distribution<uint64_t> dis(2, p - 1);// Создание распределения — объекта, который преобразует случайные биты в числа нужного диапазона.

    // Пробуем случайные кандидаты
    for (int attempt = 0; attempt < 100; attempt++) {
        uint64_t candidate = dis(gen);
        if (isPrimitiveRoot(candidate, p)) {
            return candidate;
        }
    }

    // Если не нашли случайно, ищем детерминистически
    return findPrimitiveRoot(p);
}