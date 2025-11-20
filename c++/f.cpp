#include "f.h"
#include <fstream>
#include <iostream>

using namespace std;

//конструктор узла списка
FNODE::FNode::FNode(const string& value) : person(value), next(nullptr) {}

//конструктор списка по умолчанию
FNODE::FNODE() : head(nullptr), size(0), filename("") {}

//конструктор с именем файла
FNODE::FNODE(const string& file) : head(nullptr), size(0), filename(file) {
    if (!filename.empty()) {
        textDeserialize(filename); //загрузка в файл
    }
}

//деструктор
FNODE::~FNODE() {
    if (!filename.empty()) {
        autoSave();
    }
    clear();
}

//автосохранение
void FNODE::autoSave() {
    if (filename.empty()) return;
    textSerialize(filename);
}

void FNODE::textSerialize(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) return; //если не удалось открыть
    
    FNode* current = head;
    while (current != nullptr) {
        file << current->person << endl; //запись данных узла в файл
        current = current->next;
    }
    file.close();
}

void FNODE::textDeserialize(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return;
    
    clear();
    
    string value;
    while (getline(file, value)) { //чтение файла построчно
        if (!value.empty()) { //если строка не пустая
	    //временно отключаем автосохранение
            string temp_filename = this->filename;
            this->filename = "";
            FPUSH(value);
            this->filename = temp_filename; //востановление имени файла
        }
    }
    file.close();
}

FNODE::FNode* FNODE::findNodeByValue(const string& value) {
    FNode* current = head;
    while (current != nullptr) {
        if (current->person == value) return current;
        current = current->next;
    }
    return nullptr;
}

FNODE::FNode* FNODE::getNodeAt(int index) {
    if (index < 0 || index >= size) return nullptr;
    FNode* current = head;
    for (int i = 0; i < index; i++) current = current->next;
    return current;
}

void FNODE::clear() {
    while (head != nullptr) {
        FNode* temp = head;
        head = head->next;
        delete temp;
    }
    head = nullptr;
    size = 0;
}

void FNODE::FPUSH(const string& value) {
    FNode* newNode = new FNode(value);
    if (head == nullptr) {
        head = newNode;
    } else {
        FNode* current = head;
        while (current->next != nullptr) current = current->next;
        current->next = newNode;
    }
    size++;
    autoSave();
}

void FNODE::FPUSH_FRONT(const string& value) {
    FNode* newNode = new FNode(value);
    newNode->next = head;
    head = newNode;
    size++;
    autoSave();
}

string FNODE::FPOP() {
    if (head == nullptr) return "";
    if (head->next == nullptr) {
        string value = head->person;
        delete head;
        head = nullptr;
        size--;
        autoSave();
        return value;
    }
    FNode* current = head;
    while (current->next->next != nullptr) current = current->next;
    string value = current->next->person;
    delete current->next;
    current->next = nullptr;
    size--;
    autoSave();
    return value;
}

string FNODE::FPOP_FRONT() {
    if (head == nullptr) return "";
    string value = head->person;
    FNode* temp = head;
    head = head->next;
    delete temp;
    size--;
    autoSave();
    return value;
}

string FNODE::FGET(int index) {
    FNode* node = getNodeAt(index);
    return node ? node->person : "";
}

void FNODE::FINSERT_AFTER(const string& target, const string& value) {
    FNode* targetNode = findNodeByValue(target);
    if (targetNode == nullptr) return;
    FNode* newNode = new FNode(value);
    newNode->next = targetNode->next;
    targetNode->next = newNode;
    size++;
    autoSave();
}

void FNODE::FINSERT_BEFORE(const string& target, const string& value) {
    if (head == nullptr) return;
    if (head->person == target) {
        FPUSH_FRONT(value);
        return;
    }
    FNode* current = head;
    while (current->next != nullptr && current->next->person != target) {
        current = current->next;
    }
    if (current->next == nullptr) return;
    FNode* newNode = new FNode(value);
    newNode->next = current->next;
    current->next = newNode;
    size++;
    autoSave();
}

