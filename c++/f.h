#ifndef F_H
#define F_H

#include <string>
#include <iostream>
#include <fstream>

using namespace std;

class FNODE {
private:
    struct FNode {
        string person;
        FNode* next;
        FNode(const string& value);
    };

    FNode* head;
    int size;
    string filename;
    FNode* findNodeByValue(const string& value);
    FNode* getNodeAt(int index);
    void clear();
    void autoSave();

public:
    FNODE();
    FNODE(const string& file);
    ~FNODE();
    void FPUSH(const string& value);
    void FPUSH_FRONT(const string& value);
    string FPOP();
    string FPOP_FRONT();
    string FGET(int index);
    void FINSERT_AFTER(const string& target, const string& value);
    void FINSERT_BEFORE(const string& target, const string& value);
    void FDELETE(const string& value);
    void FDELETE_AT(int index);
    void FDELETE_AFTER(const string& target);
    void FDELETE_BEFORE(const string& target);
    int FSIZE();
    void FPRINT();
    
    void textSerialize(const string& filename);
    void textDeserialize(const string& filename);
    void binarySave(const string& filename);
    void binaryLoad(const string& filename);
};

#endif
