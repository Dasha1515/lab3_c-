#include "hash.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

//функция для вычисления длины строки
int stringLength(const char* str) {
    if (!str) return 0; //проверка на нулевой указатель
    int len = 0;
    while (str[len] != '\0') len++; //подсчет символов до нуль-терминатора
    return len;
}

//функция для сравнения двух строк
bool stringCompare(const char* str1, const char* str2) {
    if (!str1 || !str2) return str1 == str2; //проверка на нулевые указатели
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) return false; //сравнение посимвольно
        i++;
    }
    return str1[i] == str2[i]; //проверка окончания обеих строк
}

//функция для копирования строки
void stringCopy(char* dest, const char* src) {
    if (!dest || !src) return; //проверка указателей
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i]; //копирование символов
        i++;
    }
    dest[i] = '\0'; //добавление нуль-терминатора
}

//функция для создания копии строки в динамической памяти
char* stringDuplicate(const char* str) {
    if (!str) return nullptr; //проверка на нулевой указатель
    int len = stringLength(str);
    char* newStr = new char[len + 1]; //выделение памяти
    stringCopy(newStr, str); //копирование содержимого
    return newStr;
}

//функция для разделения строки по разделителю
bool splitString(const char* str, char*& part1, char*& part2, char delimiter) {
    if (!str) return false; //проверка на нулевой указатель
    
    int len = stringLength(str);
    int delimPos = -1;
    for (int i = 0; i < len; i++) {
        if (str[i] == delimiter) {
            delimPos = i; //поиск позиции разделителя
            break;
        }
    }
    
    if (delimPos == -1) return false; //разделитель не найден
    
    //выделение памяти и копирование первой части
    part1 = new char[delimPos + 1];
    for (int i = 0; i < delimPos; i++) {
        part1[i] = str[i];
    }
    part1[delimPos] = '\0';
    
    //выделение памяти и копирование второй части
    int part2Len = len - delimPos - 1;
    part2 = new char[part2Len + 1];
    for (int i = 0; i < part2Len; i++) {
        part2[i] = str[delimPos + 1 + i];
    }
    part2[part2Len] = '\0';
    
    return true;
}

//конструктор элемента хеш-таблицы с двойным хешированием
DoubleHashTable::HashItem::HashItem() : key(nullptr), value(nullptr), occupied(false), deleted(false) {}

//деструктор элемента хеш-таблицы
DoubleHashTable::HashItem::~HashItem() {
    clear();
}

//очистка элемента хеш-таблицы
void DoubleHashTable::HashItem::clear() {
    if (key) delete[] key; //освобождение памяти ключа
    if (value) delete[] value; //освобождение памяти значения
    key = nullptr;
    value = nullptr;
    occupied = false;
    deleted = false;
}

//установка ключа и значения для элемента
void DoubleHashTable::HashItem::set(const char* k, const char* v) {
    clear(); //очистка предыдущих значений
    if (k && k[0] != '\0') {
        key = new char[stringLength(k) + 1]; //выделение памяти для ключа
        stringCopy(key, k); //копирование ключа
    }
    if (v) {
        value = new char[stringLength(v) + 1]; //выделение памяти для значения
        stringCopy(value, v); //копирование значения
    }
    occupied = true; //отметка как занятого
    deleted = false; //сброс отметки об удалении
}

//конструктор хеш-таблицы с двойным хешированием
DoubleHashTable::DoubleHashTable(int cap) : capacity(cap > 0 ? cap : DEFAULT_CAPACITY), size(0) {
    table = new HashItem[capacity]; //выделение памяти для таблицы
}

//деструктор хеш-таблицы
DoubleHashTable::~DoubleHashTable() {
    delete[] table; //освобождение памяти таблицы
}

//конструктор копирования
DoubleHashTable::DoubleHashTable(const DoubleHashTable& other) : capacity(other.capacity), size(other.size) {
    table = new HashItem[capacity]; //выделение памяти для новой таблицы
    for (int i = 0; i < capacity; i++) {
        if (other.table[i].occupied) {
            table[i].set(other.table[i].key, other.table[i].value); //копирование элементов
            table[i].deleted = other.table[i].deleted;
        }
    }
}

//оператор присваивания
DoubleHashTable& DoubleHashTable::operator=(const DoubleHashTable& other) {
    if (this != &other) { //проверка на самоприсваивание
        delete[] table; //освобождение старой памяти
        capacity = other.capacity;
        size = other.size;
        table = new HashItem[capacity]; //выделение новой памяти
        for (int i = 0; i < capacity; i++) {
            if (other.table[i].occupied) {
                table[i].set(other.table[i].key, other.table[i].value); //копирование элементов
                table[i].deleted = other.table[i].deleted;
            }
        }
    }
    return *this;
}

