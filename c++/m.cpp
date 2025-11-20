#include "m.h"

//конструктор динамического массива
ARRAY::DynamicArray::DynamicArray() : data(nullptr), capacity(0), size(0) {}

//деструктор динамического массива
ARRAY::DynamicArray::~DynamicArray() {
    if (data) delete[] data;
}

//конструктор массива по умолчанию
ARRAY::ARRAY() : filename("") {
    array = new DynamicArray();
}

//конструктор с именем файла
ARRAY::ARRAY(const string& file) : filename(file) {
    array = new DynamicArray();
    if (!filename.empty()) {
        textDeserialize(filename); //загрузка данных из файла
    }
}

//деструктор массива
ARRAY::~ARRAY() {
    if (!filename.empty()) {
        autoSave(); //автосохранение при уничтожении
    }
    clear();
    delete array;
}

//автосохранение в файл
void ARRAY::autoSave() {
    if (filename.empty()) return;
    textSerialize(filename);
}

//сериализация в текстовый файл
void ARRAY::textSerialize(const string& filename) {
    if (filename.empty()) return;
    
    ofstream file(filename);
    if (!file.is_open()) return;
    
    //запись всех элементов массива в файл
    for (int i = 0; i < array->size; i++) {
        file << array->data[i] << endl;
    }
    file.close();
}

//десериализация из текстового файла
void ARRAY::textDeserialize(const string& filename) {
    if (filename.empty()) return;
    
    ifstream file(filename);
    if (!file.is_open()) return;
    
    clear(); //очистка текущего массива
    
    int value;
    while (file >> value) {
        //временно отключаем автосохранение
        string temp_filename = this->filename;
        this->filename = "";
        APUSH(value);
        this->filename = temp_filename; //восстановление имени файла
    }
    file.close();
}

//увеличение емкости массива
void ARRAY::increaseCapacity() {
    array->capacity = (array->capacity == 0) ? 1 : array->capacity * 2;
    int* newData = new int[array->capacity];
    //копирование старых данных в новый массив
    for (int i = 0; i < array->size; i++) newData[i] = array->data[i];
    delete[] array->data;
    array->data = newData;
}

//добавление элемента в конец массива
void ARRAY::A_AddToEnd(int value) {
    if (array->size >= array->capacity) increaseCapacity();
    array->data[array->size++] = value;
}

//добавление элемента по индексу
void ARRAY::A_AddAtIndex(int index, int value) {
    if (index > array->size || index < 0) throw out_of_range("Индекс за пределами массива");
    if (array->size >= array->capacity) increaseCapacity();
    //сдвиг элементов вправо для освобождения места
    for (int i = array->size; i > index; i--) array->data[i] = array->data[i - 1];
    array->data[index] = value;
    array->size++;
}

//получение элемента по индексу
int ARRAY::A_GetElement(int index) {
    if (index >= array->size || index < 0) throw out_of_range("Индекс за пределами массива");
    return array->data[index];
}

//удаление элемента по индексу
void ARRAY::A_RemoveAtIndex(int index) {
    if (index >= array->size || index < 0) throw out_of_range("Индекс за пределами массива");
    //сдвиг элементов влево для заполнения пустоты
    for (int i = index; i < array->size - 1; i++) array->data[i] = array->data[i + 1];
    array->size--;
}

//изменение элемента по индексу
void ARRAY::A_ChangeElement(int index, int value) {
    if (index >= array->size || index < 0) throw out_of_range("Индекс за пределами массива");
    array->data[index] = value;
}

//вывод массива на экран
void ARRAY::A_Print() {
    cout << "[";
    for (int i = 0; i < array->size; i++) {
        cout << array->data[i];
        if (i < array->size - 1) cout << ", ";
    }
    cout << "]" << endl;
}

//очистка массива
void ARRAY::clear() {
    if (array->data) {
        delete[] array->data;
        array->data = nullptr;
    }
    array->capacity = 0;
    array->size = 0;
}

//добавление элемента в конец
void ARRAY::APUSH(int value) {
    A_AddToEnd(value);
    autoSave();
}

//вставка элемента по индексу
void ARRAY::AINSERT(int index, int value) {
    A_AddAtIndex(index, value);
    autoSave();
}

//получение элемента по индексу
int ARRAY::AGET(int index) {
    return A_GetElement(index);
}

//удаление элемента по индексу
void ARRAY::AREMOVE(int index) {
    A_RemoveAtIndex(index);
    autoSave();
}

//установка значения элемента по индексу
void ARRAY::ASET(int index, int value) {
    A_ChangeElement(index, value);
    autoSave();
}

//вывод массива
void ARRAY::APRINT() {
    A_Print();
}

//получение размера массива
int ARRAY::ASIZE() {
    return array->size;
}

//получение емкости массива
int ARRAY::ACAPACITY() {
    return array->capacity;
}

//проверка на пустоту
bool ARRAY::AEMPTY() {
    return array->size == 0;
}

//очистка массива
void ARRAY::ACLEAR() {
    clear();
    autoSave();
}

//бинарное сохранение
void ARRAY::binarySave(const string& filename) {
    string originalFilename = this->filename;
    this->filename = ""; //отключение автосохранения
    
    ofstream file(filename, ios::binary);
    if (!file.is_open()) return;
    
    //сохранение размера и емкости массива
    file.write(reinterpret_cast<const char*>(&array->size), sizeof(array->size));
    file.write(reinterpret_cast<const char*>(&array->capacity), sizeof(array->capacity));
    
    //сохранение всех элементов массива
    for (int i = 0; i < array->size; i++) {
        file.write(reinterpret_cast<const char*>(&array->data[i]), sizeof(int));
    }
    
    file.close();
    
    this->filename = originalFilename; //восстановление имени файла
}

//бинарная загрузка
void ARRAY::binaryLoad(const string& filename) {
    string originalFilename = this->filename;
    this->filename = ""; //отключение автосохранения
    
    ifstream file(filename, ios::binary);
    if (!file.is_open()) return;
    
    clear(); //очистка текущего массива
    
    int loadedSize, loadedCapacity;
    //чтение размера и емкости из файла
    file.read(reinterpret_cast<char*>(&loadedSize), sizeof(loadedSize));
    file.read(reinterpret_cast<char*>(&loadedCapacity), sizeof(loadedCapacity));
    
    //выделение памяти под массив
    array->capacity = loadedCapacity;
    array->data = new int[array->capacity];
    array->size = loadedSize;
    
    //чтение всех элементов массива
    for (int i = 0; i < array->size; i++) {
        file.read(reinterpret_cast<char*>(&array->data[i]), sizeof(int));
    }
    
    file.close();
    
    this->filename = originalFilename; //восстановление имени файла
    autoSave();
}

