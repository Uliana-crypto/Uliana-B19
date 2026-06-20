#include "DiffieHellmanSimple.h"
#include "DH_utils.h"
#include <iostream>
#include <random>
#include <chrono>

DiffieHellman::DiffieHellman(uint64_t prime, uint64_t generator) {
    p = prime;
    g = generator;
    shared_secret = 0; 

    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::uniform_int_distribution<uint64_t> dis(2, p - 2);
    private_key = dis(gen);
    public_key = DHUtils::modPow(g, private_key, p);
}

void DiffieHellman::computeSharedSecret(uint64_t other_public_key) {
    shared_secret = DHUtils::modPow(other_public_key, private_key, p);
}

void DiffieHellman::printInfo(const std::string& name) const {
    std::cout << "\n=== " << name << " ===\n";
    std::cout << "Приватный ключ: " << private_key << '\n';
    std::cout << "Публичный ключ: " << public_key << '\n';
}