//вспомогательная функция для копирования строк
void DoubleHashTable::copyString(char*& dest, const char* src) {
    if (dest) delete[] dest; //освобождение старой памяти
    if (src) {
        dest = new char[stringLength(src) + 1]; //выделение новой памяти
        stringCopy(dest, src); //копирование строки
    } else {
        dest = nullptr;
    }
}

//первая хеш-функция
int DoubleHashTable::hash1(const char* key) const {
    if (!key || key[0] == '\0') return 0; //проверка на пустой ключ
    long long hash = 0;
    for (int i = 0; key[i] != '\0'; i++) {
        hash = (hash * 31 + static_cast<unsigned char>(key[i])) % capacity; //полиномиальное хеширование
    }
    return static_cast<int>(hash);
}

//вторая хеш-функция
int DoubleHashTable::hash2(const char* key) const {
    if (!key || key[0] == '\0') return 1; //проверка на пустой ключ
    long long hash = 0;
    for (int i = 0; key[i] != '\0'; i++) {
        hash = (hash * 17 + static_cast<unsigned char>(key[i])) % capacity; //полиномиальное хеширование
    }
    return static_cast<int>((hash | 1) % capacity); //гарантия нечетности
}

//вставка элемента в хеш-таблицу
bool DoubleHashTable::insert(const char* key, const char* value) {
    if (!key || key[0] == '\0' || size >= capacity * 0.7) return false; //проверка условий вставки

    int h1 = hash1(key); //вычисление первого хеша
    int h2 = hash2(key); //вычисление второго хеша

    for (int i = 0; i < capacity; i++) {
        int index = (h1 + i * h2) % capacity; //двойное хеширование
        
        if (!table[index].occupied || table[index].deleted) {
            table[index].set(key, value); //вставка в свободную ячейку
            size++;
            return true;
        }
        
        if (table[index].occupied && !table[index].deleted && 
            stringCompare(table[index].key, key)) {
            table[index].set(key, value); //обновление существующего ключа
            return true;
        }
    }
    return false;
}

//поиск элемента в хеш-таблице
const char* DoubleHashTable::search(const char* key) const {
    if (!key || key[0] == '\0') return nullptr; //проверка на пустой ключ

    int h1 = hash1(key); //вычисление первого хеша
    int h2 = hash2(key); //вычисление второго хеша

    for (int i = 0; i < capacity; i++) {
        int index = (h1 + i * h2) % capacity; //двойное хеширование
        
        if (!table[index].occupied && !table[index].deleted) {
            return nullptr; //элемент не найден
        }
        
        if (table[index].occupied && !table[index].deleted && 
            stringCompare(table[index].key, key)) {
            return table[index].value; //возврат значения
        }
    }
    return nullptr;
}

//удаление элемента из хеш-таблицы
bool DoubleHashTable::remove(const char* key) {
    if (!key || key[0] == '\0') return false; //проверка на пустой ключ

    int h1 = hash1(key); //вычисление первого хеша
    int h2 = hash2(key); //вычисление второго хеша

    for (int i = 0; i < capacity; i++) {
        int index = (h1 + i * h2) % capacity; //двойное хеширование
        
        if (!table[index].occupied && !table[index].deleted) {
            return false; //элемент не найден
        }
        
        if (table[index].occupied && !table[index].deleted && 
            stringCompare(table[index].key, key)) {
            table[index].clear(); //очистка элемента
            table[index].deleted = true; //отметка как удаленного
            size--;
            return true;
        }
    }
    return false;
}

//проверка наличия ключа в таблице
bool DoubleHashTable::contains(const char* key) const {
    return search(key) != nullptr;
}

//вывод содержимого таблицы
void DoubleHashTable::print(const char* tableName) const {
    cout << "\n" << (tableName ? tableName : "DoubleHashTable") << ":" << endl;
    cout << "Индекс | Ключ | Значение" << endl;
    cout << "-----------------------" << endl;
    
    bool hasEntries = false;
    for (int i = 0; i < capacity; i++) {
        if (table[i].occupied && !table[i].deleted) {
            cout << i << " | " << (table[i].key ? table[i].key : "") 
                 << " | " << (table[i].value ? table[i].value : "") << endl;
            hasEntries = true;
        }
    }
    
    if (!hasEntries) {
        cout << "Таблица пуста" << endl;
    }
}

