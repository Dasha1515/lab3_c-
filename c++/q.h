#ifndef Q_H
#define Q_H

#include <string>
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <vector>

using namespace std;

class QUEUE {
private:
    struct QNode {
        int value;
        QNode* next;
        QNode(int val);
    };

    struct Queue {
        QNode* front;
        QNode* rear;
        Queue();
    };

    Queue* queue;
    int size;
    string filename;
    
    void Q_AddToEnd(int val);
    int Q_DeleteFromFront();
    void Q_Print();
    int Q_PeekFront();
    int Q_PeekRear();
    void clear();
    void autoSave();

public:
    QUEUE();
    QUEUE(const string& file);
    ~QUEUE();

    QUEUE(const QUEUE&) = delete;
    QUEUE& operator=(const QUEUE&) = delete;

    void QPUSH(int value);
    int QPOP();
    void QPRINT();
    int QPEEK_FRONT();
    int QPEEK_REAR();
    int QSIZE();
    bool QEMPTY();
    
    void textSerialize(const string& filename);
    void textDeserialize(const string& filename);
    void binarySave(const string& filename);
    void binaryLoad(const string& filename);
};

#endif
