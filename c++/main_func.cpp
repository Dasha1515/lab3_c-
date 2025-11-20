#include "main_func.h"
#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <vector>
#include <fstream>
#include <stdexcept>
#include <locale>

using namespace std;

#include "f.h" 
#include "l.h"
#include "s.h"
#include "q.h"
#include "t.h"
#include "m.h"
#include "hash.h"

FNODE* defaultFList = nullptr;
LNODE* defaultLList = nullptr;
STACK* defaultStack = nullptr;
QUEUE* defaultQueue = nullptr;
TREE* defaultTree = nullptr;
ARRAY* defaultArray = nullptr;
HASH* defaultHash = nullptr;

void printHelp() {
    cout << "Использование:" << endl;
    cout << "  ./dbms --file <filename> --query '<command>'" << endl;
    cout << "  ./dbms --help" << endl;
    cout << endl;
    
    cout << "ОДНОСВЯЗНЫЙ СПИСОК (FNODE)" << endl;
    cout << "  FPUSH <value>          - добавить элемент в конец списка" << endl;
    cout << "  FPUSH_FRONT <value>    - добавить элемент в начало списка" << endl;
    cout << "  FPOP                   - удалить и вернуть последний элемент" << endl;
    cout << "  FPOP_FRONT             - удалить и вернуть первый элемент" << endl;
    cout << "  FGET <index>           - получить элемент по индексу" << endl;
    cout << "  FINSERT_AFTER <target> <value> - добавить после элемента" << endl;
    cout << "  FINSERT_BEFORE <target> <value> - добавить перед элементом" << endl;
    cout << "  FDELETE <value>        - удалить элемент по значению" << endl;
    cout << "  FDELETE_AT <index>     - удалить элемент по индексу" << endl;
    cout << "  FDELETE_AFTER <target> - удалить элемент после" << endl;
    cout << "  FDELETE_BEFORE <target> - удалить элемент перед" << endl;
    cout << "  FSIZE                  - получить размер списка" << endl;
    cout << "  FPRINT                 - вывести список" << endl;
    cout << "  FSAVE_BINARY <file>    - бинарное сохранение в файл" << endl;
    cout << "  FLOAD_BINARY <file>    - бинарная загрузка из файла" << endl;
    cout << endl;
    
    cout << "ДВУСВЯЗНЫЙ СПИСОК (LNODE)" << endl;
    cout << "  LPUSH <value>          - добавить элемент в конец списка" << endl;
    cout << "  LPUSH_FRONT <value>    - добавить элемент в начало списка" << endl;
    cout << "  LPOP                   - удалить и вернуть последний элемент" << endl;
    cout << "  LPOP_FRONT             - удалить и вернуть первый элемент" << endl;
    cout << "  LGET <index>           - получить элемент по индексу" << endl;
    cout << "  LINSERT_AFTER <target> <value> - добавить после элемента" << endl;
    cout << "  LINSERT_BEFORE <target> <value> - добавить перед элементом" << endl;
    cout << "  LDELETE <value>        - удалить элемент по значению" << endl;
    cout << "  LDELETE_AT <index>     - удалить элемент по индексу" << endl;
    cout << "  LDELETE_AFTER <target> - удалить элемент после" << endl;
    cout << "  LDELETE_BEFORE <target> - удалить элемент перед" << endl;
    cout << "  LSIZE                  - получить размер списка" << endl;
    cout << "  LREAD_BY_INDEX <index> - прочитать элемент по индексу" << endl;
    cout << "  LPRINT_FORWARD         - вывести список вперед" << endl;
    cout << "  LPRINT_BACKWARD        - вывести список назад" << endl;
    cout << "  LSAVE_TEXT <file>      - текстовое сохранение в файл" << endl;
    cout << "  LLOAD_TEXT <file>      - текстовое загрузка из файла" << endl;
    cout << "  LSAVE_BINARY <file>    - бинарное сохранение в файл" << endl;
    cout << "  LLOAD_BINARY <file>    - бинарная загрузка из файла" << endl;
    cout << endl;
    
    cout << "СТЕК (STACK)" << endl;
    cout << "  SPUSH <value>          - добавить элемент в стек" << endl;
    cout << "  SPOP                   - удалить и вернуть верхний элемент" << endl;
    cout << "  SPEEK                  - посмотреть верхний элемент без удаления" << endl;
    cout << "  SSIZE                  - получить размер стека" << endl;
    cout << "  SEMPTY                 - проверить пуст ли стек" << endl;
    cout << "  SPRINT                 - вывести стек" << endl;
    cout << "  SSAVE_TEXT <file>      - текстовое сохранение в файл" << endl;
    cout << "  SLOAD_TEXT <file>      - текстовое загрузка из файла" << endl;
    cout << "  SSAVE_BINARY <file>    - бинарное сохранение в файл" << endl;
    cout << "  SLOAD_BINARY <file>    - бинарная загрузка из файла" << endl;
    cout << endl;
    
    cout << "ОЧЕРЕДЬ (QUEUE)" << endl;
    cout << "  QPUSH <value>          - добавить элемент в очередь" << endl;
    cout << "  QPOP                   - удалить и вернуть первый элемент" << endl;
    cout << "  QPEEK_FRONT            - посмотреть первый элемент без удаления" << endl;
    cout << "  QPEEK_REAR             - посмотреть последний элемент без удаления" << endl;
    cout << "  QSIZE                  - получить размер очереди" << endl;
    cout << "  QEMPTY                 - проверить пуста ли очередь" << endl;
    cout << "  QPRINT                 - вывести очередь" << endl;
    cout << "  QSAVE_TEXT <file>      - текстовое сохранение в файл" << endl;
    cout << "  QLOAD_TEXT <file>      - текстовое загрузка из файла" << endl;
    cout << "  QSAVE_BINARY <file>    - бинарное сохранение в файл" << endl;
    cout << "  QLOAD_BINARY <file>    - бинарная загрузка из файла" << endl;
    cout << endl;
    
    cout << "АВЛ-ДЕРЕВО (TREE)" << endl;
    cout << "  TINSERT <value>        - добавить элемент в дерево" << endl;
    cout << "  TDELETE <value>        - удалить элемент из дерева" << endl;
    cout << "  TSEARCH <value>        - найти элемент в дереве" << endl;
    cout << "  TPRINT_INORDER         - вывести in-order обход" << endl;
    cout << "  TPRINT_PREORDER        - вывести pre-order обход" << endl;
    cout << "  TPRINT_POSTORDER       - вывести post-order обход" << endl;
    cout << "  TPRINT_TREE            - визуализировать дерево" << endl;
    cout << "  THEIGHT                - получить высоту дерева" << endl;
    cout << "  TEMPTY                 - проверить пусто ли дерево" << endl;
    cout << "  TCLEAR                 - очистить дерево" << endl;
    cout << "  TSAVE_TEXT <file>      - текстовое сохранение в файл" << endl;
    cout << "  TLOAD_TEXT <file>      - текстовое загрузка из файла" << endl;
    cout << "  TSAVE_BINARY <file>    - бинарное сохранение в файл" << endl;
    cout << "  TLOAD_BINARY <file>    - бинарная загрузка из файла" << endl;
    cout << endl;
    
    cout << "МАССИВ (ARRAY)" << endl;
    cout << "  APUSH <value>          - добавить элемент в конец массива" << endl;
    cout << "  AINSERT <index> <value> - вставить элемент по индексу" << endl;
    cout << "  AGET <index>           - получить элемент по индексу" << endl;
    cout << "  ASET <index> <value>   - установить значение элемента по индексу" << endl;
    cout << "  AREMOVE <index>        - удалить элемент по индексу" << endl;
    cout << "  ASIZE                  - получить размер массива" << endl;
    cout << "  ACAPACITY              - получить вместимость массива" << endl;
    cout << "  AEMPTY                 - проверить пуст ли массив" << endl;
    cout << "  ACLEAR                 - очистить массив" << endl;
    cout << "  APRINT                 - вывести массив" << endl;
    cout << "  ASAVE_TEXT <file>      - текстовое сохранение в файл" << endl;
    cout << "  ALOAD_TEXT <file>      - текстовое загрузка из файла" << endl;
    cout << "  ASAVE_BINARY <file>    - бинарное сохранение в файл" << endl;
    cout << "  ALOAD_BINARY <file>    - бинарная загрузка из файла" << endl;
    cout << endl;
    
    cout << "ПРИМЕРЫ ИСПОЛЬЗОВАНИЯ:" << endl;
    cout << "  ./dbms --file stack.txt --query \"SPUSH 100\"" << endl;
    cout << "  ./dbms --file queue.txt --query \"QPUSH 200\"" << endl;
    cout << "  ./dbms --file tree.txt --query \"TINSERT 50\"" << endl;
    cout << "  ./dbms --file array.txt --query \"APUSH 300\"" << endl;
    cout << "  ./dbms --file list.txt --query \"LPUSH hello\"" << endl;
    cout << "  ./dbms --file flist.txt --query \"FPUSH world\"" << endl;
    cout << endl;
}

