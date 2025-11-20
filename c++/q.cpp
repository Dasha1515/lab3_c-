#include "q.h"

//конструктор узла очереди
QUEUE::QNode::QNode(int val) : value(val), next(nullptr) {}

//конструктор очереди по умолчанию
QUEUE::Queue::Queue() : front(nullptr), rear(nullptr) {}

//конструктор очереди по умолчанию
QUEUE::QUEUE() : filename("") {
    queue = new Queue();
    size = 0;
}

//конструктор с именем файла
QUEUE::QUEUE(const string& file) : filename(file) {
    queue = new Queue();
    size = 0;
    if (!filename.empty()) {
        textDeserialize(filename); //загрузка данных из файла
    }
}

//деструктор очереди
QUEUE::~QUEUE() {
    if (!filename.empty()) {
        autoSave(); //автосохранение при уничтожении
    }
    clear();
    delete queue;
}

//автосохранение в файл
void QUEUE::autoSave() {
    if (filename.empty()) return;
    textSerialize(filename);
}

//сериализация в текстовый файл
void QUEUE::textSerialize(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) return;
    
    //запись всех элементов очереди в файл
    QNode* current = queue->front;
    while (current != nullptr) {
        file << current->value << endl;
        current = current->next;
    }
    file.close();
}

//десериализация из текстового файла
void QUEUE::textDeserialize(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return;
    
    clear(); //очистка текущей очереди
    
    int value;
    while (file >> value) {
        //временно отключаем автосохранение
        string temp_filename = this->filename;
        this->filename = "";
        QPUSH(value);
        this->filename = temp_filename; //восстановление имени файла
    }
    file.close();
}

//добавление элемента в конец очереди
void QUEUE::Q_AddToEnd(int val) {
    QNode* newNode = new QNode(val);
    if (queue->rear == nullptr) {
        //если очередь пуста, устанавливаем front и rear на новый узел
        queue->front = queue->rear = newNode;
    } else {
        //добавляем новый узел в конец и обновляем rear
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
}

//удаление элемента из начала очереди
int QUEUE::Q_DeleteFromFront() {
    if (queue->front == nullptr) throw runtime_error("Очередь пуста");
    QNode* temp = queue->front;
    int deletedValue = temp->value;
    queue->front = queue->front->next;
    //если очередь стала пустой, обнуляем rear
    if (queue->front == nullptr) queue->rear = nullptr;
    delete temp;
    return deletedValue;
}

//вывод очереди на экран
void QUEUE::Q_Print() {
    if (queue->front == nullptr) {
        cout << "Очередь пуста" << endl;
        return;
    }
    QNode* cur = queue->front;
    while (cur != nullptr) {
        cout << cur->value;
        if (cur->next != nullptr) cout << " -> ";
        cur = cur->next;
    }
    cout << " -> nullptr" << endl;
}

//просмотр первого элемента очереди
int QUEUE::Q_PeekFront() {
    if (queue->front == nullptr) throw runtime_error("Очередь пуста");
    return queue->front->value;
}

//просмотр последнего элемента очереди
int QUEUE::Q_PeekRear() {
    if (queue->rear == nullptr) throw runtime_error("Очередь пуста");
    return queue->rear->value;
}

//очистка очереди
void QUEUE::clear() {
    while (queue->front != nullptr) {
        QNode* temp = queue->front;
        queue->front = queue->front->next;
        delete temp;
    }
    queue->rear = nullptr;
    size = 0;
}

//добавление элемента в очередь
void QUEUE::QPUSH(int value) {
    Q_AddToEnd(value);
    size++;
    autoSave();
}

//удаление элемента из очереди
int QUEUE::QPOP() {
    if (queue->front == nullptr) throw runtime_error("Очередь пуста");
    int value = Q_DeleteFromFront();
    size--;
    autoSave();
    return value;
}

//вывод очереди
void QUEUE::QPRINT() {
    Q_Print();
}

//просмотр первого элемента
int QUEUE::QPEEK_FRONT() {
    return Q_PeekFront();
}

//просмотр последнего элемента
int QUEUE::QPEEK_REAR() {
    return Q_PeekRear();
}

//получение размера очереди
int QUEUE::QSIZE() {
    return size;
}

//проверка на пустоту
bool QUEUE::QEMPTY() {
    return queue->front == nullptr;
}

//бинарное сохранение
void QUEUE::binarySave(const string& filename) {
    string originalFilename = this->filename;
    this->filename = ""; //отключение автосохранения
    
    ofstream file(filename, ios::binary);
    if (!file.is_open()) return;
    
    //сохранение размера очереди
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    
    //сохранение всех элементов очереди
    QNode* current = queue->front;
    while (current != nullptr) {
        file.write(reinterpret_cast<const char*>(&current->value), sizeof(int));
        current = current->next;
    }
    
    file.close();
    
    this->filename = originalFilename; //восстановление имени файла
}

//бинарная загрузка
void QUEUE::binaryLoad(const string& filename) {
    string originalFilename = this->filename;
    this->filename = ""; //отключение автосохранения
    
    ifstream file(filename, ios::binary);
    if (!file.is_open()) return;
    
    clear(); //очистка текущей очереди
    
    int queueSize;
    //чтение размера очереди из файла
    file.read(reinterpret_cast<char*>(&queueSize), sizeof(queueSize));
    
    //чтение всех элементов очереди
    for (int i = 0; i < queueSize; i++) {
        int value;
        file.read(reinterpret_cast<char*>(&value), sizeof(value));
        QPUSH(value);
    }
    
    file.close();
    
    this->filename = originalFilename; //восстановление имени файла
}

