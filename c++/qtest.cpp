#define BOOST_TEST_MODULE QUEUE_Test
#include <boost/test/included/unit_test.hpp>
#include <stdexcept>
#include "q.h"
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

BOOST_AUTO_TEST_SUITE(QUEUE_Tests)

// Тест конструктора по умолчанию
BOOST_AUTO_TEST_CASE(Constructor) {
    QUEUE queue;
    BOOST_CHECK(queue.QSIZE() == 0); //выполняется проверка что созданная очередь пуста
    BOOST_CHECK(queue.QEMPTY() == true); //выполняется проверка метода QEMPTY
}

// Тест добавления элементов и проверки размера
BOOST_AUTO_TEST_CASE(QPUSH_And_QSIZE) {
    QUEUE queue;
    queue.QPUSH(10); //выполняется добавление первого элемента в очередь
    BOOST_CHECK(queue.QSIZE() == 1); //выполняется проверка размера после добавления
    BOOST_CHECK(queue.QEMPTY() == false); //выполняется проверка что очередь не пуста
    
    queue.QPUSH(20); //выполняется добавление второго элемента
    BOOST_CHECK(queue.QSIZE() == 2); //выполняется проверка общего размера
}

// Тест извлечения элементов из очереди
BOOST_AUTO_TEST_CASE(QPOP) {
    QUEUE queue;
    queue.QPUSH(10);
    queue.QPUSH(20);
    queue.QPUSH(30);
    
    BOOST_CHECK(queue.QPOP() == 10); //выполняется извлечение первого элемента (FIFO)
    BOOST_CHECK(queue.QSIZE() == 2); //выполняется проверка размера после извлечения
    BOOST_CHECK(queue.QPOP() == 20); //выполняется извлечение следующего элемента
    BOOST_CHECK(queue.QPOP() == 30); //выполняется извлечение последнего элемента
    BOOST_CHECK(queue.QSIZE() == 0); //выполняется проверка что очередь пуста
    
    BOOST_CHECK_THROW(queue.QPOP(), runtime_error); //выполняется проверка исключения при извлечении из пустой очереди
}

// Тест просмотра первого элемента без извлечения
BOOST_AUTO_TEST_CASE(QPEEK_FRONT) {
    QUEUE queue;
    queue.QPUSH(10);
    BOOST_CHECK(queue.QPEEK_FRONT() == 10); //выполняется просмотр первого элемента
    
    queue.QPUSH(20);
    BOOST_CHECK(queue.QPEEK_FRONT() == 10); //выполняется проверка что первый элемент не изменился
    
    queue.QPOP();
    BOOST_CHECK(queue.QPEEK_FRONT() == 20); //выполняется проверка нового первого элемента
    
    QUEUE emptyQueue;
    BOOST_CHECK_THROW(emptyQueue.QPEEK_FRONT(), runtime_error); //выполняется проверка исключения для пустой очереди
}

// Тест просмотра последнего элемента без извлечения
BOOST_AUTO_TEST_CASE(QPEEK_REAR) {
    QUEUE queue;
    queue.QPUSH(10);
    BOOST_CHECK(queue.QPEEK_REAR() == 10); //выполняется просмотр последнего элемента
    
    queue.QPUSH(20);
    BOOST_CHECK(queue.QPEEK_REAR() == 20); //выполняется проверка что последний элемент обновился
    
    queue.QPOP();
    BOOST_CHECK(queue.QPEEK_REAR() == 20); //выполняется проверка что последний элемент остался прежним
    
    QUEUE emptyQueue;
    BOOST_CHECK_THROW(emptyQueue.QPEEK_REAR(), runtime_error); //выполняется проверка исключения для пустой очереди
}

// Тест проверки пустоты очереди
BOOST_AUTO_TEST_CASE(QEMPTY) {
    QUEUE queue;
    BOOST_CHECK(queue.QEMPTY() == true); //выполняется проверка пустой очереди
    
    queue.QPUSH(42); //выполняется добавление элемента
    BOOST_CHECK(queue.QEMPTY() == false); //выполняется проверка что очередь не пуста
    
    queue.QPOP(); //выполняется извлечение элемента
    BOOST_CHECK(queue.QEMPTY() == true); //выполняется проверка что очередь снова пуста
}