//очистка таблицы
void DoubleHashTable::clear() {
    for (int i = 0; i < capacity; i++) {
        table[i].clear(); //очистка всех элементов
    }
    size = 0;
}

//сериализация в бинарный поток
void DoubleHashTable::serializeToStream(ostream& os) const {
    for (int i = 0; i < capacity; i++) {
        if (table[i].occupied && !table[i].deleted) {
            int keyLen = stringLength(table[i].key);
            int valueLen = stringLength(table[i].value);
            
            //запись длины ключа и самого ключа
            os.write(reinterpret_cast<const char*>(&keyLen), sizeof(int));
            os.write(table[i].key, keyLen);
            //запись длины значения и самого значения
            os.write(reinterpret_cast<const char*>(&valueLen), sizeof(int));
            os.write(table[i].value, valueLen);
        }
    }
    
    int endMarker = -1; //маркер конца данных
    os.write(reinterpret_cast<const char*>(&endMarker), sizeof(int));
}

//десериализация из бинарного потока
void DoubleHashTable::deserializeFromStream(istream& is) {
    clear(); //очистка текущей таблицы
    
    while (true) {
        int keyLen;
        is.read(reinterpret_cast<char*>(&keyLen), sizeof(int)); //чтение длины ключа
        
        if (keyLen == -1) break; //проверка маркера конца
        if (is.eof() || is.fail()) break; //проверка состояния потока
        if (keyLen < 0 || keyLen > 10000) break; //проверка корректности длины
        
        char* key = new char[keyLen + 1]; //выделение памяти для ключа
        is.read(key, keyLen); //чтение ключа
        if (is.fail()) {
            delete[] key;
            break;
        }
        key[keyLen] = '\0'; //добавление нуль-терминатора
        
        int valueLen;
        is.read(reinterpret_cast<char*>(&valueLen), sizeof(int)); //чтение длины значения
        if (is.fail() || valueLen < 0 || valueLen > 10000) {
            delete[] key;
            break;
        }
        
        char* value = new char[valueLen + 1]; //выделение памяти для значения
        is.read(value, valueLen); //чтение значения
        if (is.fail()) {
            delete[] key;
            delete[] value;
            break;
        }
        value[valueLen] = '\0'; //добавление нуль-терминатора
        
        insert(key, value); //вставка в таблицу
        
        delete[] key;
        delete[] value;
    }
}

//сериализация в текстовый поток
void DoubleHashTable::serializeToTextStream(ostream& os) const {
    for (int i = 0; i < capacity; i++) {
        if (table[i].occupied && !table[i].deleted) {
            string key = escapeString(table[i].key); //экранирование ключа
            string value = escapeString(table[i].value); //экранирование значения
            os << key << ":" << value << "\n"; //запись в формате ключ:значение
        }
    }
    os << "END\n"; //маркер конца данных
}

//десериализация из текстового потока
void DoubleHashTable::deserializeFromTextStream(istream& is) {
    clear(); //очистка текущей таблицы
    string line;
    
    while (getline(is, line)) {
        if (line == "END") break; //проверка маркера конца
        
        size_t pos = line.find(':');
        if (pos != string::npos) {
            string keyStr = line.substr(0, pos); //извлечение ключа
            string valueStr = line.substr(pos + 1); //извлечение значения
            
            string key = unescapeString(keyStr); //восстановление ключа
            string value = unescapeString(valueStr); //восстановление значения
            
            insert(key.c_str(), value.c_str()); //вставка в таблицу
        }
    }
}

//экранирование специальных символов
string DoubleHashTable::escapeString(const char* str) const {
    if (!str) return "";
    
    string result;
    for (int i = 0; str[i] != '\0'; i++) {
        switch (str[i]) {
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            case '\\': result += "\\\\"; break;
            case ':': result += "\\:"; break;
            default: result += str[i]; break;
        }
    }
    return result;
}

//восстановление специальных символов
string DoubleHashTable::unescapeString(const string& str) const {
    string result;
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] == '\\' && i + 1 < str.length()) {
            switch (str[i + 1]) {
                case 'n': result += '\n'; i++; break;
                case 'r': result += '\r'; i++; break;
                case 't': result += '\t'; i++; break;
                case '\\': result += '\\'; i++; break;
                case ':': result += ':'; i++; break;
                default: result += str[i]; break;
            }
        } else {
            result += str[i];
        }
    }
    return result;
}

//конструктор элемента хеш-таблицы кукушки
CuckooHashTable::HashItem::HashItem() : key(nullptr), value(nullptr), occupied(false) {}

//деструктор элемента хеш-таблицы кукушки
CuckooHashTable::HashItem::~HashItem() {
    clear();
}

