#ifndef CYPHERS_H
#define CYPHERS_H

#include <vector>
#include <string>


class Cyphers {

public:
    bool xorEncryptDecrypt (std::vector<std::byte>& buffer, const std::string& key); //XOR шифрование, енкрип- декрипт = одна функция

    bool rc4EncryptDecrypt (std::vector<std::byte>& buffer, const std::string& key); //xor с перестановкой ключа
};

#endif // CYPHERS_H