// Тест вывода содержимого очереди
BOOST_AUTO_TEST_CASE(QPRINT) {
    OutputRedirect redirect;
    QUEUE queue;
    queue.QPRINT(); //выполняется вывод пустой очереди
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("Очередь пуста") != string::npos); //выполняется проверка вывода пустой очереди
    
    redirect.clear();
    queue.QPUSH(1);
    queue.QPUSH(2);
    queue.QPUSH(3);
    queue.QPRINT(); //выполняется вывод непустой очереди
    output = redirect.getOutput();
    BOOST_CHECK(output.find("1") != string::npos); //выполняется проверка наличия элементов в выводе
    BOOST_CHECK(output.find("2") != string::npos);
    BOOST_CHECK(output.find("3") != string::npos);
}

// Тест работы с несколькими экземплярами очереди
BOOST_AUTO_TEST_CASE(MultipleInstances) {
    QUEUE queue1;
    queue1.QPUSH(100); //выполняется добавление в первую очередь
    
    QUEUE queue2;
    queue2.QPUSH(200); //выполняется добавление во вторую очередь
    
    BOOST_CHECK(queue1.QPOP() == 100); //выполняется проверка извлечения из первой очереди
    BOOST_CHECK(queue2.QPOP() == 200); //выполняется проверка извлечения из второй очереди
}

// Тест корректности работы деструктора
BOOST_AUTO_TEST_CASE(Destructor) {
    QUEUE* queue = new QUEUE();
    queue->QPUSH(10);
    queue->QPUSH(20);
    delete queue; //выполняется проверка что деструктор не вызывает ошибок
}

// Тест производительности с большим количеством элементов
BOOST_AUTO_TEST_CASE(StressTest) {
    QUEUE queue;
    for (int i = 0; i < 1000; i++) {
        queue.QPUSH(i); //выполняется добавление 1000 элементов
    }
    BOOST_CHECK(queue.QSIZE() == 1000); //выполняется проверка корректного размера
    
    for (int i = 0; i < 1000; i++) {
        BOOST_CHECK(queue.QPOP() == i); //выполняется проверка порядка извлечения (FIFO)
    }
    BOOST_CHECK(queue.QEMPTY() == true); //выполняется проверка что очередь пуста после извлечения
}

// Тест текстовой сериализации и десериализации
BOOST_AUTO_TEST_CASE(TextSerialize_Deserialize) {
    const string filename = "test_serialize_deserialize.txt";
    
    QUEUE queue1;
    queue1.QPUSH(10);
    queue1.QPUSH(20);
    queue1.QPUSH(30);
    
    queue1.textSerialize(filename); //выполняется сохранение в текстовый файл
    
    QUEUE queue2;
    queue2.textDeserialize(filename); //выполняется загрузка из текстового файла
    
    BOOST_CHECK(queue2.QSIZE() == 3); //выполняется проверка корректности сериализации
    BOOST_CHECK(queue2.QPOP() == 10); //выполняется проверка порядка элементов (FIFO)
    BOOST_CHECK(queue2.QPOP() == 20);
    BOOST_CHECK(queue2.QPOP() == 30);
    
    remove(filename.c_str()); //выполняется очистка тестового файла
}

// Тест бинарной сериализации и десериализации
BOOST_AUTO_TEST_CASE(BinarySerialize_Deserialize) {
    const string filename = "test_binary_serialize.bin";
    
    QUEUE queue1;
    queue1.QPUSH(100);
    queue1.QPUSH(200);
    queue1.QPUSH(300);
    
    queue1.binarySave(filename); //выполняется сохранение в бинарный файл
    
    QUEUE queue2;
    queue2.binaryLoad(filename); //выполняется загрузка из бинарного файла
    
    BOOST_CHECK(queue2.QSIZE() == 3); //выполняется проверка корректности бинарной сериализации
    BOOST_CHECK(queue2.QPOP() == 100); //выполняется проверка порядка элементов
    BOOST_CHECK(queue2.QPOP() == 200);
    BOOST_CHECK(queue2.QPOP() == 300);
    
    remove(filename.c_str()); //выполняется очистка тестового файла
}

BOOST_AUTO_TEST_SUITE_END()
