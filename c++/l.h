#ifndef L_H
#define L_H

#include <string>
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

class LNODE {
private:
    struct LNode {
        string person;
        LNode* next;
        LNode* prev;
        LNode(const string& value);
    };

    LNode* head;
    LNode* tail;
    int size;
    string filename;
    
    LNode* findNodeByValue(const string& value);
    LNode* getNodeAt(int index);
    void clear();
    void autoSave();

public:
    LNODE();
    LNODE(const string& file);
    ~LNODE();
    void LPUSH(const string& value);
    void LPUSH_FRONT(const string& value);
    string LPOP();
    string LPOP_FRONT();
    string LGET(int index);
    void LINSERT_AFTER(const string& target, const string& value);
    void LINSERT_BEFORE(const string& target, const string& value);
    void LDELETE(const string& value);
    void LDELETE_AT(int index);
    void LDELETE_AFTER(const string& target);
    void LDELETE_BEFORE(const string& target);
    int LSIZE();
    void LPRINT_FORWARD();
    void LPRINT_BACKWARD();
    string LREAD_FIRST();
    string LREAD_LAST();
    string LREAD_BY_INDEX(int index);
    
    void textSerialize(const string& filename);
    void textDeserialize(const string& filename);
    void binarySave(const string& filename);
    void binaryLoad(const string& filename);
};

#endif
