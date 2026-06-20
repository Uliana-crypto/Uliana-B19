#include "DiffieHellmanSimple.h"
#include "Participant.h"
#include "RSA_signature.h"
#include "DH_utils.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

void demonstrateNormalKeyExchange();
void demonstrateMITMAttack();
void demonstrateRSASignature();

void demonstrateNormalKeyExchange() {
    std::cout << "1. Обмен ключами без атаки\n";

    std::cout << "Генерируем параметры протокола\n";
    uint64_t prime = DHUtils::generatePrime();
    uint64_t generator = DHUtils::generatePrimitiveRoot(prime);

    std::cout << "Простое число (p): " << prime << '\n';
    std::cout << "Первообразный корень (g): " << generator << '\n';

    std::cout << "Создание участников:\n";

    NormalParticipant alice("Алиса", prime, generator);
    NormalParticipant bob("Боб", prime, generator);

    alice.printInfo();
    bob.printInfo();

    uint64_t alicePublicKey = alice.sendKey();
    uint64_t bobPublicKey = bob.sendKey();

    std::cout << "\nАлиса отправляет ключ: " << alicePublicKey << '\n';
    std::cout << "\nБоб отправляет ключ: " << bobPublicKey << '\n';

    // Шаг 2: Теперь оба вычисляют секреты (после получения ключей)
    alice.receiveKey(bobPublicKey);
    bob.receiveKey(alicePublicKey);

    // Проверка
    std::cout << "\n=== Результаты обмена ===\n";
    std::cout << "Общий секрет Алисы: " << alice.getSharedSecret() << '\n';
    std::cout << "Общий секрет Боба: " << bob.getSharedSecret() << '\n';

    if (alice.getSharedSecret() == bob.getSharedSecret()) {
        std::cout << "\nАлиса и Боб имеют одинаковый общий секрет\n";
    }
    else {
        std::cout << "\nСекреты не совпадают\n";
    }
}

void demonstrateMITMAttack() {
    std::cout << "\n2. Атака человек посередине (MitM)\n";

    std::cout << "Генерируем параметры протокола\n";
    uint64_t prime = DHUtils::generatePrime();
    uint64_t generator = DHUtils::generatePrimitiveRoot(prime);

    std::cout << "Простое число (p): " << prime << '\n';
    std::cout << "Первообразный корень (g): " << generator << '\n';

    NormalParticipant alice("Алиса", prime, generator);
    NormalParticipant bob("Боб", prime, generator);
    MITMAttacker mallory("Мэллори", prime, generator, &alice, &bob);

    std::cout << "Инициализация участников:\n";

    std::cout << "\n=== Алиса ===\n";
    std::cout << "Приватный ключ: " << alice.getPrivateKey() << '\n';
    std::cout << "Публичный ключ: " << alice.getPublicKey() << '\n';

    std::cout << "\n=== Боб ===\n";
    std::cout << "Приватный ключ: " << bob.getPrivateKey() << '\n';
    std::cout << "Публичный ключ: " << bob.getPublicKey() << '\n';

    std::cout << "\n=== Мэллори ===\n";
    std::cout << "Приватный ключ: " << mallory.getPrivateKey() << '\n';
    std::cout << "Публичный ключ: " << mallory.getPublicKey() << '\n';

    std::cout << "\n=== Моделирование MitM атаки ===\n";
    std::cout << "Сценарий: Алиса и Боб пытаются установить защищенное соединение\n";
    std::cout << "Мэллори находится в середине канала связи и контролирует весь трафик\n";

    // Шаг 1: Алиса отправляет ключ Бобу
    std::cout << "\nШАГ 1: Алиса отправляет свой публичный ключ Бобу\n";
    uint64_t alicePublicKey = alice.sendKey();
    std::cout << "Алиса отправляет ключ: " << alicePublicKey << '\n';

    std::cout << "Мэллори перехватывает ключ Алисы";
    mallory.receiveKey(alicePublicKey);

    std::cout << "Мэллори отправляет Бобу свой ключ (вместо ключа Алисы)\n";
    uint64_t malloryKey = mallory.sendKey();
    bob.receiveKey(malloryKey);

    // Шаг 2: Боб отвечает своим ключом
    std::cout << "\nШАГ 2: Боб отправляет свой публичный ключ Алисе\n";
    uint64_t bobPublicKey = bob.sendKey();
    std::cout << "Боб отправляет ключ: " << bobPublicKey << '\n';

    std::cout << "Мэллори перехватывает ключ Боба\n";
    mallory.receiveKey(bobPublicKey);

    std::cout << "Мэллори отправляет Алисе свой ключ (вместо ключа Боба)\n";
    alice.receiveKey(malloryKey);

    // Результаты атаки
    std::cout << "\n=== Результаты атаки ===\n";
    std::cout << "Алиса вычислила секрет (думая, что с Бобом): " << alice.getSharedSecret() << '\n';
    std::cout << "Боб вычислил секрет (думая, что с Алисой): " << bob.getSharedSecret() << '\n';

    mallory.printSecrets();

    std::cout << "\n=== Анализ ===\n";
    if (alice.getSharedSecret() == bob.getSharedSecret()) {
        std::cout << "Алиса и Боб имеют ОДИНАКОВЫЙ секрет - атака не удалась!\n";
    }
    else {
        std::cout << "Алиса и Боб имеют РАЗНЫЕ секреты!\n";
        std::cout << "Алиса на самом деле разделяет секрет с Мэллори: "
            << mallory.getSecretWithAlice() << '\n';
        std::cout << "Боб на самом деле разделяет секрет с Мэллори: "
            << mallory.getSecretWithBob() << '\n';
    }

    mallory.performAttack();
}

