#ifndef RSA_SIGNATURE_H
#define RSA_SIGNATURE_H

#include <string>
#include "DH_utils.h"
#include <iostream>
#include <random>
#include <ctime>
#include <string>
#include <stdexcept>
#include <cstdint>

class RSASignature {
private:
    uint64_t n;           // модуль (n = p * q)
    uint64_t e;           // открытая экспонента (для шифрования/проверки)
    uint64_t d;           // закрытая экспонента (для подписи)
    uint64_t p;           // простое число p
    uint64_t q;           // простое число q
    uint64_t phi;         // функция Эйлера ?(n) = (p-1)*(q-1)

    static uint64_t modInverse(uint64_t a, uint64_t m);
    static uint64_t extendedGCD(uint64_t a, uint64_t b, int64_t& x, int64_t& y);

public:
    // Конструктор: генерирует ключи RSA
    RSASignature();

    // Геттеры для публичного ключа
    uint64_t getN() const { return n; }
    uint64_t getE() const { return e; }
    uint64_t getD() const { return d; }

    // Подписание сообщения (возвращает подпись)
    uint64_t sign(uint64_t) const;

    // Проверка подписи
    bool verify(uint64_t, uint64_t, uint64_t, uint64_t) const;

    // Для демонстрации: подпись строки (хеширование)
    uint64_t signString(const std::string&) const;
    bool verifyString(const std::string&, uint64_t, uint64_t, uint64_t) const;

    // Хеш-функция для строк (простая, для демонстрации)
    static uint64_t hashString(const std::string&);

    // Вывод информации о ключах
    void printKeys(const std::string&) const;
};

#endif 