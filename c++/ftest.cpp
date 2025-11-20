#define BOOST_TEST_MODULE FNODE_Test
#include <boost/test/included/unit_test.hpp>
#include "f.h"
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

BOOST_AUTO_TEST_SUITE(FNODE_Tests)

// Тест конструктора по умолчанию
BOOST_AUTO_TEST_CASE(DefaultConstructor) {
    FNODE list;
    BOOST_CHECK(list.FSIZE() == 0); //выполняется проверка что созданный список пуст
}

// Тест конструктора с загрузкой из файла
BOOST_AUTO_TEST_CASE(FileConstructor) {
    const string filename = "test_constructor.txt";
    
    // Создание тестового файла с данными
    ofstream file(filename);
    file << "Alice" << endl;
    file << "Bob" << endl;
    file << "Charlie" << endl;
    file.close();
    
    FNODE list(filename); //выполняется создание списка с загрузкой из файла
    BOOST_CHECK(list.FSIZE() == 3); //выполняется проверка корректности загрузки данных
    BOOST_CHECK(list.FGET(0) == "Alice");
    BOOST_CHECK(list.FGET(1) == "Bob");
    BOOST_CHECK(list.FGET(2) == "Charlie");
    
    remove(filename.c_str()); //выполняется очистка тестового файла
}

// Тест работы с пустым файлом
BOOST_AUTO_TEST_CASE(FileConstructor_EmptyFile) {
    const string filename = "test_empty.txt";
    
    ofstream file(filename);
    file.close();
    
    FNODE list(filename);
    BOOST_CHECK(list.FSIZE() == 0); //выполняется проверка что пустой файл создает пустой список
    
    remove(filename.c_str());
}

// Тест работы с несуществующим файлом
BOOST_AUTO_TEST_CASE(FileConstructor_NonExistentFile) {
    FNODE list("nonexistent_file.txt");
    BOOST_CHECK(list.FSIZE() == 0); //выполняется проверка что несуществующий файл создает пустой список
}

// Тест добавления элементов и проверки размера
BOOST_AUTO_TEST_CASE(FPUSH_And_FSIZE) {
    FNODE list;
    list.FPUSH("first");
    list.FPUSH("second");
    list.FPUSH("third");
    BOOST_CHECK(list.FSIZE() == 3); //выполняется проверка корректности подсчета размера списка
}

// Тест добавления элементов в начало списка
BOOST_AUTO_TEST_CASE(FPUSH_FRONT) {
    FNODE list;
    list.FPUSH_FRONT("B");
    list.FPUSH_FRONT("A");
    BOOST_CHECK(list.FGET(0) == "A"); //выполняется проверка корректности добавления в начало
    BOOST_CHECK(list.FGET(1) == "B");
}

// Тест извлечения элементов с конца
BOOST_AUTO_TEST_CASE(FPOP) {
    FNODE list;
    list.FPUSH("A");
    list.FPUSH("B");
    list.FPUSH("C");
    
    BOOST_CHECK(list.FPOP() == "C"); //выполняется проверка извлечения с конца
    BOOST_CHECK(list.FSIZE() == 2);
    BOOST_CHECK(list.FPOP() == "B");
    BOOST_CHECK(list.FPOP() == "A");
    BOOST_CHECK(list.FPOP() == ""); //выполняется проверка поведения при извлечении из пустого списка
}

// Тест извлечения элементов из начала
BOOST_AUTO_TEST_CASE(FPOP_FRONT) {
    FNODE list;
    list.FPUSH("A");
    list.FPUSH("B");
    
    BOOST_CHECK(list.FPOP_FRONT() == "A"); //выполняется проверка извлечения из начала
    BOOST_CHECK(list.FPOP_FRONT() == "B");
    BOOST_CHECK(list.FPOP_FRONT() == ""); //выполняется проверка поведения при извлечении из пустого списка
}

// Тест получения элементов по индексу
BOOST_AUTO_TEST_CASE(FGET) {
    FNODE list;
    list.FPUSH("A");
    list.FPUSH("B");
    list.FPUSH("C");
    
    BOOST_CHECK(list.FGET(0) == "A"); //выполняется проверка доступа по корректным индексам
    BOOST_CHECK(list.FGET(1) == "B");
    BOOST_CHECK(list.FGET(2) == "C");
    BOOST_CHECK(list.FGET(-1) == ""); //выполняется проверка обработки неверных индексов
    BOOST_CHECK(list.FGET(5) == "");
}

