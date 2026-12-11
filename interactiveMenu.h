#ifndef INTERACTIVEMENU_H
#define INTERACTIVEMENU_H

#include "fileProcessing.h"
#include "cyphers.h"
#include <iostream>

class interactiveMenu{
private:
    std::string fileNameWrite = "", fileNameRead = "", keyString = ""; //имя файла и ключ
    unsigned short int choice = 0; // выбор юзера в меню


    void userInput (){ // пользовательский ввод данных
        std::cout << "What file needs to be opened?\n";
        getline (std::cin, fileNameRead);
        std::cout << "File name to write to?\n";
        getline (std::cin, fileNameWrite);
        std::cout << "Enter KEY string\n";
        getline (std::cin, keyString);
    }

public:
    bool run (){
        fileProcessing fileOperations;
        Cyphers cypherAlgorythms;

        do{
            std::cout << "Which algorythm? RC4 [1] or XOR[2] or close[0]?\n";
            std::cin >> choice;
            std::cin.ignore(10000, '\n');

            switch (choice){
            case 1:
                userInput ();
                if (fileOperations.readFile(fileNameRead) == false){
                    std::cout << "File doesnt exist! Or reading error has accured!" << std::endl;
                    break;
                }
                if (cypherAlgorythms.rc4 (fileOperations.sendBuffer(), keyString) == false){
                    std::cout << "Key is empty!" << std::endl;
                    break;
                }
                if (fileOperations.writeFile(fileNameWrite) == false){
                    std::cout << "Writting error has accured!" << std::endl;
                    break;
                }
                std::cout << "===Operation is completed!===" << std::endl; break;

            case 2:
                userInput ();
                if (fileOperations.readFile(fileNameRead) == false){
                    std::cout << "File doesnt exist! Or reading error has accured!" << std::endl;
                    break;
                }
                if (cypherAlgorythms.xorEncryptDecrypt (fileOperations.sendBuffer(), keyString) == false){
                    std::cout << "Key is empty!";
                    break;
                }
                if (fileOperations.writeFile(fileNameWrite) == false){
                    std::cout << "Writting error has accured!" << std::endl;
                    break;
                }
                std::cout << "===Operation is completed!===" << std::endl; break;

            case 0: std::cout << "Exit"; return false; break;

            default: std::cout << "Wrong command!" << std::endl; break;
            }
        }
        while (choice); // пока не введен 0 что равно выходу из проги

        return true;
    }
};

#endif // INTERACTIVEMENU_H
