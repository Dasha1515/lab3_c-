#define BOOST_TEST_MODULE LNODE_Test
#include <boost/test/included/unit_test.hpp>
#include "l.h"
#include <sstream>
#include <iostream>
#include <fstream>

using namespace std;

// Вспомогательный класс для перенаправления вывода
struct OutputRedirect {
    stringstream buffer;
    streambuf* old_cout;
    
    OutputRedirect() {
        old_cout = cout.rdbuf(buffer.rdbuf()); //выполняется перенаправление вывода cout в stringstream
    }
    
    ~OutputRedirect() {
        cout.rdbuf(old_cout); //выполняется восстановление оригинального буфера вывода
    }
    
    string getOutput() {
        return buffer.str();
    }
    
    void clear() {
        buffer.str("");
        buffer.clear();
    }
};

BOOST_AUTO_TEST_SUITE(LNODE_Tests)

// Тест конструктора по умолчанию
BOOST_AUTO_TEST_CASE(Constructor) {
    LNODE list;
    BOOST_CHECK(list.LSIZE() == 0); //выполняется проверка что созданный двусвязный список пуст
}

// Тест добавления элементов и проверки размера
BOOST_AUTO_TEST_CASE(LPUSH_And_LSIZE) {
    LNODE list;
    list.LPUSH("first");
    BOOST_CHECK(list.LSIZE() == 1); //выполняется проверка корректности подсчета размера
    BOOST_CHECK(list.LREAD_FIRST() == "first"); //выполняется проверка первого элемента
    BOOST_CHECK(list.LREAD_LAST() == "first"); //выполняется проверка последнего элемента
    
    list.LPUSH("second");
    BOOST_CHECK(list.LSIZE() == 2);
    BOOST_CHECK(list.LREAD_LAST() == "second"); //выполняется проверка что новый элемент добавлен в конец
}

// Тест добавления элементов в начало списка
BOOST_AUTO_TEST_CASE(LPUSH_FRONT) {
    LNODE list;
    list.LPUSH_FRONT("B");
    list.LPUSH_FRONT("A");
    
    BOOST_CHECK(list.LSIZE() == 2);
    BOOST_CHECK(list.LREAD_FIRST() == "A"); //выполняется проверка что элементы добавились в начало
    BOOST_CHECK(list.LREAD_LAST() == "B");
}

// Тест извлечения элементов с конца
BOOST_AUTO_TEST_CASE(LPOP) {
    LNODE list;
    list.LPUSH("A");
    list.LPUSH("B");
    list.LPUSH("C");
    
    BOOST_CHECK(list.LPOP() == "C"); //выполняется проверка извлечения с конца
    BOOST_CHECK(list.LSIZE() == 2);
    BOOST_CHECK(list.LPOP() == "B");
    BOOST_CHECK(list.LPOP() == "A");
    BOOST_CHECK(list.LPOP() == ""); //выполняется проверка поведения при извлечении из пустого списка
}

// Тест извлечения элементов из начала
BOOST_AUTO_TEST_CASE(LPOP_FRONT) {
    LNODE list;
    list.LPUSH("A");
    list.LPUSH("B");
    
    BOOST_CHECK(list.LPOP_FRONT() == "A"); //выполняется проверка извлечения из начала
    BOOST_CHECK(list.LSIZE() == 1);
    BOOST_CHECK(list.LPOP_FRONT() == "B");
    BOOST_CHECK(list.LPOP_FRONT() == ""); //выполняется проверка поведения при извлечении из пустого списка
}

// Тест получения элементов по индексу
BOOST_AUTO_TEST_CASE(LGET) {
    LNODE list;
    list.LPUSH("A");
    list.LPUSH("B");
    list.LPUSH("C");
    
    BOOST_CHECK(list.LGET(0) == "A"); //выполняется проверка доступа по корректным индексам
    BOOST_CHECK(list.LGET(1) == "B");
    BOOST_CHECK(list.LGET(2) == "C");
    BOOST_CHECK(list.LGET(-1) == ""); //выполняется проверка обработки неверных индексов
    BOOST_CHECK(list.LGET(5) == "");
}