// Тест вставки после указанного элемента
BOOST_AUTO_TEST_CASE(FINSERT_AFTER) {
    FNODE list;
    list.FPUSH("A");
    list.FPUSH("C");
    
    list.FINSERT_AFTER("A", "B"); //выполняется вставка после существующего элемента
    BOOST_CHECK(list.FGET(1) == "B"); //выполняется проверка корректности вставки
    
    int prevSize = list.FSIZE();
    list.FINSERT_AFTER("X", "Y"); //выполняется попытка вставки после несуществующего элемента
    BOOST_CHECK(list.FSIZE() == prevSize); //выполняется проверка что размер не изменился
}

// Тест вставки перед указанным элементом
BOOST_AUTO_TEST_CASE(FINSERT_BEFORE) {
    FNODE list;
    list.FPUSH("B");
    list.FPUSH("C");
    
    list.FINSERT_BEFORE("B", "A"); //выполняется вставка перед существующим элементом
    BOOST_CHECK(list.FGET(0) == "A"); //выполняется проверка корректности вставки
    
    int prevSize = list.FSIZE();
    list.FINSERT_BEFORE("X", "Y"); //выполняется попытка вставки перед несуществующим элементом
    BOOST_CHECK(list.FSIZE() == prevSize); //выполняется проверка что размер не изменился
}

// Тест удаления элемента по значению
BOOST_AUTO_TEST_CASE(FDELETE) {
    FNODE list;
    list.FPUSH("A");
    list.FPUSH("B");
    list.FPUSH("C");
    
    list.FDELETE("B"); //выполняется удаление существующего элемента
    BOOST_CHECK(list.FGET(1) == "C"); //выполняется проверка корректности удаления
    
    int prevSize = list.FSIZE();
    list.FDELETE("X"); //выполняется попытка удаления несуществующего элемента
    BOOST_CHECK(list.FSIZE() == prevSize); //выполняется проверка что размер не изменился
}

// Тест удаления элемента по индексу
BOOST_AUTO_TEST_CASE(FDELETE_AT) {
    FNODE list;
    list.FPUSH("A");
    list.FPUSH("B");
    list.FPUSH("C");
    
    list.FDELETE_AT(1); //выполняется удаление по индексу
    BOOST_CHECK(list.FGET(1) == "C"); //выполняется проверка корректности удаления
    
    int prevSize = list.FSIZE();
    list.FDELETE_AT(5); //выполняется попытка удаления по неверному индексу
    BOOST_CHECK(list.FSIZE() == prevSize); //выполняется проверка что размер не изменился
}

// Тест удаления элемента после указанного
BOOST_AUTO_TEST_CASE(FDELETE_AFTER) {
    FNODE list;
    list.FPUSH("A");
    list.FPUSH("B");
    list.FPUSH("C");
    
    list.FDELETE_AFTER("A"); //выполняется удаление после существующего элемента
    BOOST_CHECK(list.FGET(1) == "C"); //выполняется проверка корректности удаления
    
    int prevSize = list.FSIZE();
    list.FDELETE_AFTER("X"); //выполняется попытка удаления после несуществующего элемента
    BOOST_CHECK(list.FSIZE() == prevSize); //выполняется проверка что размер не изменился
}

// Тест удаления элемента перед указанным
BOOST_AUTO_TEST_CASE(FDELETE_BEFORE) {
    FNODE list;
    list.FPUSH("A");
    list.FPUSH("B");
    list.FPUSH("C");
    
    list.FDELETE_BEFORE("C"); //выполняется удаление перед существующим элементом
    BOOST_CHECK(list.FGET(1) == "C"); //выполняется проверка корректности удаления
    
    int prevSize = list.FSIZE();
    list.FDELETE_BEFORE("X"); //выполняется попытка удаления перед несуществующим элементом
    BOOST_CHECK(list.FSIZE() == prevSize); //выполняется проверка что размер не изменился
}

// Тест вывода списка
BOOST_AUTO_TEST_CASE(FPRINT) {
    OutputRedirect redirect;
    FNODE list;
    list.FPRINT();
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("Список пуст") != string::npos); //выполняется проверка вывода пустого списка
    
    redirect.clear();
    list.FPUSH("A");
    list.FPUSH("B");
    list.FPUSH("C");
    list.FPRINT();
    output = redirect.getOutput();
    BOOST_CHECK(output.find("A") != string::npos); //выполняется проверка вывода непустого списка
    BOOST_CHECK(output.find("B") != string::npos);
    BOOST_CHECK(output.find("C") != string::npos);
}

// Тест корректности работы деструктора
BOOST_AUTO_TEST_CASE(Destructor) {
    FNODE* list = new FNODE();
    list->FPUSH("A");
    list->FPUSH("B");
    list->FPUSH("C");
    delete list; //выполняется проверка что деструктор не вызывает ошибок
}

