#define _CRT_SECURE_NO_WARNINGS
#ifndef DiffieHellmanSimple_H
#define DiffieHellmanSimple_H

#include <iostream>
#include <cstdint>
#include <string>
#include <windows.h>


class DiffieHellman {
private:
    uint64_t p;
    uint64_t g;
    uint64_t private_key;
    uint64_t public_key;
    uint64_t shared_secret;

public:
    DiffieHellman(uint64_t prime, uint64_t generator);

    // Геттеры
    uint64_t getPrivateKey() const { return private_key; }
    uint64_t getPublicKey() const { return public_key; }
    uint64_t getSharedSecret() const { return shared_secret; }
    uint64_t getPrime() const { return p; } 
    uint64_t getGenerator() const { return g; }

    void computeSharedSecret(uint64_t other_public_key);
    void printInfo(const std::string& name) const;
};

#endif