//очистка элемента хеш-таблицы кукушки
void CuckooHashTable::HashItem::clear() {
    if (key) delete[] key; //освобождение памяти ключа
    if (value) delete[] value; //освобождение памяти значения
    key = nullptr;
    value = nullptr;
    occupied = false;
}

//установка ключа и значения для элемента
void CuckooHashTable::HashItem::set(const char* k, const char* v) {
    clear(); //очистка предыдущих значений
    if (k && k[0] != '\0') {
        key = new char[stringLength(k) + 1]; //выделение памяти для ключа
        stringCopy(key, k); //копирование ключа
    }
    if (v) {
        value = new char[stringLength(v) + 1]; //выделение памяти для значения
        stringCopy(value, v); //копирование значения
    }
    occupied = true; //отметка как занятого
}

//конструктор хеш-таблицы кукушки
CuckooHashTable::CuckooHashTable(int cap) : capacity(cap > 0 ? cap : DEFAULT_CAPACITY), size(0) {
    table1 = new HashItem[capacity]; //выделение памяти для первой таблицы
    table2 = new HashItem[capacity]; //выделение памяти для второй таблицы
}

//деструктор хеш-таблицы кукушки
CuckooHashTable::~CuckooHashTable() {
    delete[] table1; //освобождение памяти первой таблицы
    delete[] table2; //освобождение памяти второй таблицы
}

//конструктор копирования
CuckooHashTable::CuckooHashTable(const CuckooHashTable& other) : capacity(other.capacity), size(other.size) {
    table1 = new HashItem[capacity]; //выделение памяти для новой первой таблицы
    table2 = new HashItem[capacity]; //выделение памяти для новой второй таблицы
    for (int i = 0; i < capacity; i++) {
        if (other.table1[i].occupied) {
            table1[i].set(other.table1[i].key, other.table1[i].value); //копирование элементов первой таблицы
        }
        if (other.table2[i].occupied) {
            table2[i].set(other.table2[i].key, other.table2[i].value); //копирование элементов второй таблицы
        }
    }
}

//оператор присваивания
CuckooHashTable& CuckooHashTable::operator=(const CuckooHashTable& other) {
    if (this != &other) { //проверка на самоприсваивание
        delete[] table1; //освобождение старой памяти первой таблицы
        delete[] table2; //освобождение старой памяти второй таблицы
        
        capacity = other.capacity;
        size = other.size;
        
        table1 = new HashItem[capacity]; //выделение новой памяти для первой таблицы
        table2 = new HashItem[capacity]; //выделение новой памяти для второй таблицы
        
        for (int i = 0; i < capacity; i++) {
            if (other.table1[i].occupied) {
                table1[i].set(other.table1[i].key, other.table1[i].value); //копирование элементов первой таблицы
            }
            if (other.table2[i].occupied) {
                table2[i].set(other.table2[i].key, other.table2[i].value); //копирование элементов второй таблицы
            }
        }
    }
    return *this;
}

//вспомогательная функция для копирования строк
void CuckooHashTable::copyString(char*& dest, const char* src) {
    if (dest) delete[] dest; //освобождение старой памяти
    if (src) {
        dest = new char[stringLength(src) + 1]; //выделение новой памяти
        stringCopy(dest, src); //копирование строки
    } else {
        dest = nullptr;
    }
}

//первая хеш-функция
int CuckooHashTable::hash1(const char* key) const {
    if (!key || key[0] == '\0') return 0; //проверка на пустой ключ
    long long hash = 0;
    for (int i = 0; key[i] != '\0'; i++) {
        hash = (hash * 31 + static_cast<unsigned char>(key[i])) % capacity; //полиномиальное хеширование
    }
    return static_cast<int>(hash);
}

//вторая хеш-функция
int CuckooHashTable::hash2(const char* key) const {
    if (!key || key[0] == '\0') return 0; //проверка на пустой ключ
    long long hash = 0;
    for (int i = 0; key[i] != '\0'; i++) {
        hash = (hash * 17 + static_cast<unsigned char>(key[i])) % capacity; //полиномиальное хеширование
    }
    return static_cast<int>(hash);
}