// Интеграционный тест текстовой сериализации
BOOST_AUTO_TEST_CASE(TextSave_Load_Integration) {
    const string filename = "test_text_integration.txt";
    
    ofstream file(filename);
    file << "One" << endl;
    file << "Two" << endl;
    file << "Three" << endl;
    file.close();
    
    FNODE list(filename);
    BOOST_CHECK(list.FSIZE() == 3); //выполняется проверка полного цикла сохранения/загрузки
    BOOST_CHECK(list.FGET(0) == "One");
    BOOST_CHECK(list.FGET(1) == "Two");
    BOOST_CHECK(list.FGET(2) == "Three");
    
    remove(filename.c_str());
}

// Тест бинарной сериализации
BOOST_AUTO_TEST_CASE(BinarySave_Load) {
    const string filename = "test_binary_saveload.bin";
    
    FNODE list1;
    list1.FPUSH("Alpha");
    list1.FPUSH("Beta");
    list1.FPUSH("Gamma");
    
    list1.binarySave(filename); //выполняется сохранение в бинарный файл
    
    FNODE list2;
    list2.binaryLoad(filename); //выполняется загрузка из бинарного файла
    
    BOOST_CHECK(list2.FSIZE() == 3); //выполняется проверка корректности бинарной сериализации
    BOOST_CHECK(list2.FGET(0) == "Alpha");
    BOOST_CHECK(list2.FGET(1) == "Beta");
    BOOST_CHECK(list2.FGET(2) == "Gamma");
    
    remove(filename.c_str());
}

// Тест загрузки из несуществующего бинарного файла
BOOST_AUTO_TEST_CASE(BinaryLoad_NonExistentFile) {
    FNODE list;
    list.FPUSH("Original");
    list.binaryLoad("nonexistent.bin"); //выполняется попытка загрузки из несуществующего файла
    BOOST_CHECK(list.FSIZE() == 1); //выполняется проверка что исходные данные не изменились
    BOOST_CHECK(list.FGET(0) == "Original");
}

// Тест сложной последовательности операций
BOOST_AUTO_TEST_CASE(Complex_Operations_Sequence) {
    FNODE list;
    
    // Выполнение последовательности различных операций
    list.FPUSH("A");
    list.FPUSH("C");
    list.FPUSH("D");
    list.FINSERT_AFTER("A", "B");
    list.FINSERT_BEFORE("D", "E");
    
    BOOST_CHECK(list.FSIZE() == 5); //выполняется проверка корректности сложных операций
    BOOST_CHECK(list.FGET(0) == "A");
    BOOST_CHECK(list.FGET(1) == "B");
    BOOST_CHECK(list.FGET(2) == "C");
    BOOST_CHECK(list.FGET(3) == "E");
    BOOST_CHECK(list.FGET(4) == "D");
    
    list.FDELETE("C");
    list.FDELETE_AT(3);
    
    BOOST_CHECK(list.FSIZE() == 3);
    BOOST_CHECK(list.FGET(0) == "A");
    BOOST_CHECK(list.FGET(1) == "B");
    BOOST_CHECK(list.FGET(2) == "E");
}

// Тест граничных случаев и обработки ошибок
BOOST_AUTO_TEST_CASE(EdgeCases) {
    FNODE list;
    
    BOOST_CHECK(list.FPOP() == ""); //выполняется проверка поведения при операциях с пустым списком
    BOOST_CHECK(list.FPOP_FRONT() == "");
    BOOST_CHECK(list.FGET(0) == "");
    
    // Выполнение операций с несуществующими элементами
    list.FDELETE("anything");
    list.FDELETE_AT(0);
    list.FDELETE_AFTER("anything");
    list.FDELETE_BEFORE("anything");
    list.FINSERT_AFTER("anything", "value");
    list.FINSERT_BEFORE("anything", "value");
    
    BOOST_CHECK(list.FSIZE() == 0); //выполняется проверка что список остался пустым
    
    // Тест работы с одним элементом
    list.FPUSH("Single");
    BOOST_CHECK(list.FPOP() == "Single");
    BOOST_CHECK(list.FSIZE() == 0);
}

// Тест автосохранения при уничтожении объекта
BOOST_AUTO_TEST_CASE(AutoSaveOnDestructor) {
    const string filename = "test_autosave.txt";
    
    {
        FNODE list(filename);
        list.FPUSH("Auto1");
        list.FPUSH("Auto2");
        list.FPUSH("Auto3");
    } //выполняется автоматическое сохранение при выходе из области видимости
    
    FNODE list2(filename);
    BOOST_CHECK(list2.FSIZE() == 3); //выполняется проверка что данные были сохранены
    BOOST_CHECK(list2.FGET(0) == "Auto1");
    BOOST_CHECK(list2.FGET(1) == "Auto2");
    BOOST_CHECK(list2.FGET(2) == "Auto3");

    remove(filename.c_str());
}

BOOST_AUTO_TEST_SUITE_END()
