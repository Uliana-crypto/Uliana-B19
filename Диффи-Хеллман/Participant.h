#ifndef PARTICIPANT_H
#define PARTICIPANT_H

#include <string>
#include "DiffieHellmanSimple.h"

class Participant {
protected:
    std::string name;
    DiffieHellman* dh;

public:
    Participant(const std::string& n, uint64_t p, uint64_t g);
    virtual ~Participant();

    virtual uint64_t sendKey() = 0;
    virtual void receiveKey(uint64_t key) = 0;

    uint64_t getPrivateKey() const { return dh->getPrivateKey(); }
    uint64_t getPublicKey() const { return dh->getPublicKey(); }
    uint64_t getSharedSecret() const { return dh->getSharedSecret(); }

    void printInfo() const;
};

class NormalParticipant : public Participant {
public:
    NormalParticipant(const std::string&, uint64_t, uint64_t);
    uint64_t sendKey() override;
    void receiveKey(uint64_t) override;
};

class MITMAttacker : public Participant {
private:
    NormalParticipant* alice;
    NormalParticipant* bob;

    // Два отдельных секрета для атакующего
    uint64_t secret_with_alice;
    uint64_t secret_with_bob;
    bool alice_secret_computed;
    bool bob_secret_computed;

public:
    MITMAttacker(const std::string& n, uint64_t p, uint64_t g,
        NormalParticipant* a, NormalParticipant* b);
    ~MITMAttacker();

    uint64_t sendKey() override;
    void receiveKey(uint64_t key) override;
    void performAttack();

    // Геттеры для секретов
    uint64_t getSecretWithAlice() const { return secret_with_alice; }
    uint64_t getSecretWithBob() const { return secret_with_bob; }

    void printSecrets() const;
};

#endif