//вспомогательная функция для вставки с вытеснением
bool CuckooHashTable::insertHelper(const char* key, const char* value, int retries) {
    if (retries > MAX_RETRIES) return false; //проверка максимального количества попыток

    int index1 = hash1(key); //вычисление индекса в первой таблице
    if (!table1[index1].occupied) {
        table1[index1].set(key, value); //вставка в первую таблицу
        size++;
        return true;
    }

    //вытеснение существующего элемента
    char* displacedKey = stringDuplicate(table1[index1].key);
    char* displacedValue = stringDuplicate(table1[index1].value);

    table1[index1].set(key, value); //вставка нового элемента

    int index2 = hash2(displacedKey); //вычисление индекса во второй таблице
    if (!table2[index2].occupied) {
        table2[index2].set(displacedKey, displacedValue); //вставка во вторую таблицу
        size++;
        delete[] displacedKey;
        delete[] displacedValue;
        return true;
    }

    //вытеснение элемента из второй таблицы
    char* tempKey = stringDuplicate(table2[index2].key);
    char* tempValue = stringDuplicate(table2[index2].value);

    table2[index2].set(displacedKey, displacedValue); //вставка вытесненного элемента

    //рекурсивная вставка вытесненного элемента
    bool result = insertHelper(tempKey, tempValue, retries + 1);
    
    delete[] displacedKey;
    delete[] displacedValue;
    delete[] tempKey;
    delete[] tempValue;
    
    return result;
}

//вставка элемента в хеш-таблицу кукушки
bool CuckooHashTable::insert(const char* key, const char* value) {
    if (!key || key[0] == '\0') return false; //проверка на пустой ключ
    
    const char* existing = search(key);
    if (existing) {
        //обновление существующего ключа
        int index1 = hash1(key);
        if (table1[index1].occupied && stringCompare(table1[index1].key, key)) {
            table1[index1].set(key, value);
            return true;
        }
        
        int index2 = hash2(key);
        if (table2[index2].occupied && stringCompare(table2[index2].key, key)) {
            table2[index2].set(key, value);
            return true;
        }
    }
    
    return insertHelper(key, value, 0); //вставка с вытеснением
}

//поиск элемента в хеш-таблице кукушки
const char* CuckooHashTable::search(const char* key) const {
    if (!key || key[0] == '\0') return nullptr; //проверка на пустой ключ

    int index1 = hash1(key); //поиск в первой таблице
    if (table1[index1].occupied && stringCompare(table1[index1].key, key)) {
        return table1[index1].value;
    }

    int index2 = hash2(key); //поиск во второй таблице
    if (table2[index2].occupied && stringCompare(table2[index2].key, key)) {
        return table2[index2].value;
    }

    return nullptr;
}

//удаление элемента из хеш-таблицы кукушки
bool CuckooHashTable::remove(const char* key) {
    if (!key || key[0] == '\0') return false; //проверка на пустой ключ

    int index1 = hash1(key); //удаление из первой таблицы
    if (table1[index1].occupied && stringCompare(table1[index1].key, key)) {
        table1[index1].clear();
        size--;
        return true;
    }

    int index2 = hash2(key); //удаление из второй таблицы
    if (table2[index2].occupied && stringCompare(table2[index2].key, key)) {
        table2[index2].clear();
        size--;
        return true;
    }

    return false;
}

//проверка наличия ключа в таблице
bool CuckooHashTable::contains(const char* key) const {
    return search(key) != nullptr;
}

//вывод содержимого таблицы
void CuckooHashTable::print(const char* tableName) const {
    cout << "\n" << (tableName ? tableName : "CuckooHashTable") << ":" << endl;
    
    cout << "Таблица 1:" << endl;
    cout << "Индекс | Ключ | Значение" << endl;
    cout << "-----------------------" << endl;
    
    bool hasEntries1 = false;
    for (int i = 0; i < capacity; i++) {
        if (table1[i].occupied) {
            cout << i << " | " << (table1[i].key ? table1[i].key : "") 
                 << " | " << (table1[i].value ? table1[i].value : "") << endl;
            hasEntries1 = true;
        }
    }
    if (!hasEntries1) {
        cout << "Пусто" << endl;
    }
    
    cout << "\nТаблица 2:" << endl;
    cout << "Индекс | Ключ | Значение" << endl;
    cout << "-----------------------" << endl;
    
    bool hasEntries2 = false;
    for (int i = 0; i < capacity; i++) {
        if (table2[i].occupied) {
            cout << i << " | " << (table2[i].key ? table2[i].key : "") 
                 << " | " << (table2[i].value ? table2[i].value : "") << endl;
            hasEntries2 = true;
        }
    }
    if (!hasEntries2) {
        cout << "Пусто" << endl;
    }
}

//очистка таблицы
void CuckooHashTable::clear() {
    for (int i = 0; i < capacity; i++) {
        table1[i].clear(); //очистка первой таблицы
        table2[i].clear(); //очистка второй таблицы
    }
    size = 0;
}

