#ifndef CYPHERS_H
#define CYPHERS_H

#include <numeric>
#include <vector>
#include <string>
#include <cstdint>


class Cyphers {

public:
    bool xorEncryptDecrypt (std::vector<std::byte>& buffer, const std::string& key){ //XOR шифрование, енкрип- декрипт = одна функция
        if (key.empty()) //если ключ пустой
            return false;

        for (int i = 0; i < buffer.size(); i++)
            buffer[i] ^= static_cast<std::byte> (key [i % key.length()]);

        return true;
    }

    bool rc4 (std::vector<std::byte>& buffer, const std::string& key){ //xor с перестановкой ключа
        if (key.empty())
            return false;

        uint8_t shiftArray [256]; // массив перестановок
        std::iota(std::begin (shiftArray), std::end (shiftArray), 0); //заполняем массив от 0 до 255
        uint8_t key_byte = 0, j = 0, i = 0;

        for (int idx = 0; idx < 256; idx++){
            j += shiftArray[idx] + static_cast<uint8_t> (key [idx % key.length()]);
            std::swap (shiftArray[idx], shiftArray[j]);//меняю местами
        }

        j = 0;

        for (size_t idx = 0; idx < buffer.size(); idx++){
            i += 1;
            j += shiftArray[i];
            std::swap (shiftArray[i], shiftArray[j]);//меняю местами
            key_byte = shiftArray [(shiftArray [i] + shiftArray [j]) & 0XFF];
            buffer[idx] ^= static_cast<std::byte> (key_byte);
        }

        return true;
    }
};

#endif // CYPHERS_H
