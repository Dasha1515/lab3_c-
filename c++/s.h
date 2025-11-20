#ifndef S_H
#define S_H

#include <string>
#include <iostream>
#include <stdexcept>
#include <fstream>

using namespace std;

class STACK {
private:
    struct SNode {
        int value;
        SNode* next;
        SNode(int val);
    };

    struct Stack {
        SNode* head;
        Stack();
    };

    Stack* stack;
    int size;
    string filename;
    void S_AddToTop(int val);
    int S_DeleteFromTop();
    void S_Print();
    int S_Peek();
    void clear();
    void autoSave();

public:
    STACK();
    STACK(const string& file);
    ~STACK();
    
    STACK(const STACK&) = delete;
    STACK& operator=(const STACK&) = delete;

    void SPUSH(int value);
    int SPOP();
    void SPRINT();
    int SPEEK();
    int SSIZE();
    bool SEMPTY();
    
    void saveToTextFile(const string& filename);
    void loadFromTextFile(const string& filename);
    void saveToBinaryFile(const string& filename);
    void loadFromBinaryFile(const string& filename);
};

#endif