// Тест вставки после указанного элемента
BOOST_AUTO_TEST_CASE(LINSERT_AFTER) {
    LNODE list;
    list.LPUSH("A");
    list.LPUSH("C");
    
    list.LINSERT_AFTER("A", "B"); //выполняется вставка после существующего элемента
    BOOST_CHECK(list.LSIZE() == 3);
    BOOST_CHECK(list.LGET(1) == "B"); //выполняется проверка корректности вставки
    
    list.LINSERT_AFTER("X", "Y"); //выполняется попытка вставки после несуществующего элемента
    BOOST_CHECK(list.LSIZE() == 3); //выполняется проверка что размер не изменился
}

// Тест вставки перед указанным элементом
BOOST_AUTO_TEST_CASE(LINSERT_BEFORE) {
    LNODE list;
    list.LPUSH("B");
    list.LPUSH("C");
    
    list.LINSERT_BEFORE("B", "A"); //выполняется вставка перед существующим элементом
    BOOST_CHECK(list.LSIZE() == 3);
    BOOST_CHECK(list.LGET(0) == "A"); //выполняется проверка корректности вставки в начало
    
    list.LINSERT_BEFORE("C", "X"); //выполняется вставка перед последним элементом
    BOOST_CHECK(list.LGET(2) == "X"); //выполняется проверка корректности вставки в середину
}

// Тест удаления элемента по значению
BOOST_AUTO_TEST_CASE(LDELETE) {
    LNODE list;
    list.LPUSH("A");
    list.LPUSH("B");
    list.LPUSH("C");
    list.LPUSH("B"); //добавление дубликата
    
    list.LDELETE("B"); //выполняется удаление первого найденного элемента
    BOOST_CHECK(list.LSIZE() == 2);
    BOOST_CHECK(list.LGET(0) == "A"); //выполняется проверка корректности удаления
    BOOST_CHECK(list.LGET(1) == "C");
}

// Тест удаления элемента по индексу
BOOST_AUTO_TEST_CASE(LDELETE_AT) {
    LNODE list;
    list.LPUSH("A");
    list.LPUSH("B");
    list.LPUSH("C");
    
    list.LDELETE_AT(1); //выполняется удаление по индексу
    BOOST_CHECK(list.LSIZE() == 2);
    BOOST_CHECK(list.LGET(0) == "A"); //выполняется проверка корректности удаления
    BOOST_CHECK(list.LGET(1) == "C");
    
    list.LDELETE_AT(5); //выполняется попытка удаления по неверному индексу
    BOOST_CHECK(list.LSIZE() == 2); //выполняется проверка что размер не изменился
}

// Тест удаления элемента после указанного
BOOST_AUTO_TEST_CASE(LDELETE_AFTER) {
    LNODE list;
    list.LPUSH("A");
    list.LPUSH("B");
    list.LPUSH("C");
    
    list.LDELETE_AFTER("A"); //выполняется удаление после существующего элемента
    BOOST_CHECK(list.LSIZE() == 2);
    BOOST_CHECK(list.LGET(0) == "A"); //выполняется проверка корректности удаления
    BOOST_CHECK(list.LGET(1) == "C");
    
    list.LDELETE_AFTER("X"); //выполняется попытка удаления после несуществующего элемента
    BOOST_CHECK(list.LSIZE() == 2); //выполняется проверка что размер не изменился
}

// Тест удаления элемента перед указанным
BOOST_AUTO_TEST_CASE(LDELETE_BEFORE) {
    LNODE list;
    list.LPUSH("A");
    list.LPUSH("B");
    list.LPUSH("C");
    
    list.LDELETE_BEFORE("C"); //выполняется удаление перед существующим элементом
    BOOST_CHECK(list.LSIZE() == 2);
    BOOST_CHECK(list.LGET(0) == "A"); //выполняется проверка корректности удаления
    BOOST_CHECK(list.LGET(1) == "C");
    
    list.LDELETE_BEFORE("X"); //выполняется попытка удаления перед несуществующим элементом
    BOOST_CHECK(list.LSIZE() == 2); //выполняется проверка что размер не изменился
}

