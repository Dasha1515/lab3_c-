#define BOOST_TEST_MODULE ARRAY_Test
#include <boost/test/included/unit_test.hpp>
#include <stdexcept>
#include "m.h"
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

BOOST_AUTO_TEST_SUITE(ARRAY_Tests)

// Тест конструктора по умолчанию
BOOST_AUTO_TEST_CASE(Constructor) {
    ARRAY arr;
    BOOST_CHECK(arr.ASIZE() == 0); //выполняется проверка что созданный массив пуст
    BOOST_CHECK(arr.ACAPACITY() == 0); //выполняется проверка начальной вместимости
    BOOST_CHECK(arr.AEMPTY() == true); //выполняется проверка метода AEMPTY
}

// Тест добавления элементов в конец массива
BOOST_AUTO_TEST_CASE(APUSH) {
    ARRAY arr;
    arr.APUSH(10); //выполняется добавление первого элемента
    BOOST_CHECK(arr.ASIZE() == 1); //выполняется проверка размера после добавления
    BOOST_CHECK(arr.AEMPTY() == false); //выполняется проверка что массив не пуст
    
    arr.APUSH(20); //выполняется добавление второго элемента
    arr.APUSH(30); //выполняется добавление третьего элемента
    BOOST_CHECK(arr.ASIZE() == 3); //выполняется проверка общего размера
}

// Тест вставки элементов по индексу
BOOST_AUTO_TEST_CASE(AINSERT) {
    ARRAY arr;
    arr.APUSH(10);
    arr.APUSH(30);
    
    arr.AINSERT(1, 20); //выполняется вставка в середину массива
    BOOST_CHECK(arr.ASIZE() == 3); //выполняется проверка размера после вставки
    
    arr.AINSERT(0, 5); //выполняется вставка в начало массива
    BOOST_CHECK(arr.ASIZE() == 4);
    
    arr.AINSERT(4, 40); //выполняется вставка в конец массива
    BOOST_CHECK_THROW(arr.AINSERT(10, 100), out_of_range); //выполняется проверка исключения при неверном индексе
}

// Тест изменения существующих элементов
BOOST_AUTO_TEST_CASE(ASET) {
    ARRAY arr;
    arr.APUSH(10);
    arr.APUSH(20);
    
    arr.ASET(0, 100); //выполняется изменение элемента по корректному индексу
    BOOST_CHECK_THROW(arr.ASET(5, 100), out_of_range); //выполняется проверка исключения при неверном индексе
}

// Тест удаления элементов по индексу
BOOST_AUTO_TEST_CASE(AREMOVE) {
    ARRAY arr;
    arr.APUSH(10);
    arr.APUSH(20);
    arr.APUSH(30);
    
    arr.AREMOVE(1); //выполняется удаление из середины массива
    BOOST_CHECK(arr.ASIZE() == 2); //выполняется проверка размера после удаления
    
    arr.AREMOVE(0); //выполняется удаление из начала массива
    BOOST_CHECK(arr.ASIZE() == 1);
    BOOST_CHECK_THROW(arr.AREMOVE(5), out_of_range); //выполняется проверка исключения при неверном индексе
}

// Тест динамического изменения вместимости массива
BOOST_AUTO_TEST_CASE(ACAPACITY) {
    ARRAY arr;
    BOOST_CHECK(arr.ACAPACITY() == 0); //выполняется проверка начальной вместимости
    
    arr.APUSH(10); //выполняется добавление первого элемента
    BOOST_CHECK(arr.ACAPACITY() >= 1); //выполняется проверка что вместимость увеличилась
    
    for (int i = 0; i < 10; i++) {
        arr.APUSH(i); //выполняется добавление множества элементов
    }
    BOOST_CHECK(arr.ACAPACITY() >= 11); //выполняется проверка что вместимость адаптировалась под размер
}

// Тест очистки массива
BOOST_AUTO_TEST_CASE(ACLEAR) {
    ARRAY arr;
    arr.APUSH(10);
    arr.APUSH(20);
    arr.APUSH(30);
    
    BOOST_CHECK(arr.ASIZE() == 3); //выполняется проверка начального размера
    arr.ACLEAR(); //выполняется очистка массива
    BOOST_CHECK(arr.ASIZE() == 0); //выполняется проверка что массив пуст
    BOOST_CHECK(arr.AEMPTY() == true);
    BOOST_CHECK(arr.ACAPACITY() == 0); //выполняется проверка что вместимость сброшена
}

// Тест вывода массива
BOOST_AUTO_TEST_CASE(APRINT) {
    OutputRedirect redirect;
    ARRAY arr;
    arr.APRINT(); //выполняется вывод пустого массива
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("[]") != string::npos); //выполняется проверка вывода пустого массива
    
    redirect.clear();
    arr.APUSH(1);
    arr.APUSH(2);
    arr.APUSH(3);
    arr.APRINT(); //выполняется вывод непустого массива
    output = redirect.getOutput();
    BOOST_CHECK(output.find("1") != string::npos); //выполняется проверка наличия элементов в выводе
    BOOST_CHECK(output.find("2") != string::npos);
    BOOST_CHECK(output.find("3") != string::npos);
}

// Тест корректности работы деструктора
BOOST_AUTO_TEST_CASE(Destructor) {
    ARRAY* arr = new ARRAY();
    arr->APUSH(10);
    arr->APUSH(20);
    delete arr; //выполняется проверка что деструктор не вызывает ошибок
}

// Тест производительности с большим количеством элементов
BOOST_AUTO_TEST_CASE(StressTest) {
    ARRAY arr;
    for (int i = 0; i < 1000; i++) {
        arr.APUSH(i); //выполняется добавление 1000 элементов
    }
    BOOST_CHECK(arr.ASIZE() == 1000); //выполняется проверка корректного размера
    
    arr.ACLEAR(); //выполняется очистка массива
    BOOST_CHECK(arr.ASIZE() == 0); //выполняется проверка что массив пуст
}

// Тест текстовой сериализации и десериализации
BOOST_AUTO_TEST_CASE(TextSerialize_Deserialize) {
    const string filename = "test_text_serialize_array.txt";
    
    ARRAY arr1;
    arr1.APUSH(10);
    arr1.APUSH(20);
    arr1.APUSH(30);
    
    arr1.textSerialize(filename); //выполняется сохранение в текстовый файл
    
    ARRAY arr2;
    arr2.textDeserialize(filename); //выполняется загрузка из текстового файла
    
    BOOST_CHECK(arr2.ASIZE() == 3); //выполняется проверка корректности сериализации

    remove(filename.c_str()); //выполняется очистка тестового файла
}

// Тест бинарной сериализации и десериализации
BOOST_AUTO_TEST_CASE(BinarySerialize_Deserialize) {
    const string filename = "test_binary_serialize_array.bin";
    
    ARRAY arr1;
    arr1.APUSH(100);
    arr1.APUSH(200);
    arr1.APUSH(300);
    
    arr1.binarySave(filename); //выполняется сохранение в бинарный файл
    
    ARRAY arr2;
    arr2.binaryLoad(filename); //выполняется загрузка из бинарного файла
    
    BOOST_CHECK(arr2.ASIZE() == 3); //выполняется проверка корректности бинарной сериализации

    remove(filename.c_str()); //выполняется очистка тестового файла
}

BOOST_AUTO_TEST_SUITE_END()