//сериализация в бинарный поток
void CuckooHashTable::serializeToStream(ostream& os) const {
    for (int i = 0; i < capacity; i++) {
        if (table1[i].occupied) {
            int keyLen = stringLength(table1[i].key);
            int valueLen = stringLength(table1[i].value);
            
            //запись длины ключа и самого ключа
            os.write(reinterpret_cast<const char*>(&keyLen), sizeof(int));
            os.write(table1[i].key, keyLen);
            //запись длины значения и самого значения
            os.write(reinterpret_cast<const char*>(&valueLen), sizeof(int));
            os.write(table1[i].value, valueLen);
            os.write("1", 1); //маркер первой таблицы
        }
    }
    
    for (int i = 0; i < capacity; i++) {
        if (table2[i].occupied) {
            int keyLen = stringLength(table2[i].key);
            int valueLen = stringLength(table2[i].value);
            
            //запись длины ключа и самого ключа
            os.write(reinterpret_cast<const char*>(&keyLen), sizeof(int));
            os.write(table2[i].key, keyLen);
            //запись длины значения и самого значения
            os.write(reinterpret_cast<const char*>(&valueLen), sizeof(int));
            os.write(table2[i].value, valueLen);
            os.write("2", 1); //маркер второй таблицы
        }
    }
    
    int endMarker = -1; //маркер конца данных
    os.write(reinterpret_cast<const char*>(&endMarker), sizeof(int));
}

//десериализация из бинарного потока
void CuckooHashTable::deserializeFromStream(istream& is) {
    clear(); //очистка текущей таблицы
    
    while (true) {
        int keyLen;
        is.read(reinterpret_cast<char*>(&keyLen), sizeof(int)); //чтение длины ключа
        
        if (keyLen == -1) break; //проверка маркера конца
        if (is.eof() || is.fail()) break; //проверка состояния потока
        if (keyLen < 0 || keyLen > 10000) break; //проверка корректности длины
        
        char* key = new char[keyLen + 1]; //выделение памяти для ключа
        is.read(key, keyLen); //чтение ключа
        if (is.fail()) {
            delete[] key;
            break;
        }
        key[keyLen] = '\0'; //добавление нуль-терминатора
        
        int valueLen;
        is.read(reinterpret_cast<char*>(&valueLen), sizeof(int)); //чтение длины значения
        if (is.fail() || valueLen < 0 || valueLen > 10000) {
            delete[] key;
            break;
        }
        
        char* value = new char[valueLen + 1]; //выделение памяти для значения
        is.read(value, valueLen); //чтение значения
        if (is.fail()) {
            delete[] key;
            delete[] value;
            break;
        }
        value[valueLen] = '\0'; //добавление нуль-терминатора
        
        char tableMarker;
        is.read(&tableMarker, 1); //чтение маркера таблицы
        if (is.fail()) {
            delete[] key;
            delete[] value;
            break;
        }
        
        if (tableMarker == '1') {
            int index = hash1(key); //вычисление индекса для первой таблицы
            if (index >= 0 && index < capacity) {
                table1[index].set(key, value); //вставка в первую таблицу
                size++;
            }
        } else if (tableMarker == '2') {
            int index = hash2(key); //вычисление индекса для второй таблицы
            if (index >= 0 && index < capacity) {
                table2[index].set(key, value); //вставка во вторую таблицу
                size++;
            }
        }
        
        delete[] key;
        delete[] value;
    }
}

//сериализация в текстовый поток
void CuckooHashTable::serializeToTextStream(ostream& os) const {
    for (int i = 0; i < capacity; i++) {
        if (table1[i].occupied) {
            string key = escapeString(table1[i].key); //экранирование ключа
            string value = escapeString(table1[i].value); //экранирование значения
            os << "1:" << key << ":" << value << "\n"; //запись с маркером таблицы
        }
    }
    
    for (int i = 0; i < capacity; i++) {
        if (table2[i].occupied) {
            string key = escapeString(table2[i].key); //экранирование ключа
            string value = escapeString(table2[i].value); //экранирование значения
            os << "2:" << key << ":" << value << "\n"; //запись с маркером таблицы
        }
    }
    
    os << "END\n"; //маркер конца данных
}

