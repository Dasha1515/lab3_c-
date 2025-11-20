#include "s.h"

//конструктор узла стека
STACK::SNode::SNode(int val) : value(val), next(nullptr) {}

//конструктор стека по умолчанию
STACK::Stack::Stack() : head(nullptr) {}

//конструктор стека по умолчанию
STACK::STACK() : filename("") {
    stack = new Stack();
    size = 0;
}

//конструктор с именем файла
STACK::STACK(const string& file) : filename(file) {
    stack = new Stack();
    size = 0;
    if (!filename.empty()) {
        ifstream file(filename);
        if (file.is_open()) {
            int value;
            int values[1000];
            int count = 0;
            
            //чтение значений из файла
            while (file >> value && count < 1000) {
                values[count++] = value;
            }
            file.close();
            
            //временно отключаем автосохранение
            string temp_filename = filename;
            filename = "";
            
            //добавление элементов в стек (в обратном порядке)
            for (int i = count - 1; i >= 0; i--) {
                S_AddToTop(values[i]);
                size++;
            }
            filename = temp_filename; //восстановление имени файла
        }
    }
}

//деструктор
STACK::~STACK() {
    if (!filename.empty()) {
        autoSave();
    }
    clear();
    delete stack;
}

//автосохранение
void STACK::autoSave() {
    if (filename.empty()) return;
    
    ofstream file(filename);
    if (!file.is_open()) return;
    
    //запись всех элементов стека в файл
    SNode* current = stack->head;
    while (current != nullptr) {
        file << current->value << endl;
        current = current->next;
    }
    file.close();
}

//добавление элемента на вершину стека
void STACK::S_AddToTop(int val) {
    SNode* newNode = new SNode(val);
    newNode->next = stack->head;
    stack->head = newNode;
}

//удаление элемента с вершины стека
int STACK::S_DeleteFromTop() {
    if (stack->head == nullptr) throw runtime_error("Стек пуст");
    SNode* temp = stack->head;
    int deletedValue = temp->value;
    stack->head = stack->head->next;
    delete temp;
    return deletedValue;
}

//вывод стека на экран
void STACK::S_Print() {
    if (stack->head == nullptr) {
        cout << "Стек пуст" << endl;
        return;
    }
    SNode* cur = stack->head;
    while (cur != nullptr) {
        cout << cur->value;
        if (cur->next != nullptr) cout << " -> ";
        cur = cur->next;
    }
    cout << " -> nullptr" << endl;
}

//просмотр верхнего элемента стека
int STACK::S_Peek() {
    if (stack->head == nullptr) throw runtime_error("Стек пуст");
    return stack->head->value;
}

//очистка стека
void STACK::clear() {
    while (stack->head != nullptr) {
        SNode* temp = stack->head;
        stack->head = stack->head->next;
        delete temp;
    }
    size = 0;
}

//добавление элемента в стек
void STACK::SPUSH(int value) {
    S_AddToTop(value);
    size++;
    autoSave();
}

//удаление элемента из стека
int STACK::SPOP() {
    if (stack->head == nullptr) throw runtime_error("Стек пуст");
    int value = S_DeleteFromTop();
    size--;
    autoSave();
    return value;
}

//вывод стека
void STACK::SPRINT() {
    S_Print();
}

//просмотр верхнего элемента
int STACK::SPEEK() {
    return S_Peek();
}

//получение размера стека
int STACK::SSIZE() {
    return size;
}

//проверка на пустоту
bool STACK::SEMPTY() {
    return stack->head == nullptr;
}

//сохранение в текстовый файл
void STACK::saveToTextFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл для записи: " + filename);
    }
    
    //запись всех элементов стека в файл
    SNode* current = stack->head;
    while (current != nullptr) {
        file << current->value << endl;
        current = current->next;
    }
    file.close();
}

//загрузка из текстового файла
void STACK::loadFromTextFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл для чтения: " + filename);
    }
    
    clear(); //очистка текущего стека
    
    int value;
    int values[1000];
    int count = 0;
    
    //чтение значений из файла
    while (file >> value && count < 1000) {
        values[count++] = value;
    }
    file.close();
    
    //добавление элементов в стек (в обратном порядке)
    for (int i = count - 1; i >= 0; i--) {
        SPUSH(values[i]);
    }
}

//сохранение в бинарный файл
void STACK::saveToBinaryFile(const string& filename) {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл для записи: " + filename);
    }
    
    //запись количества элементов
    int count = SSIZE();
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));
    
    //запись всех элементов стека
    SNode* current = stack->head;
    while (current != nullptr) {
        int val = current->value;
        file.write(reinterpret_cast<const char*>(&val), sizeof(val));
        current = current->next;
    }
    
    file.close();
}

//загрузка из бинарного файла
void STACK::loadFromBinaryFile(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл для чтения: " + filename);
    }
    
    clear(); //очистка текущего стека
    
    //чтение количества элементов
    int count;
    file.read(reinterpret_cast<char*>(&count), sizeof(count));
    
    //чтение всех элементов
    int values[1000];
    for (int i = 0; i < count && i < 1000; i++) {
        int value;
        file.read(reinterpret_cast<char*>(&value), sizeof(value));
        values[i] = value;
    }
    file.close();
    
    //добавление элементов в стек (в обратном порядке)
    for (int i = count - 1; i >= 0; i--) {
        SPUSH(values[i]);
    }
}

