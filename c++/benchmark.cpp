#include <iostream>
#include <chrono>
#include <string>
#include <iomanip>
#include "f.h"
#include "l.h"
#include "s.h"
#include "q.h"
#include "t.h"
#include "m.h"

using namespace std;
using namespace chrono;

struct Result {
    string name;
    long long time;
    int operations;
};

class Benchmark {
public:
    static Result testFNODE() {
        FNODE list;
        auto start = high_resolution_clock::now();
        
        for(int i = 0; i < 1000; i++) {
            list.FPUSH("test_" + to_string(i));
        }
        for(int i = 0; i < 500; i++) {
            list.FPOP();
        }
        
        auto end = high_resolution_clock::now();
        return {"FNODE", duration_cast<microseconds>(end - start).count(), 1500};
    }

    static Result testLNODE() {
        LNODE list;
        auto start = high_resolution_clock::now();
        
        for(int i = 0; i < 1000; i++) {
            list.LPUSH("test_" + to_string(i));
        }
        for(int i = 0; i < 500; i++) {
            list.LPOP();
        }
        
        auto end = high_resolution_clock::now();
        return {"LNODE", duration_cast<microseconds>(end - start).count(), 1500};
    }

    static Result testSTACK() {
        STACK stack;
        auto start = high_resolution_clock::now();
        
        for(int i = 0; i < 5000; i++) {
            stack.SPUSH(i);
        }
        for(int i = 0; i < 2500; i++) {
            stack.SPOP();
        }
        
        auto end = high_resolution_clock::now();
        return {"STACK", duration_cast<microseconds>(end - start).count(), 7500};
    }

    static Result testQUEUE() {
        QUEUE queue;
        auto start = high_resolution_clock::now();
        
        for(int i = 0; i < 5000; i++) {
            queue.QPUSH(i);
        }
        for(int i = 0; i < 2500; i++) {
            queue.QPOP();
        }
        
        auto end = high_resolution_clock::now();
        return {"QUEUE", duration_cast<microseconds>(end - start).count(), 7500};
    }

    static Result testTREE() {
        TREE tree;
        auto start = high_resolution_clock::now();
        
        for(int i = 0; i < 1000; i++) {
            tree.TINSERT(i);
        }
        for(int i = 0; i < 500; i++) {
            tree.TDELETE(i * 2);
        }
        
        auto end = high_resolution_clock::now();
        return {"TREE", duration_cast<microseconds>(end - start).count(), 1500};
    }

    static Result testARRAY() {
        ARRAY arr;
        auto start = high_resolution_clock::now();
        
        for(int i = 0; i < 2000; i++) {
            arr.APUSH(i);
        }
        for(int i = 0; i < 500; i++) {
            arr.AREMOVE(i);
        }
        
        auto end = high_resolution_clock::now();
        return {"ARRAY", duration_cast<microseconds>(end - start).count(), 2500};
    }

    static void runAll() {
        cout << "Запуск бенчмарков...\n" << endl;
        
        vector<Result> results = {
            testFNODE(),
            testLNODE(), 
            testSTACK(),
            testQUEUE(),
            testTREE(),
            testARRAY()
        };

        cout << "Структура     | Время (μs) | Операции" << endl;
        cout << "--------------|------------|----------" << endl;
        
        for(const auto& result : results) {
            cout << left << setw(12) << result.name << " | " 
                 << right << setw(9) << result.time << " | " 
                 << setw(8) << result.operations << endl;
        }
        
        cout << "\n Все тесты завершены" << endl;
    }
};

int main() {
    Benchmark::runAll();
    return 0;
}
