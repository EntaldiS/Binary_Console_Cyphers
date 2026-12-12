#include "interactiveMenu.h"
#include "fileProcessing.h"
#include "cyphers.h"
#include <iostream>

void interactiveMenu:: userFileNameInput (){ // пользовательский ввод данных
    std::cin.ignore(10000, '\n');
    std::cout << "What file needs to be opened?\n";
    getline (std::cin, fileNameRead);
    std::cout << "File name to write to?\n";
    getline (std::cin, fileNameWrite);
    std::cout << "Enter KEY string\n";
    getline (std::cin, keyString);
}

void interactiveMenu::userChoiceInput (){
    std::cout << "Which algorythm? RC4 [1] or XOR[2] or close[0]?\n";
    std::cin >> choice;

    while (std::cin.fail()){ //валидация ввода команды меню
        std::cout << "Wrong input! Try harder!\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cin >> choice;
    }
}

bool interactiveMenu:: run (){
    fileProcessing fileOperations;
    Cyphers cypherAlgorythms;

    do{
        userChoiceInput (); //ввод выбора алгоритма, либо выход из программы

        switch (choice){
        case 1:
            userFileNameInput (); //ввод путей к файлам и ключа

            if (fileOperations.readFile(fileNameRead) == false){
                std::cout << "File doesnt exist! Or reading error has accured!" << std::endl;
                break;
            }

            if (cypherAlgorythms.rc4EncryptDecrypt (fileOperations.sendBuffer(), keyString) == false){
                std::cout << "Key is empty!" << std::endl;
                break;
            }
            if (fileOperations.writeFile(fileNameWrite) == false){
                std::cout << "Writting error has accured!" << std::endl;
                break;
            }
            std::cout << "===Operation is completed!===" << std::endl; break;

        case 2:
            userFileNameInput (); //ввод путей к файлам и ключа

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
