#include "main_func.h"
#include <iostream>
#include <string>

using namespace std;

void showMainMenu() {
    cout << "\n=== СИСТЕМА УПРАВЛЕНИЯ СТРУКТУРАМИ ДАННЫХ ===" << endl;
    cout << "1. Хеш-таблицы (интерактивное меню)" << endl;
    cout << "2. Выполнить команду" << endl;
    cout << "3. Помощь" << endl;
    cout << "4. Выход" << endl;
    cout << "Выберите опцию: ";
}

int main(int argc, char* argv[]) {
    atexit(cleanup);
    
    // Режим командной строки
    if (argc > 1) {
        string filename;
        string query;
        
        for (int i = 1; i < argc; i++) {
            string arg = argv[i];
            if (arg == "--file" && i + 1 < argc) {
                filename = argv[++i];
            }
            else if (arg == "--query" && i + 1 < argc) {
                query = argv[++i];
            }
            else if (arg == "--help" || arg == "-h") {
                printHelp();
                return 0;
            }
            else {
                cerr << "ОШИБКА: Неизвестный аргумент: " << arg << endl;
                cerr << "Используйте --help для получения справки" << endl;
                return 1;
            }
        }
        
        if (query.empty()) {
            cerr << "ОШИБКА: Не указан запрос. Используйте --query '<query>'" << endl;
            cerr << "Используйте --help для получения справки" << endl;
            return 1;
        }
        
        try {
            string result = processQuery(query, filename);
            cout << result << endl;
        } catch (const exception& e) {
            cerr << "ОШИБКА: " << e.what() << endl;
            return 1;
        }
        
        return 0;
    }
    
    // ИНТЕРАКТИВНЫЙ РЕЖИМ
    cout << "=== СИСТЕМА УПРАВЛЕНИЯ СТРУКТУРАМИ ДАННЫХ ===" << endl;
    cout << "Для выхода из программы введите 'exit'" << endl;
    
    string input;
    while (true) {
        showMainMenu();
        getline(cin, input);
        
        if (input == "exit" || input == "4") {
            cout << "Выход из программы." << endl;
            break;
        }
        
        try {
            int choice = stoi(input);
            
            switch (choice) {
                case 1: {
                    // Меню хеш-таблиц
                    startHashTableMenu();
                    break;
                }
                case 2: {
                    // Режим одной команды
                    string filename, command;
                    cout << "Введите имя файла (или оставьте пустым): ";
                    getline(cin, filename);
                    cout << "Введите команду: ";
                    getline(cin, command);
                    
                    if (!command.empty()) {
                        string result = processQuery(command, filename);
                        cout << "Результат: " << result << endl;
                    }
                    break;
                }
                case 3: {
                    printHelp();
                    break;
                }
                case 4: {
                    cout << "Выход из программы." << endl;
                    return 0;
                }
                default: {
                    cout << "Неверный выбор! Введите число от 1 до 4." << endl;
                    break;
                }
            }
        } catch (const exception& e) {
            cout << "Ошибка ввода! Введите число от 1 до 4." << endl;
        }
    }
    
    return 0;
}
