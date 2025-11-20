#include "l.h"

LNODE::LNode::LNode(const string& value) : person(value), next(nullptr), prev(nullptr) {}

LNODE::LNODE() : head(nullptr), tail(nullptr), size(0), filename("") {}

LNODE::LNODE(const string& file) : head(nullptr), tail(nullptr), size(0), filename(file) {
    if (!filename.empty()) {
        textDeserialize(filename);
    }
}

LNODE::~LNODE() {
    if (!filename.empty()) {
        autoSave();
    }
    clear();
}

void LNODE::autoSave() {
    if (filename.empty()) return;
    textSerialize(filename);
}

void LNODE::textSerialize(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) return;
    
    LNode* current = head;
    while (current != nullptr) {
        file << current->person << endl;
        current = current->next;
    }
    file.close();
}

void LNODE::textDeserialize(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return;
    
    clear();
    
    string value;
    while (getline(file, value)) {
        if (!value.empty()) {
            string temp_filename = this->filename;
            this->filename = "";
            LPUSH(value);
            this->filename = temp_filename;
        }
    }
    file.close();
}

LNODE::LNode* LNODE::findNodeByValue(const string& value) {
    LNode* current = head;
    while (current != nullptr) {
        if (current->person == value) return current;
        current = current->next;
    }
    return nullptr;
}

LNODE::LNode* LNODE::getNodeAt(int index) {
    if (index < 0 || index >= size) return nullptr;
    LNode* current = head;
    for (int i = 0; i < index; i++) current = current->next;
    return current;
}

void LNODE::clear() {
    while (head != nullptr) {
        LNode* temp = head;
        head = head->next;
        delete temp;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}

void LNODE::LPUSH(const string& value) {
    LNode* newNode = new LNode(value);
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    size++;
    autoSave();
}

void LNODE::LPUSH_FRONT(const string& value) {
    LNode* newNode = new LNode(value);
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    size++;
    autoSave();
}

string LNODE::LPOP() {
    if (tail == nullptr) return "";
    string value = tail->person;
    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
    } else {
        LNode* temp = tail;
        tail = tail->prev;
        tail->next = nullptr;
        delete temp;
    }
    size--;
    autoSave();
    return value;
}

string LNODE::LPOP_FRONT() {
    if (head == nullptr) return "";
    string value = head->person;
    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
    } else {
        LNode* temp = head;
        head = head->next;
        head->prev = nullptr;
        delete temp;
    }
    size--;
    autoSave();
    return value;
}

string LNODE::LGET(int index) {
    LNode* node = getNodeAt(index);
    return node ? node->person : "";
}

void LNODE::LINSERT_AFTER(const string& target, const string& value) {
    LNode* targetNode = findNodeByValue(target);
    if (targetNode == nullptr) return;
    LNode* newNode = new LNode(value);
    newNode->next = targetNode->next;
    newNode->prev = targetNode;
    if (targetNode->next != nullptr) targetNode->next->prev = newNode;
    targetNode->next = newNode;
    if (targetNode == tail) tail = newNode;
    size++;
    autoSave();
}

void LNODE::LINSERT_BEFORE(const string& target, const string& value) {
    LNode* targetNode = findNodeByValue(target);
    if (targetNode == nullptr) return;
    if (targetNode == head) {
        LPUSH_FRONT(value);
        return;
    }
    LNode* newNode = new LNode(value);
    newNode->next = targetNode;
    newNode->prev = targetNode->prev;
    targetNode->prev->next = newNode;
    targetNode->prev = newNode;
    size++;
    autoSave();
}

void LNODE::LDELETE(const string& value) {
    LNode* current = head;
    while (current != nullptr) {
        if (current->person == value) {
            if (current->prev != nullptr) current->prev->next = current->next;
            else head = current->next;
            if (current->next != nullptr) current->next->prev = current->prev;
            else tail = current->prev;
            LNode* temp = current;
            current = current->next;
            delete temp;
            size--;
        } else {
            current = current->next;
        }
    }
    autoSave();
}

void LNODE::LDELETE_AT(int index) {
    if (index < 0 || index >= size) return;
    LNode* nodeToDelete = getNodeAt(index);
    if (nodeToDelete == nullptr) return;
    if (nodeToDelete->prev != nullptr) nodeToDelete->prev->next = nodeToDelete->next;
    else head = nodeToDelete->next;
    if (nodeToDelete->next != nullptr) nodeToDelete->next->prev = nodeToDelete->prev;
    else tail = nodeToDelete->prev;
    delete nodeToDelete;
    size--;
    autoSave();
}

void LNODE::LDELETE_AFTER(const string& target) {
    LNode* targetNode = findNodeByValue(target);
    if (targetNode == nullptr || targetNode->next == nullptr) return;
    LNode* nodeToDelete = targetNode->next;
    targetNode->next = nodeToDelete->next;
    if (nodeToDelete->next != nullptr) nodeToDelete->next->prev = targetNode;
    else tail = targetNode;
    delete nodeToDelete;
    size--;
    autoSave();
}

void LNODE::LDELETE_BEFORE(const string& target) {
    LNode* targetNode = findNodeByValue(target);
    if (targetNode == nullptr || targetNode->prev == nullptr) return;
    LNode* nodeToDelete = targetNode->prev;
    if (nodeToDelete->prev != nullptr) nodeToDelete->prev->next = targetNode;
    else head = targetNode;
    targetNode->prev = nodeToDelete->prev;
    delete nodeToDelete;
    size--;
    autoSave();
}

int LNODE::LSIZE() { return size; }

void LNODE::LPRINT_FORWARD() {
    if (head == nullptr) {
        cout << "Список пуст" << endl;
        return;
    }
    LNode* current = head;
    while (current != nullptr) {
        cout << current->person;
        if (current->next != nullptr) cout << " <-> ";
        current = current->next;
    }
    cout << " -> nullptr" << endl;
}

void LNODE::LPRINT_BACKWARD() {
    if (tail == nullptr) {
        cout << "Список пуст" << endl;
        return;
    }
    LNode* current = tail;
    while (current != nullptr) {
        cout << current->person;
        if (current->prev != nullptr) cout << " <-> ";
        current = current->prev;
    }
    cout << " -> nullptr" << endl;
}

string LNODE::LREAD_FIRST() {
    return head ? head->person : "";
}

string LNODE::LREAD_LAST() {
    return tail ? tail->person : "";
}

string LNODE::LREAD_BY_INDEX(int index) {
    LNode* node = getNodeAt(index);
    return node ? node->person : "";
}

void LNODE::binarySave(const string& filename) {
    string originalFilename = this->filename;
    this->filename = "";
    
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        this->filename = originalFilename;
        return;
    }
    
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    
    LNode* current = head;
    while (current != nullptr) {
        size_t len = current->person.length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(current->person.c_str(), len);
        current = current->next;
    }
    file.close();
    
    this->filename = originalFilename;
}

void LNODE::binaryLoad(const string& filename) {
    string originalFilename = this->filename;
    this->filename = "";
    
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        this->filename = originalFilename;
        return;
    }
    
    clear();
    
    int listSize;
    file.read(reinterpret_cast<char*>(&listSize), sizeof(listSize));
    
    for (int i = 0; i < listSize; i++) {
        size_t len;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        
        string person;
        person.resize(len);
        file.read(&person[0], len);
        
        LPUSH(person);
    }
    file.close();
    
    this->filename = originalFilename;
    autoSave();
}