void FNODE::FDELETE(const string& value) {
    if (head == nullptr) return;
    if (head->person == value) {
        FPOP_FRONT();
        return;
    }
    FNode* current = head;
    while (current->next != nullptr && current->next->person != value) {
        current = current->next;
    }
    if (current->next == nullptr) return;
    FNode* temp = current->next;
    current->next = current->next->next;
    delete temp;
    size--;
    autoSave();
}

void FNODE::FDELETE_AT(int index) {
    if (index < 0 || index >= size) return;
    if (index == 0) {
        FPOP_FRONT();
        return;
    }
    FNode* current = head;
    for (int i = 0; i < index - 1; i++) current = current->next;
    FNode* temp = current->next;
    current->next = current->next->next;
    delete temp;
    size--;
    autoSave();
}

void FNODE::FDELETE_AFTER(const string& target) {
    FNode* targetNode = findNodeByValue(target);
    if (targetNode == nullptr || targetNode->next == nullptr) return;
    FNode* temp = targetNode->next;
    targetNode->next = targetNode->next->next;
    delete temp;
    size--;
    autoSave();
}

void FNODE::FDELETE_BEFORE(const string& target) {
    if (head == nullptr || head->person == target) return;
    if (head->next != nullptr && head->next->person == target) {
        FPOP_FRONT();
        return;
    }
    FNode* current = head;
    while (current->next->next != nullptr && current->next->next->person != target) {
        current = current->next;
    }
    if (current->next->next == nullptr) return;
    FNode* temp = current->next;
    current->next = current->next->next;
    delete temp;
    size--;
    autoSave();
}

int FNODE::FSIZE() { return size; }

void FNODE::FPRINT() {
    if (head == nullptr) {
        cout << "Список пуст" << endl;
        return;
    }
    FNode* current = head;
    while (current != nullptr) {
        cout << current->person;
        if (current->next != nullptr) cout << " -> ";
        current = current->next;
    }
    cout << " -> nullptr" << endl;
}

//бинарное сохранение
void FNODE::binarySave(const string& filename) {
    string originalFilename = this->filename; //сохранение оригинального имени
    this->filename = ""; //отключение автосохранения
    
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        this->filename = originalFilename;
        return;
    }
    
    int saveSize = size; //сохр размер списка
    file.write(reinterpret_cast<const char*>(&saveSize), sizeof(saveSize)); 
    
    FNode* current = head;
    while (current != nullptr) { //обход узлов
        int len = static_cast<int>(current->person.length()); //длина строки
        file.write(reinterpret_cast<const char*>(&len), sizeof(len)); //сохранение длины
        
        if (len > 0) {
            file.write(current->person.c_str(), len); //сохранение строки
        }
        current = current->next; //к след
    }
    file.close();
    
    this->filename = originalFilename; //вост оригинальное имя
}

//бинарная загрузка
void FNODE::binaryLoad(const string& filename) {
    string originalFilename = this->filename;
    this->filename = "";
    
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        this->filename = originalFilename;
        return;
    }
    
    int fileSize; //для размера из файла
    file.read(reinterpret_cast<char*>(&fileSize), sizeof(fileSize)); //чтение размера
    
    //проверка корректности размера
    if (fileSize < 0 || fileSize > 1000000) {
        file.close();
        this->filename = originalFilename;
        return;
    }
    
    FNode* newHead = nullptr;
    FNode* tail = nullptr;
    
    //чтение всех элементов
    for (int i = 0; i < fileSize; i++) {
        int len;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        //корректность длины
        if (len < 0 || len > 1000000) {
            FNode* temp = newHead;
            while (temp != nullptr) {
                FNode* next = temp->next;
                delete temp;
                temp = next;
            }
            file.close();
            this->filename = originalFilename;
            return;
        }
        
        string person; //для данных
        if (len > 0) {
            person.resize(len); //подготовка места для строки
            file.read(&person[0], len); //чтение строки
        }
        
        FNode* newNode = new FNode(person);
        if (newHead == nullptr) {
            newHead = newNode;
            tail = newHead;
        } else {
            tail->next = newNode;
            tail = tail->next;
        }
    }
    
    file.close();
    
    clear();
    head = newHead;
    size = fileSize;
    
    this->filename = originalFilename;
    autoSave();
}
