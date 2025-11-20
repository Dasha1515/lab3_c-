#ifndef M_H
#define M_H

#include <string>
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <vector>

using namespace std;

class ARRAY {
private:
    struct DynamicArray {
        int* data;
        int capacity;
        int size;
        DynamicArray();
        ~DynamicArray();
    };

    DynamicArray* array;
    string filename;
    
    void increaseCapacity();
    void A_AddToEnd(int value);
    void A_AddAtIndex(int index, int value);
    int A_GetElement(int index);
    void A_RemoveAtIndex(int index);
    void A_ChangeElement(int index, int value);
    void A_Print();
    void clear();
    void autoSave();

public:
    ARRAY();
    ARRAY(const string& file);
    ~ARRAY();

    ARRAY(const ARRAY&) = delete;
    ARRAY& operator=(const ARRAY&) = delete;

    void APUSH(int value);
    void AINSERT(int index, int value);
    int AGET(int index);
    void AREMOVE(int index);
    void ASET(int index, int value);
    void APRINT();
    int ASIZE();
    int ACAPACITY();
    bool AEMPTY();
    void ACLEAR();
    
    void textSerialize(const string& filename);
    void textDeserialize(const string& filename);
    void binarySave(const string& filename);
    void binaryLoad(const string& filename);
};

#endif
