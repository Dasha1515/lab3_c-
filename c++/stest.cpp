#define BOOST_TEST_MODULE STACK_Test
#include <boost/test/included/unit_test.hpp>
#include <stdexcept>
#include "s.h"
#include <sstream>
#include <iostream>
#include <fstream>

using namespace std;

struct OutputRedirect {
    stringstream buffer;
    streambuf* old_cout;
    
    OutputRedirect() {
        old_cout = cout.rdbuf(buffer.rdbuf()); //выполняется перенаправление вывода
    }
    
    ~OutputRedirect() {
        cout.rdbuf(old_cout);
    }
    
    string getOutput() {
        return buffer.str();
    }
    
    void clear() {
        buffer.str("");
        buffer.clear();
    }
};

BOOST_AUTO_TEST_SUITE(STACK_Tests)

BOOST_AUTO_TEST_CASE(Constructor) {
    STACK stack;
    BOOST_CHECK_EQUAL(stack.SSIZE(), 0); //выполняется проверка пустого стека
    BOOST_CHECK(stack.SEMPTY() == true);
}

BOOST_AUTO_TEST_CASE(SPUSH_And_SSIZE) {
    STACK stack;
    stack.SPUSH(10);
    BOOST_CHECK_EQUAL(stack.SSIZE(), 1); //выполняется проверка размера после добавления
    BOOST_CHECK(stack.SEMPTY() == false);
    
    stack.SPUSH(20);
    BOOST_CHECK_EQUAL(stack.SSIZE(), 2);
}

BOOST_AUTO_TEST_CASE(SPOP) {
    STACK stack;
    stack.SPUSH(10);
    stack.SPUSH(20);
    stack.SPUSH(30);
    
    BOOST_CHECK_EQUAL(stack.SPOP(), 30); //выполняется проверка порядка LIFO
    BOOST_CHECK_EQUAL(stack.SSIZE(), 2);
    BOOST_CHECK_EQUAL(stack.SPOP(), 20);
    BOOST_CHECK_EQUAL(stack.SPOP(), 10);
    BOOST_CHECK_EQUAL(stack.SSIZE(), 0);
    
    BOOST_CHECK_THROW(stack.SPOP(), runtime_error); //выполняется проверка исключения
}

BOOST_AUTO_TEST_CASE(SPEEK) {
    STACK stack;
    stack.SPUSH(10);
    BOOST_CHECK_EQUAL(stack.SPEEK(), 10); //выполняется проверка просмотра без извлечения
    
    stack.SPUSH(20);
    BOOST_CHECK_EQUAL(stack.SPEEK(), 20);
    
    stack.SPOP();
    BOOST_CHECK_EQUAL(stack.SPEEK(), 10);
    
    STACK emptyStack;
    BOOST_CHECK_THROW(emptyStack.SPEEK(), runtime_error);
}

BOOST_AUTO_TEST_CASE(SEMPTY) {
    STACK stack;
    BOOST_CHECK(stack.SEMPTY() == true);
    
    stack.SPUSH(42);
    BOOST_CHECK(stack.SEMPTY() == false);
    
    stack.SPOP();
    BOOST_CHECK(stack.SEMPTY() == true);
}

BOOST_AUTO_TEST_CASE(SPRINT) {
    OutputRedirect redirect;
    STACK stack;
    stack.SPRINT();
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("Стек пуст") != string::npos); //выполняется проверка вывода
    
    redirect.clear();
    stack.SPUSH(1);
    stack.SPUSH(2);
    stack.SPUSH(3);
    stack.SPRINT();
    output = redirect.getOutput();
    BOOST_CHECK(output.find("1") != string::npos);
    BOOST_CHECK(output.find("2") != string::npos);
    BOOST_CHECK(output.find("3") != string::npos);
}

BOOST_AUTO_TEST_CASE(MultipleInstances) {
    STACK stack1;
    stack1.SPUSH(100);
    
    STACK stack2;
    stack2.SPUSH(200);
    
    BOOST_CHECK_EQUAL(stack1.SPOP(), 100);
    BOOST_CHECK_EQUAL(stack2.SPOP(), 200);
}

BOOST_AUTO_TEST_CASE(Destructor) {
    STACK* stack = new STACK();
    stack->SPUSH(10);
    stack->SPUSH(20);
    delete stack; //выполняется проверка деструктора
}