//десериализация из текстового потока
void CuckooHashTable::deserializeFromTextStream(istream& is) {
    clear(); //очистка текущей таблицы
    string line;
    
    while (getline(is, line)) {
        if (line == "END") break; //проверка маркера конца
        
        size_t pos1 = line.find(':');
        if (pos1 != string::npos) {
            string tableMarker = line.substr(0, pos1); //извлечение маркера таблицы
            string rest = line.substr(pos1 + 1);
            
            size_t pos2 = rest.find(':');
            if (pos2 != string::npos) {
                string keyStr = rest.substr(0, pos2); //извлечение ключа
                string valueStr = rest.substr(pos2 + 1); //извлечение значения
                
                string key = unescapeString(keyStr); //восстановление ключа
                string value = unescapeString(valueStr); //восстановление значения
                
                if (tableMarker == "1") {
                    int index = hash1(key.c_str()); //вычисление индекса для первой таблицы
                    if (index >= 0 && index < capacity) {
                        table1[index].set(key.c_str(), value.c_str()); //вставка в первую таблицу
                        size++;
                    }
                } else if (tableMarker == "2") {
                    int index = hash2(key.c_str()); //вычисление индекса для второй таблицы
                    if (index >= 0 && index < capacity) {
                        table2[index].set(key.c_str(), value.c_str()); //вставка во вторую таблицу
                        size++;
                    }
                }
            }
        }
    }
}

//экранирование специальных символов
string CuckooHashTable::escapeString(const char* str) const {
    if (!str) return "";
    
    string result;
    for (int i = 0; str[i] != '\0'; i++) {
        switch (str[i]) {
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            case '\\': result += "\\\\"; break;
            case ':': result += "\\:"; break;
            default: result += str[i]; break;
        }
    }
    return result;
}

//восстановление специальных символов
string CuckooHashTable::unescapeString(const string& str) const {
    string result;
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] == '\\' && i + 1 < str.length()) {
            switch (str[i + 1]) {
                case 'n': result += '\n'; i++; break;
                case 'r': result += '\r'; i++; break;
                case 't': result += '\t'; i++; break;
                case '\\': result += '\\'; i++; break;
                case ':': result += ':'; i++; break;
                default: result += str[i]; break;
            }
        } else {
            result += str[i];
        }
    }
    return result;
}

//конструктор основной хеш-структуры
HASH::HASH() : doubleTable(nullptr), cuckooTable(nullptr), filename(nullptr) {
    doubleTable = new DoubleHashTable(); //создание таблицы с двойным хешированием
    cuckooTable = new CuckooHashTable(); //создание таблицы кукушки
}

//конструктор с именем файла
HASH::HASH(const char* file) : doubleTable(nullptr), cuckooTable(nullptr), filename(nullptr) {
    doubleTable = new DoubleHashTable();
    cuckooTable = new CuckooHashTable();
    setFilename(file); //установка имени файла
    if (file) {
        textDeserialize(file); //загрузка данных из файла
    }
}

//деструктор
HASH::~HASH() {
    delete doubleTable; //освобождение памяти таблицы с двойным хешированием
    delete cuckooTable; //освобождение памяти таблицы кукушки
    if (filename) delete[] filename; //освобождение памяти имени файла
}

//конструктор копирования
HASH::HASH(const HASH& other) : doubleTable(nullptr), cuckooTable(nullptr), filename(nullptr) {
    doubleTable = new DoubleHashTable(*other.doubleTable); //копирование таблицы с двойным хешированием
    cuckooTable = new CuckooHashTable(*other.cuckooTable); //копирование таблицы кукушки
    setFilename(other.filename); //копирование имени файла
}

//оператор присваивания
HASH& HASH::operator=(const HASH& other) {
    if (this != &other) { //проверка на самоприсваивание
        delete doubleTable;
        delete cuckooTable;
        if (filename) delete[] filename;
        
        doubleTable = new DoubleHashTable(*other.doubleTable); //копирование таблицы с двойным хешированием
        cuckooTable = new CuckooHashTable(*other.cuckooTable); //копирование таблицы кукушки
        setFilename(other.filename); //копирование имени файла
    }
    return *this;
}

//вспомогательная функция для копирования строк
void HASH::copyString(char*& dest, const char* src) {
    if (dest) delete[] dest; //освобождение старой памяти
    if (src) {
        dest = new char[stringLength(src) + 1]; //выделение новой памяти
        stringCopy(dest, src); //копирование строки
    } else {
        dest = nullptr;
    }
}

//автоматическое сохранение
void HASH::autoSave() {
    if (filename) {
        textSerialize(filename); //сохранение в текстовый файл
    }
}

//вставка в таблицу с двойным хешированием
bool HASH::doubleInsert(const char* key, const char* value) {
    bool result = doubleTable->insert(key, value);
    if (result) autoSave(); //автосохранение при успешной вставке
    return result;
}

//поиск в таблице с двойным хешированием
const char* HASH::doubleSearch(const char* key) const {
    return doubleTable->search(key);
}