vector<string> split(const string& str, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(str);
    while (getline(tokenStream, token, delimiter)) {
        if (!token.empty()) {
            tokens.push_back(token);
        }
    }
    return tokens;
}

bool isNumber(const string& str) {
    if (str.empty()) return false;
    
    for (char c : str) {
        if (!isdigit(c) && c != '-' && c != '+') {
            return false;
        }
    }
    return true;
}

int safeStoi(const string& str) {
    if (!isNumber(str)) {
        throw invalid_argument("Некорректный числовой формат: " + str);
    }
    
    try {
        return stoi(str);
    } catch (const out_of_range& e) {
        throw invalid_argument("Число слишком большое: " + str);
    } catch (const exception& e) {
        throw invalid_argument("Ошибка преобразования числа: " + str);
    }
}

string processFNODECommand(const vector<string>& tokens, const string& filename) {
    if (!defaultFList) {
        if (!filename.empty()) {
            defaultFList = new FNODE(filename);
        } else {
            defaultFList = new FNODE();
        }
    }
    
    string command = tokens[0];
    
    if (command == "FPUSH" && tokens.size() >= 2) {
        defaultFList->FPUSH(tokens[1]);
        return tokens[1];
    }
    else if (command == "FPUSH_FRONT" && tokens.size() >= 2) {
        defaultFList->FPUSH_FRONT(tokens[1]);
        return tokens[1];
    }
    else if (command == "FPOP") {
        string result = defaultFList->FPOP();
        return result.empty() ? "ОШИБКА: Список пуст" : result;
    }
    else if (command == "FPOP_FRONT") {
        string result = defaultFList->FPOP_FRONT();
        return result.empty() ? "ОШИБКА: Список пуст" : result;
    }
    else if (command == "FGET" && tokens.size() >= 2) {
        try {
            int index = safeStoi(tokens[1]);
            string result = defaultFList->FGET(index);
            return result.empty() ? "ОШИБКА: Индекс вне диапазона" : result;
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "FINSERT_AFTER" && tokens.size() >= 3) {
        defaultFList->FINSERT_AFTER(tokens[1], tokens[2]);
        return tokens[2];
    }
    else if (command == "FINSERT_BEFORE" && tokens.size() >= 3) {
        defaultFList->FINSERT_BEFORE(tokens[1], tokens[2]);
        return tokens[2];
    }
    else if (command == "FDELETE" && tokens.size() >= 2) {
        defaultFList->FDELETE(tokens[1]);
        return tokens[1];
    }
    else if (command == "FDELETE_AT" && tokens.size() >= 2) {
        try {
            int index = safeStoi(tokens[1]);
            defaultFList->FDELETE_AT(index);
            return tokens[1];
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "FDELETE_AFTER" && tokens.size() >= 2) {
        defaultFList->FDELETE_AFTER(tokens[1]);
        return tokens[1];
    }
    else if (command == "FDELETE_BEFORE" && tokens.size() >= 2) {
        defaultFList->FDELETE_BEFORE(tokens[1]);
        return tokens[1];
    }
    else if (command == "FSIZE") {
        return to_string(defaultFList->FSIZE());
    }
    else if (command == "FPRINT") {
        defaultFList->FPRINT();
        return "ВЫВЕДЕНО";
    }
    else if (command == "FSAVE_BINARY" && tokens.size() >= 2) {
        defaultFList->binarySave(tokens[1]);
        return "Бинарно сохранено в " + tokens[1];
    }
    else if (command == "FLOAD_BINARY" && tokens.size() >= 2) {
        defaultFList->binaryLoad(tokens[1]);
        return "Бинарно загружено из " + tokens[1];
    }
    else {
        return "ОШИБКА: Неизвестная команда FNODE";
    }
}

string processLNODECommand(const vector<string>& tokens, const string& filename) {
    if (!defaultLList) {
        defaultLList = new LNODE();
    }
    
    string command = tokens[0];
    
    if (command == "LPUSH" && tokens.size() >= 2) {
        defaultLList->LPUSH(tokens[1]);
        if (!filename.empty()) {
            defaultLList->textSerialize(filename);
        }
        return tokens[1];
    }
    else if (command == "LPUSH_FRONT" && tokens.size() >= 2) {
        defaultLList->LPUSH_FRONT(tokens[1]);
        if (!filename.empty()) {
            defaultLList->textSerialize(filename);
        }
        return tokens[1];
    }
    else if (command == "LPOP") {
        string result = defaultLList->LPOP();
        if (!filename.empty()) {
            defaultLList->textSerialize(filename);
        }
        return result.empty() ? "ОШИБКА: Список пуст" : result;
    }
    else if (command == "LPOP_FRONT") {
        string result = defaultLList->LPOP_FRONT();
        if (!filename.empty()) {
            defaultLList->textSerialize(filename);
        }
        return result.empty() ? "ОШИБКА: Список пуст" : result;
    }
    else if (command == "LGET" && tokens.size() >= 2) {
        try {
            int index = safeStoi(tokens[1]);
            string result = defaultLList->LGET(index);
            return result.empty() ? "ОШИБКА: Индекс вне диапазона" : result;
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "LINSERT_AFTER" && tokens.size() >= 3) {
        defaultLList->LINSERT_AFTER(tokens[1], tokens[2]);
        if (!filename.empty()) {
            defaultLList->textSerialize(filename);
        }
        return tokens[2];
    }
    else if (command == "LINSERT_BEFORE" && tokens.size() >= 3) {
        defaultLList->LINSERT_BEFORE(tokens[1], tokens[2]);
        if (!filename.empty()) {
            defaultLList->textSerialize(filename);
        }
        return tokens[2];
    }
    else if (command == "LDELETE" && tokens.size() >= 2) {
        defaultLList->LDELETE(tokens[1]);
        if (!filename.empty()) {
            defaultLList->textSerialize(filename);
        }
        return tokens[1];
    }
    else if (command == "LDELETE_AT" && tokens.size() >= 2) {
        try {
            int index = safeStoi(tokens[1]);
            defaultLList->LDELETE_AT(index);
            if (!filename.empty()) {
                defaultLList->textSerialize(filename);
            }
            return tokens[1];
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "LDELETE_AFTER" && tokens.size() >= 2) {
        defaultLList->LDELETE_AFTER(tokens[1]);
        if (!filename.empty()) {
            defaultLList->textSerialize(filename);
        }
        return tokens[1];
    }
    else if (command == "LDELETE_BEFORE" && tokens.size() >= 2) {
        defaultLList->LDELETE_BEFORE(tokens[1]);
        if (!filename.empty()) {
            defaultLList->textSerialize(filename);
        }
        return tokens[1];
    }
    else if (command == "LSIZE") {
        return to_string(defaultLList->LSIZE());
    }
    else if (command == "LPRINT_FORWARD") {
        defaultLList->LPRINT_FORWARD();
        return "ВЫВЕДЕНО";
    }
    else if (command == "LPRINT_BACKWARD") {
        defaultLList->LPRINT_BACKWARD();
        return "ВЫВЕДЕНО";
    }
    else if (command == "LREAD_FIRST") {
        string result = defaultLList->LREAD_FIRST();
        return result.empty() ? "ОШИБКА: Список пуст" : result;
    }
    else if (command == "LREAD_LAST") {
        string result = defaultLList->LREAD_LAST();
        return result.empty() ? "ОШИБКА: Список пуст" : result;
    }
    else if (command == "LREAD_BY_INDEX" && tokens.size() >= 2) {
        try {
            int index = safeStoi(tokens[1]);
            string result = defaultLList->LREAD_BY_INDEX(index);
            return result.empty() ? "ОШИБКА: Индекс вне диапазона" : result;
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "LSAVE_TEXT" && tokens.size() >= 2) {
        defaultLList->textSerialize(tokens[1]);
        return "Текстово сохранено в " + tokens[1];
    }
    else if (command == "LLOAD_TEXT" && tokens.size() >= 2) {
        defaultLList->textDeserialize(tokens[1]);
        return "Текстово загружено из " + tokens[1];
    }
    else if (command == "LSAVE_BINARY" && tokens.size() >= 2) {
        defaultLList->binarySave(tokens[1]);
        return "Бинарно сохранено в " + tokens[1];
    }
    else if (command == "LLOAD_BINARY" && tokens.size() >= 2) {
        defaultLList->binaryLoad(tokens[1]);
        return "Бинарно загружено из " + tokens[1];
    }
    else {
        return "ОШИБКА: Неизвестная команда LNODE";
    }
}

string processSTACKCommand(const vector<string>& tokens, const string& filename) {
    if (!defaultStack) {
        if (!filename.empty()) {
            defaultStack = new STACK(filename);
        } else {
            defaultStack = new STACK();
        }
    }
    
    string command = tokens[0];
    
    if (command == "SPUSH" && tokens.size() >= 2) {
        try {
            int value = safeStoi(tokens[1]);
            defaultStack->SPUSH(value);
            return tokens[1];
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "SPOP") {
        try {
            int result = defaultStack->SPOP();
            return to_string(result);
        } catch (const runtime_error& e) {
            return "ОШИБКА: Стек пуст";
        }
    }
    else if (command == "SPEEK") {
        try {
            int result = defaultStack->SPEEK();
            return to_string(result);
        } catch (const runtime_error& e) {
            return "ОШИБКА: Стек пуст";
        }
    }
    else if (command == "SSIZE") {
        return to_string(defaultStack->SSIZE());
    }
    else if (command == "SEMPTY") {
        return defaultStack->SEMPTY() ? "TRUE" : "FALSE";
    }
    else if (command == "SPRINT") {
        defaultStack->SPRINT();
        return "ВЫВЕДЕНО";
    }
    else if (command == "SSAVE_TEXT" && tokens.size() >= 2) {
        try {
            defaultStack->saveToTextFile(tokens[1]);
            return "Текстово сохранено в " + tokens[1];
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "SLOAD_TEXT" && tokens.size() >= 2) {
        try {
            defaultStack->loadFromTextFile(tokens[1]);
            return "Текстово загружено из " + tokens[1];
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "SSAVE_BINARY" && tokens.size() >= 2) {
        try {
            defaultStack->saveToBinaryFile(tokens[1]);
            return "Бинарно сохранено в " + tokens[1];
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "SLOAD_BINARY" && tokens.size() >= 2) {
        try {
            defaultStack->loadFromBinaryFile(tokens[1]);
            return "Бинарно загружено из " + tokens[1];
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else {
        return "ОШИБКА: Неизвестная команда STACK";
    }
}

string processQUEUECommand(const vector<string>& tokens, const string& filename) {
    if (!defaultQueue) {
        defaultQueue = new QUEUE();
    }
    
    string command = tokens[0];
    
    if (command == "QPUSH" && tokens.size() >= 2) {
        try {
            int value = safeStoi(tokens[1]);
            defaultQueue->QPUSH(value);

            if (!filename.empty()) {
                defaultQueue->textSerialize(filename);
            }
            return tokens[1];
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "QPOP") {
        try {
            int result = defaultQueue->QPOP();
            if (!filename.empty()) {
                defaultQueue->textSerialize(filename);
            }
            return to_string(result);
        } catch (const runtime_error& e) {
            return "ОШИБКА: Очередь пуста";
        }
    }
    else if (command == "QPEEK_FRONT") {
        try {
            int result = defaultQueue->QPEEK_FRONT();
            return to_string(result);
        } catch (const runtime_error& e) {
            return "ОШИБКА: Очередь пуста";
        }
    }
    else if (command == "QPEEK_REAR") {
        try {
            int result = defaultQueue->QPEEK_REAR();
            return to_string(result);
        } catch (const runtime_error& e) {
            return "ОШИБКА: Очередь пуста";
        }
    }
    else if (command == "QSIZE") {
        return to_string(defaultQueue->QSIZE());
    }
    else if (command == "QEMPTY") {
        return defaultQueue->QEMPTY() ? "TRUE" : "FALSE";
    }
    else if (command == "QPRINT") {
        defaultQueue->QPRINT();
        return "ВЫВЕДЕНО";
    }
    else if (command == "QSAVE_TEXT" && tokens.size() >= 2) {
        defaultQueue->textSerialize(tokens[1]);
        return "Текстово сохранено в " + tokens[1];
    }
    else if (command == "QLOAD_TEXT" && tokens.size() >= 2) {
        defaultQueue->textDeserialize(tokens[1]);
        return "Текстово загружено из " + tokens[1];
    }
    else if (command == "QSAVE_BINARY" && tokens.size() >= 2) {
        defaultQueue->binarySave(tokens[1]);
        return "Бинарно сохранено в " + tokens[1];
    }
    else if (command == "QLOAD_BINARY" && tokens.size() >= 2) {
        defaultQueue->binaryLoad(tokens[1]);
        return "Бинарно загружено из " + tokens[1];
    }
    else {
        return "ОШИБКА: Неизвестная команда QUEUE";
    }
}

string processTREECommand(const vector<string>& tokens, const string& filename) {
    if (!defaultTree) {
        defaultTree = new TREE();
    }
    
    string command = tokens[0];
    
    if (command == "TINSERT" && tokens.size() >= 2) {
        try {
            int value = safeStoi(tokens[1]);
            defaultTree->TINSERT(value);
            
            if (!filename.empty()) {
                defaultTree->textSerialize(filename);
            }
            return tokens[1];
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "TDELETE" && tokens.size() >= 2) {
        try {
            int value = safeStoi(tokens[1]);
            defaultTree->TDELETE(value);
            if (!filename.empty()) {
                defaultTree->textSerialize(filename);
            }
            return tokens[1];
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "TSEARCH" && tokens.size() >= 2) {
        try {
            int value = safeStoi(tokens[1]);
            bool found = defaultTree->TSEARCH(value);
            return found ? "TRUE" : "FALSE";
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "TPRINT_INORDER") {
        defaultTree->TPRINT_INORDER();
        return "ВЫВЕДЕНО";
    }
    else if (command == "TPRINT_PREORDER") {
        defaultTree->TPRINT_PREORDER();
        return "ВЫВЕДЕНО";
    }
    else if (command == "TPRINT_POSTORDER") {
        defaultTree->TPRINT_POSTORDER();
        return "ВЫВЕДЕНО";
    }
    else if (command == "TPRINT_TREE") {
        defaultTree->TPRINT_TREE();
        return "ВЫВЕДЕНО";
    }
    else if (command == "THEIGHT") {
        return to_string(defaultTree->THEIGHT());
    }
    else if (command == "TEMPTY") {
        return defaultTree->TEMPTY() ? "TRUE" : "FALSE";
    }
    else if (command == "TCLEAR") {
        defaultTree->TCLEAR();
        if (!filename.empty()) {
            defaultTree->textSerialize(filename);
        }
        return "ОЧИЩЕНО";
    }
    else if (command == "TSAVE_TEXT" && tokens.size() >= 2) {
        defaultTree->textSerialize(tokens[1]);
        return "Текстово сохранено в " + tokens[1];
    }
    else if (command == "TLOAD_TEXT" && tokens.size() >= 2) {
        defaultTree->textDeserialize(tokens[1]);
        return "Текстово загружено из " + tokens[1];
    }
    else if (command == "TSAVE_BINARY" && tokens.size() >= 2) {
        defaultTree->binarySave(tokens[1]);
        return "Бинарно сохранено в " + tokens[1];
    }
    else if (command == "TLOAD_BINARY" && tokens.size() >= 2) {
        defaultTree->binaryLoad(tokens[1]);
        return "Бинарно загружено из " + tokens[1];
    }
    else {
        return "ОШИБКА: Неизвестная команда TREE";
    }
}

string processARRAYCommand(const vector<string>& tokens, const string& filename) {
    if (!defaultArray) {
        defaultArray = new ARRAY();
    }
    
    string command = tokens[0];
    
    if (command == "APUSH" && tokens.size() >= 2) {
        try {
            int value = safeStoi(tokens[1]);
            defaultArray->APUSH(value);
            if (!filename.empty()) {
                defaultArray->textSerialize(filename);
            }
            return tokens[1];
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "AINSERT" && tokens.size() >= 3) {
        try {
            int index = safeStoi(tokens[1]);
            int value = safeStoi(tokens[2]);
            defaultArray->AINSERT(index, value);
            if (!filename.empty()) {
                defaultArray->textSerialize(filename);
            }
            return tokens[2];
        } catch (const out_of_range& e) {
            return "ОШИБКА: Индекс вне диапазона";
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "AGET" && tokens.size() >= 2) {
        try {
            int index = safeStoi(tokens[1]);
            int result = defaultArray->AGET(index);
            return to_string(result);
        } catch (const out_of_range& e) {
            return "ОШИБКА: Индекс вне диапазона";
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "ASET" && tokens.size() >= 3) {
        try {
            int index = safeStoi(tokens[1]);
            int value = safeStoi(tokens[2]);
            defaultArray->ASET(index, value);
            if (!filename.empty()) {
                defaultArray->textSerialize(filename);
            }
            return tokens[2];
        } catch (const out_of_range& e) {
            return "ОШИБКА: Индекс вне диапазона";
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "AREMOVE" && tokens.size() >= 2) {
        try {
            int index = safeStoi(tokens[1]);
            defaultArray->AREMOVE(index);
            if (!filename.empty()) {
                defaultArray->textSerialize(filename);
            }
            return to_string(index);
        } catch (const out_of_range& e) {
            return "ОШИБКА: Индекс вне диапазона";
        } catch (const exception& e) {
            return "ОШИБКА: " + string(e.what());
        }
    }
    else if (command == "ASIZE") {
        return to_string(defaultArray->ASIZE());
    }
    else if (command == "ACAPACITY") {
        return to_string(defaultArray->ACAPACITY());
    }
    else if (command == "AEMPTY") {
        return defaultArray->AEMPTY() ? "TRUE" : "FALSE";
    }
    else if (command == "ACLEAR") {
        defaultArray->ACLEAR();
        if (!filename.empty()) {
            defaultArray->textSerialize(filename);
        }
        return "ОЧИЩЕНО";
    }
    else if (command == "APRINT") {
        defaultArray->APRINT();
        return "ВЫВЕДЕНО";
    }
    else if (command == "ASAVE_TEXT" && tokens.size() >= 2) {
        defaultArray->textSerialize(tokens[1]);
        return "Текстово сохранено в " + tokens[1];
    }
    else if (command == "ALOAD_TEXT" && tokens.size() >= 2) {
        defaultArray->textDeserialize(tokens[1]);
        return "Текстово загружено из " + tokens[1];
    }
    else if (command == "ASAVE_BINARY" && tokens.size() >= 2) {
        defaultArray->binarySave(tokens[1]);
        return "Бинарно сохранено в " + tokens[1];
    }
    else if (command == "ALOAD_BINARY" && tokens.size() >= 2) {
        defaultArray->binaryLoad(tokens[1]);
        return "Бинарно загружено из " + tokens[1];
    }
    else {
        return "ОШИБКА: Неизвестная команда ARRAY";
    }
}

string processQuery(const string& query, const string& filename) {
    vector<string> tokens = split(query, ' ');
    
    if (tokens.empty()) return "ОШИБКА: Пустой запрос";
    
    string command = tokens[0];
    
    if (command == "FPUSH" || command == "FPUSH_FRONT" || command == "FPOP" || 
        command == "FPOP_FRONT" || command == "FGET" || command == "FINSERT_AFTER" ||
        command == "FINSERT_BEFORE" || command == "FDELETE" || command == "FDELETE_AT" ||
        command == "FDELETE_AFTER" || command == "FDELETE_BEFORE" || command == "FSIZE" ||
        command == "FPRINT" || command == "FSAVE_BINARY" || command == "FLOAD_BINARY") {
        return processFNODECommand(tokens, filename);
    }
    else if (command == "LPUSH" || command == "LPUSH_FRONT" || command == "LPOP" || 
             command == "LPOP_FRONT" || command == "LGET" || command == "LINSERT_AFTER" ||
             command == "LINSERT_BEFORE" || command == "LDELETE" || command == "LDELETE_AT" ||
             command == "LDELETE_AFTER" || command == "LDELETE_BEFORE" || command == "LSIZE" ||
             command == "LPRINT_FORWARD" || command == "LPRINT_BACKWARD" || command == "LREAD_FIRST" ||
             command == "LREAD_LAST" || command == "LREAD_BY_INDEX" || command == "LSAVE_TEXT" ||
             command == "LLOAD_TEXT" || command == "LSAVE_BINARY" || command == "LLOAD_BINARY") {
        return processLNODECommand(tokens, filename);
    }
    else if (command == "SPUSH" || command == "SPOP" || 
             command == "SPEEK" || command == "SSIZE" || 
             command == "SEMPTY" || command == "SPRINT" || command == "SSAVE_TEXT" ||
             command == "SLOAD_TEXT" || command == "SSAVE_BINARY" || command == "SLOAD_BINARY") {
        return processSTACKCommand(tokens, filename);
    }
    else if (command == "QPUSH" || command == "QPOP" || 
             command == "QPEEK_FRONT" || command == "QPEEK_REAR" || command == "QSIZE" || 
             command == "QEMPTY" || command == "QPRINT" || command == "QSAVE_TEXT" ||
             command == "QLOAD_TEXT" || command == "QSAVE_BINARY" || command == "QLOAD_BINARY") {
        return processQUEUECommand(tokens, filename);
    }
    else if (command == "TINSERT" || command == "TDELETE" || 
             command == "TSEARCH" || command == "TPRINT_INORDER" || command == "TPRINT_PREORDER" ||
             command == "TPRINT_POSTORDER" || command == "TPRINT_TREE" || command == "THEIGHT" || 
             command == "TEMPTY" || command == "TCLEAR" || command == "TSAVE_TEXT" ||
             command == "TLOAD_TEXT" || command == "TSAVE_BINARY" || command == "TLOAD_BINARY") {
        return processTREECommand(tokens, filename);
    }
    else if (command == "APUSH" || command == "AINSERT" || command == "AGET" || 
             command == "ASET" || command == "AREMOVE" || command == "ASIZE" || 
             command == "ACAPACITY" || command == "AEMPTY" || command == "ACLEAR" ||
             command == "APRINT" || command == "ASAVE_TEXT" || command == "ALOAD_TEXT" ||
             command == "ASAVE_BINARY" || command == "ALOAD_BINARY") {
        return processARRAYCommand(tokens, filename);
    }
    else {
        return "ОШИБКА: Неизвестная команда '" + command + "'";
    }
}

void cleanup() {
    if (defaultFList) delete defaultFList;
    if (defaultLList) delete defaultLList;
    if (defaultStack) delete defaultStack;
    if (defaultQueue) delete defaultQueue;
    if (defaultTree) delete defaultTree;
    if (defaultArray) delete defaultArray;
    if (defaultHash) delete defaultHash;
    
    defaultFList = nullptr;
    defaultLList = nullptr;
    defaultStack = nullptr;
    defaultQueue = nullptr;
    defaultTree = nullptr;
    defaultArray = nullptr;
    defaultHash = nullptr;
}

// ==================== ХЕШ-ТАБЛИЦЫ - ИНТЕРАКТИВНОЕ МЕНЮ ====================

void showHashMainMenu() {
    cout << "\n=== ХЕШ-ТАБЛИЦЫ ===" << endl;
    cout << "1. Double Hashing Table" << endl;
    cout << "2. Cuckoo Hashing Table" << endl;
    cout << "3. Статистика" << endl;
    cout << "4. Сохранить в файл" << endl;
    cout << "5. Загрузить из файла" << endl;
    cout << "6. Очистить все таблицы" << endl;
    cout << "7. Назад в главное меню" << endl;
    cout << "Выберите опцию: ";
}

void showDoubleHashingMenu() {
    cout << "\n=== DOUBLE HASHING TABLE ===" << endl;
    cout << "1. Вставить элемент" << endl;
    cout << "2. Найти элемент" << endl;
    cout << "3. Удалить элемент" << endl;
    cout << "4. Вывести таблицу" << endl;
    cout << "5. Назад" << endl;
    cout << "Выберите опцию: ";
}

void showCuckooHashingMenu() {
    cout << "\n=== CUCKOO HASHING TABLE ===" << endl;
    cout << "1. Вставить элемент" << endl;
    cout << "2. Найти элемент" << endl;
    cout << "3. Удалить элемент" << endl;
    cout << "4. Вывести таблицу" << endl;
    cout << "5. Назад" << endl;
    cout << "Выберите опцию: ";
}

void handleDoubleHashingOperations() {
    if (!defaultHash) {
        defaultHash = new HASH();
    }
    
    int choice;
    string input;
    
    while (true) {
        showDoubleHashingMenu();
        getline(cin, input);
        
        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Ошибка ввода!" << endl;
            continue;
        }
        
        switch (choice) {
            case 1: {
                string key, value;
                cout << "Введите ключ: ";
                getline(cin, key);
                cout << "Введите значение: ";
                getline(cin, value);
                
                if (defaultHash->doubleInsert(key.c_str(), value.c_str())) {
                    cout << "Элемент успешно добавлен!" << endl;
                } else {
                    cout << "Ошибка при добавлении элемента!" << endl;
                }
                break;
            }
            
            case 2: {
                string key;
                cout << "Введите ключ для поиска: ";
                getline(cin, key);
                
                const char* result = defaultHash->doubleSearch(key.c_str());
                if (result) {
                    cout << "Найдено: " << result << endl;
                } else {
                    cout << "Элемент не найден!" << endl;
                }
                break;
            }
            
            case 3: {
                string key;
                cout << "Введите ключ для удаления: ";
                getline(cin, key);
                
                if (defaultHash->doubleRemove(key.c_str())) {
                    cout << "Элемент успешно удален!" << endl;
                } else {
                    cout << "Элемент не найден!" << endl;
                }
                break;
            }
            
            case 4: {
                defaultHash->doublePrint("Double Hashing Table");
                break;
            }
            
            case 5: {
                return;
            }
            
            default: {
                cout << "Неверный выбор!" << endl;
                break;
            }
        }
    }
}

void handleCuckooHashingOperations() {
    if (!defaultHash) {
        defaultHash = new HASH();
    }
    
    int choice;
    string input;
    
    while (true) {
        showCuckooHashingMenu();
        getline(cin, input);
        
        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Ошибка ввода!" << endl;
            continue;
        }
        
        switch (choice) {
            case 1: {
                string key, value;
                cout << "Введите ключ: ";
                getline(cin, key);
                cout << "Введите значение: ";
                getline(cin, value);
                
                if (defaultHash->cuckooInsert(key.c_str(), value.c_str())) {
                    cout << "Элемент успешно добавлен!" << endl;
                } else {
                    cout << "Ошибка при добавлении элемента!" << endl;
                }
                break;
            }
            
            case 2: {
                string key;
                cout << "Введите ключ для поиска: ";
                getline(cin, key);
                
                const char* result = defaultHash->cuckooSearch(key.c_str());
                if (result) {
                    cout << "Найдено: " << result << endl;
                } else {
                    cout << "Элемент не найден!" << endl;
                }
                break;
            }
            
            case 3: {
                string key;
                cout << "Введите ключ для удаления: ";
                getline(cin, key);
                
                if (defaultHash->cuckooRemove(key.c_str())) {
                    cout << "Элемент успешно удален!" << endl;
                } else {
                    cout << "Элемент не найден!" << endl;
                }
                break;
            }
            
            case 4: {
                defaultHash->cuckooPrint("Cuckoo Hashing Table");
                break;
            }
            
            case 5: {
                return;
            }
            
            default: {
                cout << "Неверный выбор!" << endl;
                break;
            }
        }
    }
}

void handleHashFileOperations() {
    if (!defaultHash) {
        defaultHash = new HASH();
    }
    
    int choice;
    string input;
    
    cout << "\n=== ОПЕРАЦИИ С ФАЙЛАМИ ===" << endl;
    cout << "1. Сохранить в текстовый файл" << endl;
    cout << "2. Загрузить из текстового файла" << endl;
    cout << "3. Сохранить в бинарный файл" << endl;
    cout << "4. Загрузить из бинарного файла" << endl;
    cout << "5. Назад" << endl;
    cout << "Выберите опцию: ";
    
    getline(cin, input);
    
    try {
        choice = stoi(input);
    } catch (...) {
        cout << "Ошибка ввода!" << endl;
        return;
    }
    
    string filename;
    
    switch (choice) {
        case 1: {
            cout << "Введите имя файла для сохранения: ";
            getline(cin, filename);
            defaultHash->textSerialize(filename.c_str());
            cout << "Данные сохранены в текстовый файл!" << endl;
            break;
        }
        
        case 2: {
            cout << "Введите имя файла для загрузки: ";
            getline(cin, filename);
            defaultHash->textDeserialize(filename.c_str());
            cout << "Данные загружены из текстового файла!" << endl;
            break;
        }
        
        case 3: {
            cout << "Введите имя файла для сохранения: ";
            getline(cin, filename);
            defaultHash->binarySave(filename.c_str());
            cout << "Данные сохранены в бинарный файл!" << endl;
            break;
        }
        
        case 4: {
            cout << "Введите имя файла для загрузки: ";
            getline(cin, filename);
            defaultHash->binaryLoad(filename.c_str());
            cout << "Данные загружены из бинарного файла!" << endl;
            break;
        }
        
        case 5: {
            return;
        }
        
        default: {
            cout << "Неверный выбор!" << endl;
            break;
        }
    }
}

void startHashTableMenu() {
    int mainChoice;
    string input;
    
    cout << "\n=== СИСТЕМА ХЕШ-ТАБЛИЦ ===" << endl;
    
    while (true) {
        showHashMainMenu();
        getline(cin, input);
        
        try {
            mainChoice = stoi(input);
        } catch (...) {
            cout << "Ошибка ввода! Введите число от 1 до 7." << endl;
            continue;
        }
        
        switch (mainChoice) {
            case 1: {
                handleDoubleHashingOperations();
                break;
            }
            
            case 2: {
                handleCuckooHashingOperations();
                break;
            }
            
            case 3: {
                if (!defaultHash) {
                    defaultHash = new HASH();
                }
                defaultHash->printStats();
                break;
            }
            
            case 4: {
                handleHashFileOperations();
                break;
            }
            
            case 5: {
                handleHashFileOperations();
                break;
            }
            
            case 6: {
                if (defaultHash) {
                    defaultHash->clear();
                    cout << "Все хеш-таблицы очищены!" << endl;
                } else {
                    cout << "Хеш-таблицы не инициализированы!" << endl;
                }
                break;
            }
            
            case 7: {
                cout << "Возврат в главное меню." << endl;
                return;
            }
            
            default: {
                cout << "Неверный выбор! Введите число от 1 до 7." << endl;
                break;
            }
        }
    }
}