BOOST_AUTO_TEST_CASE(StressTest) {
    STACK stack;
    for (int i = 0; i < 1000; i++) {
        stack.SPUSH(i); //выполняется нагрузочное тестирование
    }
    BOOST_CHECK_EQUAL(stack.SSIZE(), 1000);
    
    for (int i = 999; i >= 0; i--) {
        BOOST_CHECK_EQUAL(stack.SPOP(), i); //выполняется проверка порядка LIFO
    }
    BOOST_CHECK(stack.SEMPTY() == true);
}

BOOST_AUTO_TEST_CASE(AutoSave_WithFile) {
    const string filename = "test_autosave_stack.txt";
    
    remove(filename.c_str());
    
    STACK stack1(filename);
    stack1.SPUSH(10);
    stack1.SPUSH(20);
    stack1.SPUSH(30);
    
    ifstream file1(filename);
    BOOST_CHECK(file1.is_open() == true); //выполняется проверка создания файла
    file1.close();
    
    STACK stack2(filename);
    
    BOOST_CHECK_EQUAL(stack2.SSIZE(), 3); //выполняется проверка автосохранения
    BOOST_CHECK_EQUAL(stack2.SPOP(), 30);
    BOOST_CHECK_EQUAL(stack2.SPOP(), 20);
    BOOST_CHECK_EQUAL(stack2.SPOP(), 10);
    
    remove(filename.c_str());
}

BOOST_AUTO_TEST_CASE(AutoSave_WithoutFile) {
    STACK stack;
    stack.SPUSH(5);
    stack.SPUSH(15);
    
    BOOST_CHECK_EQUAL(stack.SSIZE(), 2);
    BOOST_CHECK_EQUAL(stack.SPOP(), 15);
    BOOST_CHECK_EQUAL(stack.SPOP(), 5);
}

BOOST_AUTO_TEST_CASE(AutoSave_AfterOperations) {
    const string filename = "test_ops_stack.txt";
    
    remove(filename.c_str());
    
    STACK stack1(filename);
    stack1.SPUSH(100);
    stack1.SPUSH(200);
    stack1.SPOP();
    stack1.SPUSH(300);
    
    BOOST_CHECK_EQUAL(stack1.SSIZE(), 2);
    BOOST_CHECK_EQUAL(stack1.SPOP(), 300);
    BOOST_CHECK_EQUAL(stack1.SPOP(), 100);
    
    STACK stack2(filename);
    BOOST_CHECK_EQUAL(stack2.SSIZE(), 0); //выполняется проверка состояния после операций
    BOOST_CHECK(stack2.SEMPTY() == true);
    
    remove(filename.c_str());
}

BOOST_AUTO_TEST_CASE(AutoSave_CheckFileContent) {
    const string filename = "test_file_content.txt";
    
    remove(filename.c_str());
    
    STACK stack1(filename);
    stack1.SPUSH(100);
    stack1.SPUSH(200);
    stack1.SPOP();
    stack1.SPUSH(300);
    
    ifstream file(filename);
    BOOST_CHECK(file.is_open() == true);
    
    int value1, value2;
    file >> value1 >> value2;
    file.close();
    
    BOOST_CHECK_EQUAL(value1, 300); //выполняется проверка содержимого файла
    BOOST_CHECK_EQUAL(value2, 100);
    
    remove(filename.c_str());
}

BOOST_AUTO_TEST_CASE(AutoSave_EmptyFile) {
    const string filename = "test_empty_file.txt";
    
    ofstream file(filename);
    file.close();
    STACK stack(filename);
    BOOST_CHECK_EQUAL(stack.SSIZE(), 0);
    BOOST_CHECK(stack.SEMPTY() == true);
    
    stack.SPUSH(5);
    stack.SPUSH(15);
    BOOST_CHECK_EQUAL(stack.SSIZE(), 2);
    
    STACK stack2(filename);
    BOOST_CHECK_EQUAL(stack2.SSIZE(), 2); //выполняется проверка загрузки из файла
    BOOST_CHECK_EQUAL(stack2.SPOP(), 15);
    BOOST_CHECK_EQUAL(stack2.SPOP(), 5);
    
    remove(filename.c_str());
}

BOOST_AUTO_TEST_CASE(TextSerialization) {
    const string filename = "test_text_serialization.txt";
    
    remove(filename.c_str());
    STACK stack1;
    stack1.SPUSH(10);
    stack1.SPUSH(20);
    stack1.SPUSH(30);
    
    stack1.saveToTextFile(filename); //выполняется текстовое сохранение
    
    STACK stack2;
    stack2.loadFromTextFile(filename); //выполняется загрузка из текстового файла
    
    BOOST_CHECK_EQUAL(stack2.SSIZE(), 3);
    BOOST_CHECK_EQUAL(stack2.SPOP(), 30);
    BOOST_CHECK_EQUAL(stack2.SPOP(), 20);
    BOOST_CHECK_EQUAL(stack2.SPOP(), 10);
    
    remove(filename.c_str());
}

