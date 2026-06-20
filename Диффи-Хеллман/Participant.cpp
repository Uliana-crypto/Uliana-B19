#include "Participant.h"
#include "DH_utils.h"
#include "DiffieHellmanSimple.h"
#include <iostream>

Participant::Participant(const std::string& n, uint64_t p, uint64_t g) : name(n) {
    dh = new DiffieHellman(p, g);
}

Participant::~Participant() {
    delete dh;
}

void Participant::printInfo() const {
    dh->printInfo(name);
}

NormalParticipant::NormalParticipant(const std::string& n, uint64_t p, uint64_t g)
    : Participant(n, p, g) {}

uint64_t NormalParticipant::sendKey() {
    return dh->getPublicKey();
}

void NormalParticipant::receiveKey(uint64_t key) {
    dh->computeSharedSecret(key);
    std::cout << name << " получил публичный ключ и вычислил секрет: " << dh->getSharedSecret() << '\n';
}

MITMAttacker::MITMAttacker(const std::string& n, uint64_t p, uint64_t g, NormalParticipant* a, NormalParticipant* b)
    : Participant(n, p, g), alice(a), bob(b) {
    secret_with_alice = 0;
    secret_with_bob = 0;
    alice_secret_computed = false;
    bob_secret_computed = false;
}

MITMAttacker::~MITMAttacker() {}

uint64_t MITMAttacker::sendKey() {
    std::cout << name << " отправляет поддельный ключ: " << dh->getPublicKey() << '\n';
    return dh->getPublicKey();
}

void MITMAttacker::receiveKey(uint64_t key) {
    std::cout << key << '\n';
    uint64_t computed_secret = DHUtils::modPow(key, dh->getPrivateKey(), dh->getPrime());
    
    // Определяем, от кого ключ
    if (key == alice->getPublicKey()) {
        secret_with_alice = computed_secret;
        alice_secret_computed = true;
        std::cout << name << " вычислил общий секрет с Алисой: " << secret_with_alice << '\n';
        
        // Проверка: секрет должен совпадать с тем, что вычислила Алиса
        uint64_t alice_should_have = DHUtils::modPow(dh->getPublicKey(), alice->getPrivateKey(), dh->getPrime());
        std::cout << "Алиса должна вычислить: " << alice_should_have << '\n';
    }
    else if (key == bob->getPublicKey()) {
        secret_with_bob = computed_secret;
        bob_secret_computed = true;
        std::cout << name << " вычислил общий секрет с Бобом: " << secret_with_bob << '\n';
        
        // Проверка: секрет должен совпадать с тем, что вычислил Боб
        uint64_t bob_should_have = DHUtils::modPow(dh->getPublicKey(), bob->getPrivateKey(), dh->getPrime());
        std::cout << "Боб должен вычислить: " << bob_should_have << '\n';
    }
    else {
        std::cout << name << " получил неизвестный ключ. Значение: " << key << '\n';
    }
}

void MITMAttacker::printSecrets() const {
    std::cout << "\n=== Секреты Мэллори ===\n";
    if (alice_secret_computed) {
        std::cout << "Секрет с Алисой: " << secret_with_alice << '\n';
    }
    else {
        std::cout << "Секрет с Алисой: еще не вычислен\n";
    }

    if (bob_secret_computed) {
        std::cout << "Секрет с Бобом: " << secret_with_bob << '\n';
    }
    else {
        std::cout << "Секрет с Бобом: еще не вычислен\n";
    }
}

void MITMAttacker::performAttack() {
    std::cout << "\n" << name << " выполняет MitM атаку:\n";
    std::cout << "1. Перехватывает ключ Алисы и подменяет своим\n";
    std::cout << "2. Перехватывает ключ Боба и подменяет своим\n";
    std::cout << "3. Устанавливает два отдельных соединения:\n";

    if (alice_secret_computed && bob_secret_computed) {
        std::cout << "   - С Алисой (секрет: " << secret_with_alice << ")\n";
        std::cout << "   - С Бобом (секрет: " << secret_with_bob << ")\n";
        std::cout << "4. Теперь Мэллори может:\n";
        std::cout << "   - Расшифровывать сообщения от Алисы ключом " << secret_with_alice << "\n";
        std::cout << "   - Расшифровывать сообщения от Боба ключом " << secret_with_bob << "\n";
        std::cout << "   - Изменять сообщения перед пересылкой\n";
        std::cout << "   - Перешифровывать измененные сообщения другим ключом\n";
    }
    else {
        std::cout << "   Секреты еще не полностью установлены\n";
    }
}