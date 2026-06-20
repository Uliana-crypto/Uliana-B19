#include "RSA_signature.h"
#include "DH_utils.h"

// Нахождение модульного обратного элемента 
uint64_t RSASignature::modInverse(uint64_t a, uint64_t m) {
    int64_t x{};
    int64_t y{};
    uint64_t g = extendedGCD(a, m, x, y);
    if (g != 1) {
        throw std::runtime_error("Модульный обратный элемент не существует");
    }
    return (x % m + m) % m;
}

// Реализация расширенного алгоритма Евклида
uint64_t RSASignature::extendedGCD(uint64_t a, uint64_t b, int64_t& x, int64_t& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }

    int64_t x1{};
    int64_t y1{};
    uint64_t gcd_val = extendedGCD(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return gcd_val;
}

RSASignature::RSASignature() {
    static std::random_device rd;
    static std::mt19937_64 gen(rd());

    // Генерируем простые числа
    p = DHUtils::generatePrime();
    do {
        q = DHUtils::generatePrime();
    } while (p == q);

    n = p * q;
    phi = (p - 1) * (q - 1);

    // Ищем подходящее e
    e = 65537; 
    uint64_t candidate_e = e;
    while (DHUtils::gcd(candidate_e, phi) != 1) {
        candidate_e += 2; // Следующее нечетное число
        if (candidate_e >= phi) {
            throw std::runtime_error("Не найдено подходящее e");
        }
    }
    e = candidate_e;

    d = modInverse(e, phi);
}

// Подписание сообщения (используем modPow из DH_utils)
uint64_t RSASignature::sign(uint64_t message) const {
    // Приводим сообщение к размеру модуля
    message = message % n;
    return DHUtils::modPow(message, d, n);
}

// Проверка подписи (используем modPow из DH_utils)
bool RSASignature::verify(uint64_t message, uint64_t signature, uint64_t public_n, uint64_t public_e) const {
    // Приводим сообщение к размеру модуля
    message = message % public_n;
    uint64_t decrypted = DHUtils::modPow(signature, public_e, public_n);
    return decrypted == message;
}

// Подписание строки
uint64_t RSASignature::signString(const std::string& message) const {
    uint64_t hash = hashString(message) % n;
    return sign(hash);
}

// Проверка подписи строки
bool RSASignature::verifyString(const std::string& message, uint64_t signature, uint64_t public_n, uint64_t public_e) const {
    uint64_t hash = hashString(message) % public_n;
    return verify(hash, signature, public_n, public_e);
}

void RSASignature::printKeys(const std::string& owner) const {
    std::cout << "\n=== Ключи RSA для " << owner << " ===\n";
    std::cout << "Простое число p: " << p << '\n';
    std::cout << "Простое число q: " << q << '\n';
    std::cout << "Модуль n = p * q: " << n << '\n';
    std::cout << "Функция Эйлера ?(n): " << phi << '\n'; 
    std::cout << "Открытая экспонента e: " << e << '\n';
    std::cout << "Закрытая экспонента d: " << d << '\n';
    std::cout << "Публичный ключ (n, e): (" << n << ", " << e << ")\n";
    std::cout << "Приватный ключ (n, d): (" << n << ", " << d << ")\n";
}

uint64_t RSASignature::hashString(const std::string& message){
    std::hash<std::string> hasher;
    return hasher(message); //std::hash не криптографическая хэш-функция! Для реальной безопасности нужен SHA-256 или аналогичный

}