BOOST_AUTO_TEST_CASE(BinarySerialization) {
    const string filename = "test_binary_serialization.bin";
    
    remove(filename.c_str());
    
    STACK stack1;
    stack1.SPUSH(100);
    stack1.SPUSH(200);
    stack1.SPUSH(300);
    
    stack1.saveToBinaryFile(filename); //выполняется бинарное сохранение
    
    STACK stack2;
    stack2.loadFromBinaryFile(filename); //выполняется загрузка из бинарного файла
    
    BOOST_CHECK_EQUAL(stack2.SSIZE(), 3);
    BOOST_CHECK_EQUAL(stack2.SPOP(), 300);
    BOOST_CHECK_EQUAL(stack2.SPOP(), 200);
    BOOST_CHECK_EQUAL(stack2.SPOP(), 100);
    
    remove(filename.c_str());
}

BOOST_AUTO_TEST_CASE(Serialization_EmptyStack) {
    const string textFile = "test_empty_text.txt";
    const string binFile = "test_empty_bin.bin";
    
    remove(textFile.c_str());
    remove(binFile.c_str());
    
    STACK emptyStack;
    
    emptyStack.saveToTextFile(textFile);
    emptyStack.saveToBinaryFile(binFile);
    
    STACK stackFromText;
    stackFromText.loadFromTextFile(textFile);
    BOOST_CHECK(stackFromText.SEMPTY() == true); //выполняется проверка пустого стека
    BOOST_CHECK_EQUAL(stackFromText.SSIZE(), 0);
    
    STACK stackFromBin;
    stackFromBin.loadFromBinaryFile(binFile);
    BOOST_CHECK(stackFromBin.SEMPTY() == true);
    BOOST_CHECK_EQUAL(stackFromBin.SSIZE(), 0);
    
    remove(textFile.c_str());
    remove(binFile.c_str());
}

BOOST_AUTO_TEST_CASE(Serialization_FileNotFound) {
    STACK stack;
    
    BOOST_CHECK_THROW(stack.loadFromTextFile("nonexistent.txt"), runtime_error); //выполняется проверка ошибок
    BOOST_CHECK_THROW(stack.loadFromBinaryFile("nonexistent.bin"), runtime_error);
}

BOOST_AUTO_TEST_CASE(Serialization_LargeStack) {
    const string textFile = "test_large_text.txt";
    const string binFile = "test_large_bin.bin";
  
    remove(textFile.c_str());
    remove(binFile.c_str());
    
    STACK stack1;
    for (int i = 0; i < 100; i++) {
        stack1.SPUSH(i * 10); //выполняется создание большого стека
    }
    BOOST_CHECK_EQUAL(stack1.SSIZE(), 100);
    
    stack1.saveToTextFile(textFile);
    STACK stack2;
    stack2.loadFromTextFile(textFile);
    BOOST_CHECK_EQUAL(stack2.SSIZE(), 100);
    for (int i = 99; i >= 0; i--) {
        BOOST_CHECK_EQUAL(stack2.SPOP(), i * 10); //выполняется проверка порядка
    }
    
    stack1.saveToBinaryFile(binFile);
    STACK stack3;
    stack3.loadFromBinaryFile(binFile);
    BOOST_CHECK_EQUAL(stack3.SSIZE(), 100);
    for (int i = 99; i >= 0; i--) {
        BOOST_CHECK_EQUAL(stack3.SPOP(), i * 10);
    }
    
    remove(textFile.c_str());
    remove(binFile.c_str());
}

BOOST_AUTO_TEST_CASE(Serialization_MixedOperations) {
    const string filename = "test_mixed_serialization.txt";
    
    remove(filename.c_str());
    
    STACK stack1;
    stack1.SPUSH(1);
    stack1.SPUSH(2);
    stack1.SPOP(); 
    stack1.SPUSH(3);
    stack1.SPUSH(4);
    stack1.SPOP(); 
    stack1.saveToTextFile(filename); //выполняется тест со смешанными операциями
    
    STACK stack2;
    stack2.loadFromTextFile(filename);
    
    BOOST_CHECK_EQUAL(stack2.SSIZE(), 2);
    BOOST_CHECK_EQUAL(stack2.SPOP(), 3);
    BOOST_CHECK_EQUAL(stack2.SPOP(), 1);
    
    remove(filename.c_str());
}

BOOST_AUTO_TEST_SUITE_END()