//удаление из таблицы с двойным хешированием
bool HASH::doubleRemove(const char* key) {
    bool result = doubleTable->remove(key);
    if (result) autoSave(); //автосохранение при успешном удалении
    return result;
}

//вывод таблицы с двойным хешированием
void HASH::doublePrint(const char* tableName) const {
    doubleTable->print(tableName);
}

//получение размера таблицы с двойным хешированием
int HASH::doubleSize() const {
    return doubleTable->getSize();
}

//вставка в таблицу кукушки
bool HASH::cuckooInsert(const char* key, const char* value) {
    bool result = cuckooTable->insert(key, value);
    if (result) autoSave(); //автосохранение при успешной вставке
    return result;
}

//поиск в таблице кукушки
const char* HASH::cuckooSearch(const char* key) const {
    return cuckooTable->search(key);
}

//удаление из таблицы кукушки
bool HASH::cuckooRemove(const char* key) {
    bool result = cuckooTable->remove(key);
    if (result) autoSave(); //автосохранение при успешном удалении
    return result;
}

//вывод таблицы кукушки
void HASH::cuckooPrint(const char* tableName) const {
    cuckooTable->print(tableName);
}

//получение размера таблицы кукушки
int HASH::cuckooSize() const {
    return cuckooTable->getSize();
}

//очистка обеих таблиц
void HASH::clear() {
    doubleTable->clear(); //очистка таблицы с двойным хешированием
    cuckooTable->clear(); //очистка таблицы кукушки
    autoSave(); //автосохранение
}

//установка имени файла
void HASH::setFilename(const char* file) {
    copyString(filename, file); //копирование имени файла
}

//сериализация в текстовый файл
void HASH::textSerialize(const char* filename) {
    if (!filename) return;
    
    ofstream file(filename);
    if (!file.is_open()) {
        return;
    }
    
    file << "DOUBLE_HASH_TABLE_START" << endl;
    doubleTable->serializeToTextStream(file); //сериализация таблицы с двойным хешированием
    file << "DOUBLE_HASH_TABLE_END" << endl;
    
    file << "CUCKOO_HASH_TABLE_START" << endl;
    cuckooTable->serializeToTextStream(file); //сериализация таблицы кукушки
    file << "CUCKOO_HASH_TABLE_END" << endl;
    
    file.close();
}

//десериализация из текстового файла
void HASH::textDeserialize(const char* filename) {
    if (!filename) return;
    
    ifstream file(filename);
    if (!file.is_open()) {
        return;
    }
    
    clear(); //очистка текущих данных
    
    string line;
    while (getline(file, line)) {
        if (line == "DOUBLE_HASH_TABLE_START") {
            doubleTable->deserializeFromTextStream(file); //десериализация таблицы с двойным хешированием
        } else if (line == "CUCKOO_HASH_TABLE_START") {
            cuckooTable->deserializeFromTextStream(file); //десериализация таблицы кукушки
        }
    }
    
    file.close();
}

//бинарное сохранение
void HASH::binarySave(const char* filename) {
    if (!filename) return;
    
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        return;
    }
    
    doubleTable->serializeToStream(file); //сериализация таблицы с двойным хешированием
    
    cuckooTable->serializeToStream(file); //сериализация таблицы кукушки
    
    file.close();
}

//бинарная загрузка
void HASH::binaryLoad(const char* filename) {
    if (!filename) return;
    
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        return;
    }
    
    clear(); //очистка текущих данных
    
    doubleTable->deserializeFromStream(file); //десериализация таблицы с двойным хешированием
    
    file.clear(); //сброс состояния потока
    
    cuckooTable->deserializeFromStream(file); //десериализация таблицы кукушки
    
    file.close();
}

//вывод статистики
void HASH::printStats() const {
    cout << "\n=== СТАТИСТИКА ХЕШ-ТАБЛИЦ ===" << endl;
    cout << "Double Hashing Table:" << endl;
    cout << "  Размер: " << doubleTable->getSize() << endl;
    cout << "  Емкость: " << doubleTable->getCapacity() << endl;
    cout << "  Заполнение: " << (doubleTable->getSize() * 100.0 / doubleTable->getCapacity()) << "%" << endl;
    
    cout << "\nCuckoo Hashing Table:" << endl;
    cout << "  Размер: " << cuckooTable->getSize() << endl;
    cout << "  Емкость: " << cuckooTable->getCapacity() << endl;
    cout << "  Заполнение: " << (cuckooTable->getSize() * 100.0 / cuckooTable->getCapacity()) << "%" << endl;
}