void demonstrateRSASignature() {
    std::cout << "\n3. Демонстрация метода защиты - подпись RSA\n";
    try {
        std::cout << "Генерируем ключи RSA\n";
        RSASignature alice;

        std::cout << "Публичный ключ (n, e): (" << alice.getN() << ", " << alice.getE() << ")\n";
        std::cout << "Приватный ключ (d): " << alice.getD() << "\n\n";

        std::string message = "Привет, Боб";
        std::cout << "Сообщение: " << message << '\n';

        uint64_t signature = alice.signString(message);
        std::cout << "Подпись: " << signature << '\n';

        std::cout << "\nПроверка подписи:\n";
        bool valid = alice.verifyString(message, signature, alice.getN(), alice.getE());

        if (valid) {
            std::cout << "Подпись действительна!\n";
        }
        else {
            std::cout << "Подпись недействительна!\n";
        }

        std::cout << "\nДемонстрация атаки (изменение сообщения):\n";
        std::string fake_message = "Другое сообщение";
        std::cout << "Измененное сообщение: " << fake_message << '\n';

        bool fake_valid = alice.verifyString(fake_message, signature, alice.getN(), alice.getE());

        if (!fake_valid) {
            std::cout << "Подпись недействительна! Сообщение было изменено\n";
        }

        std::cout << "Как работает подпись RSA:\n";
        std::cout << "1. Алиса создает пару ключей:\n";
        std::cout << "   - Публичный ключ (n, e) - знают все\n";
        std::cout << "   - Приватный ключ (n, d) - только у Алисы\n";
        std::cout << "2. Для подписи сообщения M:\n";
        std::cout << "   - Вычисляется хеш H = hash(M)\n";
        std::cout << "   - Подпись S = H^d mod n\n";
        std::cout << "3. Для проверки подписи:\n";
        std::cout << "   - Вычисляется хеш H' = hash(M)\n";
        std::cout << "   - Расшифровывается подпись H'' = S^e mod n\n";
        std::cout << "   - Если H' == H'', подпись верна\n";
        std::cout << "4. Почему это безопасно:\n";
        std::cout << "   - Только Алиса знает d и может создать подпись\n";
        std::cout << "   - Любой может проверить подпись публичным ключом\n";
        std::cout << "   - Изменение сообщения делает подпись недействительной\n";
        std::cout << "   - Алиса не может отказаться от своей подписи\n";

    }
    catch (const std::exception& e) {
        std::cout << "\n Ошибка при демонстрации RSA подписи: " << e.what() << '\n';
    }
}


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");
    demonstrateNormalKeyExchange();
    demonstrateMITMAttack();
    demonstrateRSASignature();
    return 0;
}