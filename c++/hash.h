#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <fstream>
#include <sstream>

// Utility functions
int stringLength(const char* str);
bool stringCompare(const char* str1, const char* str2);
void stringCopy(char* dest, const char* src);
char* stringDuplicate(const char* str);
bool splitString(const char* str, char*& part1, char*& part2, char delimiter);

class DoubleHashTable {
private:
    struct HashItem {
        char* key;
        char* value;
        bool occupied;
        bool deleted;

        HashItem();
        ~HashItem();
        void clear();
        void set(const char* k, const char* v);
    };

    HashItem* table;
    int capacity;
    int size;

    void copyString(char*& dest, const char* src);
    int hash1(const char* key) const;
    int hash2(const char* key) const;
    std::string escapeString(const char* str) const;
    std::string unescapeString(const std::string& str) const;

public:
    static const int DEFAULT_CAPACITY = 100;

    DoubleHashTable(int cap = DEFAULT_CAPACITY);
    ~DoubleHashTable();
    DoubleHashTable(const DoubleHashTable& other);
    DoubleHashTable& operator=(const DoubleHashTable& other);

    bool insert(const char* key, const char* value);
    const char* search(const char* key) const;
    bool remove(const char* key);
    bool contains(const char* key) const;
    void print(const char* tableName = nullptr) const;
    void clear();
    int getSize() const { return size; }
    int getCapacity() const { return capacity; }

    void serializeToStream(std::ostream& os) const;
    void deserializeFromStream(std::istream& is);
    void serializeToTextStream(std::ostream& os) const;
    void deserializeFromTextStream(std::istream& is);
};

class CuckooHashTable {
private:
    struct HashItem {
        char* key;
        char* value;
        bool occupied;

        HashItem();
        ~HashItem();
        void clear();
        void set(const char* k, const char* v);
    };

    HashItem* table1;
    HashItem* table2;
    int capacity;
    int size;
    static const int MAX_RETRIES = 100;

    void copyString(char*& dest, const char* src);
    int hash1(const char* key) const;
    int hash2(const char* key) const;
    bool insertHelper(const char* key, const char* value, int retries);
    std::string escapeString(const char* str) const;
    std::string unescapeString(const std::string& str) const;

public:
    static const int DEFAULT_CAPACITY = 100;

    CuckooHashTable(int cap = DEFAULT_CAPACITY);
    ~CuckooHashTable();
    CuckooHashTable(const CuckooHashTable& other);
    CuckooHashTable& operator=(const CuckooHashTable& other);

    bool insert(const char* key, const char* value);
    const char* search(const char* key) const;
    bool remove(const char* key);
    bool contains(const char* key) const;
    void print(const char* tableName = nullptr) const;
    void clear();
    int getSize() const { return size; }
    int getCapacity() const { return capacity; }

    void serializeToStream(std::ostream& os) const;
    void deserializeFromStream(std::istream& is);
    void serializeToTextStream(std::ostream& os) const;
    void deserializeFromTextStream(std::istream& is);
};

class HASH {
private:
    DoubleHashTable* doubleTable;
    CuckooHashTable* cuckooTable;
    char* filename;

    void copyString(char*& dest, const char* src);
    void setFilename(const char* file);
    void autoSave();

public:
    HASH();
    HASH(const char* file);
    ~HASH();
    HASH(const HASH& other);
    HASH& operator=(const HASH& other);

    // Double Hashing methods
    bool doubleInsert(const char* key, const char* value);
    const char* doubleSearch(const char* key) const;
    bool doubleRemove(const char* key);
    void doublePrint(const char* tableName = nullptr) const;
    int doubleSize() const;

    // Cuckoo Hashing methods
    bool cuckooInsert(const char* key, const char* value);
    const char* cuckooSearch(const char* key) const;
    bool cuckooRemove(const char* key);
    void cuckooPrint(const char* tableName = nullptr) const;
    int cuckooSize() const;

    // Common methods
    void clear();
    void printStats() const;

    // File operations
    void textSerialize(const char* filename);
    void textDeserialize(const char* filename);
    void binarySave(const char* filename);
    void binaryLoad(const char* filename);
};

#endif