// Тест вывода списка в прямом направлении
BOOST_AUTO_TEST_CASE(LPRINT_FORWARD) {
    OutputRedirect redirect;
    LNODE list;
    list.LPRINT_FORWARD();
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("Список пуст") != string::npos); //выполняется проверка вывода пустого списка
    
    redirect.clear();
    list.LPUSH("A");
    list.LPUSH("B");
    list.LPUSH("C");
    list.LPRINT_FORWARD();
    output = redirect.getOutput();
    BOOST_CHECK(output.find("A") != string::npos); //выполняется проверка вывода непустого списка
    BOOST_CHECK(output.find("B") != string::npos);
    BOOST_CHECK(output.find("C") != string::npos);
}

// Тест вывода списка в обратном направлении
BOOST_AUTO_TEST_CASE(LPRINT_BACKWARD) {
    OutputRedirect redirect;
    LNODE list;
    list.LPRINT_BACKWARD();
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("Список пуст") != string::npos); //выполняется проверка вывода пустого списка
    
    redirect.clear();
    list.LPUSH("A");
    list.LPUSH("B");
    list.LPUSH("C");
    list.LPRINT_BACKWARD();
    output = redirect.getOutput();
    BOOST_CHECK(output.find("A") != string::npos); //выполняется проверка обратного вывода
    BOOST_CHECK(output.find("B") != string::npos);
    BOOST_CHECK(output.find("C") != string::npos);
}

// Тест операций чтения элементов
BOOST_AUTO_TEST_CASE(LREAD_Operations) {
    LNODE list;
    list.LPUSH("A");
    list.LPUSH("B");
    
    BOOST_CHECK(list.LREAD_FIRST() == "A"); //выполняется проверка чтения первого элемента
    BOOST_CHECK(list.LREAD_LAST() == "B"); //выполняется проверка чтения последнего элемента
    BOOST_CHECK(list.LREAD_BY_INDEX(0) == "A"); //выполняется проверка чтения по индексу
    BOOST_CHECK(list.LREAD_BY_INDEX(1) == "B");
    BOOST_CHECK(list.LREAD_BY_INDEX(5) == ""); //выполняется проверка чтения по неверному индексу
}

// Тест корректности работы деструктора
BOOST_AUTO_TEST_CASE(Destructor) {
    LNODE* list = new LNODE();
    list->LPUSH("A");
    list->LPUSH("B");
    delete list; //выполняется проверка что деструктор не вызывает ошибок
}

// Тест текстовой сериализации и десериализации
BOOST_AUTO_TEST_CASE(TextSerialize_Deserialize) {
    const string filename = "test_serialize_deserialize.txt";
    
    LNODE list1;
    list1.LPUSH("One");
    list1.LPUSH("Two");
    list1.LPUSH("Three");
    
    list1.textSerialize(filename); //выполняется сохранение в текстовый файл
    
    LNODE list2;
    list2.textDeserialize(filename); //выполняется загрузка из текстового файла
    
    BOOST_CHECK(list2.LSIZE() == 3); //выполняется проверка корректности сериализации
    BOOST_CHECK(list2.LREAD_FIRST() == "One");
    BOOST_CHECK(list2.LGET(1) == "Two");
    BOOST_CHECK(list2.LREAD_LAST() == "Three");
    
    remove(filename.c_str()); //выполняется очистка тестового файла
}

// Тест бинарной сериализации и десериализации
BOOST_AUTO_TEST_CASE(BinarySerialize_Deserialize) {
    const string filename = "test_binary_serialize.bin";
    
    LNODE list1;
    list1.LPUSH("Alpha");
    list1.LPUSH("Beta");
    list1.LPUSH("Gamma");
    
    list1.binarySave(filename); //выполняется сохранение в бинарный файл
    
    LNODE list2;
    list2.binaryLoad(filename); //выполняется загрузка из бинарного файла
    
    BOOST_CHECK(list2.LSIZE() == 3); //выполняется проверка корректности бинарной сериализации
    BOOST_CHECK(list2.LREAD_FIRST() == "Alpha");
    BOOST_CHECK(list2.LGET(1) == "Beta");
    BOOST_CHECK(list2.LREAD_LAST() == "Gamma");
    
    remove(filename.c_str()); //выполняется очистка тестового файла
}

BOOST_AUTO_TEST_SUITE_END()
