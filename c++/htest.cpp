#define BOOST_TEST_MODULE HASH_Test
#include <boost/test/included/unit_test.hpp>
#include <stdexcept>
#include "hash.h"
#include <sstream>
#include <iostream>
#include <fstream>
#include <cstring>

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

BOOST_AUTO_TEST_SUITE(HASH_Tests)

// Тест конструктора по умолчанию
BOOST_AUTO_TEST_CASE(Constructor) {
    HASH hash;
    BOOST_CHECK_EQUAL(hash.doubleSize(), 0); //выполняется проверка что обе таблицы пусты
    BOOST_CHECK_EQUAL(hash.cuckooSize(), 0);
}

// Тест конструктора с именем файла
BOOST_AUTO_TEST_CASE(ConstructorWithFilename) {
    HASH hash("test_hash.txt");
    BOOST_CHECK_EQUAL(hash.doubleSize(), 0); //выполняется проверка что таблицы остаются пустыми
    BOOST_CHECK_EQUAL(hash.cuckooSize(), 0);
}

// Тест вставки и поиска в таблице с двойным хешированием
BOOST_AUTO_TEST_CASE(DoubleInsertAndSearch) {
    HASH hash;
    
    BOOST_CHECK(hash.doubleInsert("key1", "value1")); //выполняется вставка элементов
    BOOST_CHECK(hash.doubleInsert("key2", "value2"));
    
    const char* result1 = hash.doubleSearch("key1"); //выполняется поиск существующих элементов
    const char* result2 = hash.doubleSearch("key2");
    BOOST_REQUIRE(result1 != nullptr);
    BOOST_REQUIRE(result2 != nullptr);
    BOOST_CHECK_EQUAL(string(result1), "value1"); //выполняется проверка корректности найденных значений
    BOOST_CHECK_EQUAL(string(result2), "value2");
    BOOST_CHECK(hash.doubleSearch("nonexistent") == nullptr); //выполняется проверка поиска несуществующего элемента
}

// Тест вставки дубликата в таблицу с двойным хешированием
BOOST_AUTO_TEST_CASE(DoubleInsertDuplicate) {
    HASH hash;
    
    hash.doubleInsert("key1", "value1");
    hash.doubleInsert("key1", "value2"); //выполняется вставка с тем же ключом
    
    const char* result = hash.doubleSearch("key1");
    BOOST_REQUIRE(result != nullptr);
    BOOST_CHECK_EQUAL(string(result), "value2"); //выполняется проверка что значение обновилось
}

// Тест удаления из таблицы с двойным хешированием
BOOST_AUTO_TEST_CASE(DoubleRemove) {
    HASH hash;
    
    hash.doubleInsert("key1", "value1");
    hash.doubleInsert("key2", "value2");
    
    BOOST_CHECK(hash.doubleRemove("key1")); //выполняется удаление существующего элемента
    BOOST_CHECK(hash.doubleSearch("key1") == nullptr); //выполняется проверка что элемент удален
    
    const char* result = hash.doubleSearch("key2");
    BOOST_REQUIRE(result != nullptr);
    BOOST_CHECK_EQUAL(string(result), "value2"); //выполняется проверка что другие элементы остались
    BOOST_CHECK(!hash.doubleRemove("nonexistent")); //выполняется проверка удаления несуществующего элемента
}

// Тест проверки наличия элементов в таблице с двойным хешированием
BOOST_AUTO_TEST_CASE(DoubleContains) {
    HASH hash;
    
    hash.doubleInsert("key1", "value1");
    
    BOOST_CHECK(hash.doubleSearch("key1") != nullptr); //выполняется проверка наличия существующего элемента
    BOOST_CHECK(hash.doubleSearch("nonexistent") == nullptr); //выполняется проверка отсутствия несуществующего элемента
}

// Тест вставки и поиска в таблице с кукушечным хешированием
BOOST_AUTO_TEST_CASE(CuckooInsertAndSearch) {
    HASH hash;
    
    BOOST_CHECK(hash.cuckooInsert("key1", "value1")); //выполняется вставка элементов
    BOOST_CHECK(hash.cuckooInsert("key2", "value2"));
    
    const char* result1 = hash.cuckooSearch("key1"); //выполняется поиск существующих элементов
    const char* result2 = hash.cuckooSearch("key2");
    BOOST_REQUIRE(result1 != nullptr);
    BOOST_REQUIRE(result2 != nullptr);
    BOOST_CHECK_EQUAL(string(result1), "value1"); //выполняется проверка корректности найденных значений
    BOOST_CHECK_EQUAL(string(result2), "value2");
    BOOST_CHECK(hash.cuckooSearch("nonexistent") == nullptr); //выполняется проверка поиска несуществующего элемента
}

// Тест вставки дубликата в таблицу с кукушечным хешированием
BOOST_AUTO_TEST_CASE(CuckooInsertDuplicate) {
    HASH hash;
    
    hash.cuckooInsert("key1", "value1");
    BOOST_CHECK(hash.cuckooInsert("key1", "value2")); //выполняется вставка с тем же ключом
    
    const char* result = hash.cuckooSearch("key1");
    BOOST_REQUIRE(result != nullptr);
    BOOST_CHECK_EQUAL(string(result), "value2"); //выполняется проверка что значение обновилось
}

// Тест удаления из таблицы с кукушечным хешированием
BOOST_AUTO_TEST_CASE(CuckooRemove) {
    HASH hash;
    
    hash.cuckooInsert("key1", "value1");
    hash.cuckooInsert("key2", "value2");
    
    BOOST_CHECK(hash.cuckooRemove("key1")); //выполняется удаление существующего элемента
    BOOST_CHECK(hash.cuckooSearch("key1") == nullptr); //выполняется проверка что элемент удален
    
    const char* result = hash.cuckooSearch("key2");
    BOOST_REQUIRE(result != nullptr);
    BOOST_CHECK_EQUAL(string(result), "value2"); //выполняется проверка что другие элементы остались
    BOOST_CHECK(!hash.cuckooRemove("nonexistent")); //выполняется проверка удаления несуществующего элемента
}

// Тест проверки наличия элементов в таблице с кукушечным хешированием
BOOST_AUTO_TEST_CASE(CuckooContains) {
    HASH hash;
    
    hash.cuckooInsert("key1", "value1");
    
    BOOST_CHECK(hash.cuckooSearch("key1") != nullptr); //выполняется проверка наличия существующего элемента
    BOOST_CHECK(hash.cuckooSearch("nonexistent") == nullptr); //выполняется проверка отсутствия несуществующего элемента
}

// Тест вывода пустых таблиц
BOOST_AUTO_TEST_CASE(PrintEmptyTables) {
    OutputRedirect redirect;
    HASH hash;
    
    hash.doublePrint("TestDouble"); //выполняется вывод пустой таблицы двойного хеширования
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("Таблица пуста") != string::npos); //выполняется проверка сообщения о пустой таблице
    
    redirect.clear();
    hash.cuckooPrint("TestCuckoo"); //выполняется вывод пустой таблицы кукушечного хеширования
    output = redirect.getOutput();
    BOOST_CHECK(output.find("Пусто") != string::npos); //выполняется проверка сообщения о пустой таблице
}

// Тест вывода непустых таблиц
BOOST_AUTO_TEST_CASE(PrintNonEmptyTables) {
    OutputRedirect redirect;
    HASH hash;
    
    hash.doubleInsert("key1", "value1");
    hash.cuckooInsert("key2", "value2");
    
    hash.doublePrint(); //выполняется вывод таблицы двойного хеширования
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("key1") != string::npos); //выполняется проверка наличия ключа в выводе
    BOOST_CHECK(output.find("value1") != string::npos); //выполняется проверка наличия значения в выводе
    
    redirect.clear();
    hash.cuckooPrint(); //выполняется вывод таблицы кукушечного хеширования
    output = redirect.getOutput();
    BOOST_CHECK(output.find("key2") != string::npos); //выполняется проверка наличия ключа в выводе
    BOOST_CHECK(output.find("value2") != string::npos); //выполняется проверка наличия значения в выводе
}

// Тест очистки таблиц
BOOST_AUTO_TEST_CASE(Clear) {
    HASH hash;
    
    hash.doubleInsert("key1", "value1");
    hash.cuckooInsert("key2", "value2");
    
    BOOST_CHECK_EQUAL(hash.doubleSize(), 1); //выполняется проверка начального размера таблиц
    BOOST_CHECK_EQUAL(hash.cuckooSize(), 1);
    
    hash.clear(); //выполняется очистка таблиц
    
    BOOST_CHECK_EQUAL(hash.doubleSize(), 0); //выполняется проверка что таблицы пусты после очистки
    BOOST_CHECK_EQUAL(hash.cuckooSize(), 0);
}

// Тест работы со специальными символами
BOOST_AUTO_TEST_CASE(SpecialCharacters) {
    HASH hash;
    
    BOOST_CHECK(hash.doubleInsert("key with spaces", "value with spaces")); //выполняется вставка с пробелами
    BOOST_CHECK(hash.cuckooInsert("key:with:colons", "value:with:colons")); //выполняется вставка с двоеточиями
    
    const char* result1 = hash.doubleSearch("key with spaces");
    const char* result2 = hash.cuckooSearch("key:with:colons");
    BOOST_REQUIRE(result1 != nullptr);
    BOOST_REQUIRE(result2 != nullptr);
    BOOST_CHECK_EQUAL(string(result1), "value with spaces"); //выполняется проверка корректности значений
    BOOST_CHECK_EQUAL(string(result2), "value:with:colons");
}

// Тест работы с пустыми ключами и значениями
BOOST_AUTO_TEST_CASE(EmptyKeysAndValues) {
    HASH hash;
    
    BOOST_CHECK(!hash.doubleInsert("", "value")); //выполняется проверка отклонения пустого ключа
    BOOST_CHECK(!hash.cuckooInsert("", "value"));
    
    BOOST_CHECK(hash.doubleInsert("key", "")); //выполняется вставка с пустым значением
    BOOST_CHECK(hash.cuckooInsert("key", ""));
    
    const char* result1 = hash.doubleSearch("key");
    const char* result2 = hash.cuckooSearch("key");
    BOOST_REQUIRE(result1 != nullptr);
    BOOST_REQUIRE(result2 != nullptr);
    BOOST_CHECK_EQUAL(string(result1), ""); //выполняется проверка пустого значения
    BOOST_CHECK_EQUAL(string(result2), "");
}

// Нагрузочный тест
BOOST_AUTO_TEST_CASE(StressTest) {
    HASH hash;
    const int NUM_ELEMENTS = 50;
    
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        string key = "key" + to_string(i);
        string value = "value" + to_string(i);
        BOOST_CHECK(hash.doubleInsert(key.c_str(), value.c_str())); //выполняется вставка в обе таблицы
        BOOST_CHECK(hash.cuckooInsert(key.c_str(), value.c_str()));
    }
    
    BOOST_CHECK_EQUAL(hash.doubleSize(), NUM_ELEMENTS); //выполняется проверка размера таблиц
    BOOST_CHECK_EQUAL(hash.cuckooSize(), NUM_ELEMENTS);
    
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        string key = "key" + to_string(i);
        string expectedValue = "value" + to_string(i);
        
        const char* result1 = hash.doubleSearch(key.c_str()); //выполняется поиск всех элементов
        const char* result2 = hash.cuckooSearch(key.c_str());
        BOOST_REQUIRE(result1 != nullptr);
        BOOST_REQUIRE(result2 != nullptr);
        BOOST_CHECK_EQUAL(string(result1), expectedValue); //выполняется проверка корректности значений
        BOOST_CHECK_EQUAL(string(result2), expectedValue);
    }
    
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        string key = "key" + to_string(i);
        BOOST_CHECK(hash.doubleRemove(key.c_str())); //выполняется удаление всех элементов
        BOOST_CHECK(hash.cuckooRemove(key.c_str()));
    }
    
    BOOST_CHECK_EQUAL(hash.doubleSize(), 0); //выполняется проверка что таблицы пусты
    BOOST_CHECK_EQUAL(hash.cuckooSize(), 0);
}

// Тест текстовой сериализации
BOOST_AUTO_TEST_CASE(TextSerialization) {
    const string filename = "test_hash_serialization.txt";
    
    remove(filename.c_str()); //выполняется очистка предыдущего файла
    
    HASH hash1;
    hash1.doubleInsert("dkey1", "dvalue1");
    hash1.doubleInsert("dkey2", "dvalue2");
    hash1.cuckooInsert("ckey1", "cvalue1");
    hash1.cuckooInsert("ckey2", "cvalue2");
    
    hash1.textSerialize(filename.c_str()); //выполняется сохранение в текстовый файл
    
    HASH hash2;
    hash2.textDeserialize(filename.c_str()); //выполняется загрузка из текстового файла
    
    const char* result1 = hash2.doubleSearch("dkey1"); //выполняется проверка загруженных данных
    const char* result2 = hash2.doubleSearch("dkey2");
    const char* result3 = hash2.cuckooSearch("ckey1");
    const char* result4 = hash2.cuckooSearch("ckey2");
    
    BOOST_REQUIRE(result1 != nullptr);
    BOOST_REQUIRE(result2 != nullptr);
    BOOST_REQUIRE(result3 != nullptr);
    BOOST_REQUIRE(result4 != nullptr);
    
    BOOST_CHECK_EQUAL(string(result1), "dvalue1"); //выполняется проверка корректности данных
    BOOST_CHECK_EQUAL(string(result2), "dvalue2");
    BOOST_CHECK_EQUAL(string(result3), "cvalue1");
    BOOST_CHECK_EQUAL(string(result4), "cvalue2");
    
    remove(filename.c_str()); //выполняется очистка тестового файла
}

// Тест бинарной сериализации
BOOST_AUTO_TEST_CASE(BinarySerialization) {
    const string filename = "test_hash_binary.bin";
    
    remove(filename.c_str()); //выполняется очистка предыдущего файла
    
    HASH hash1;
    hash1.doubleInsert("dkey1", "dvalue1");
    hash1.doubleInsert("dkey2", "dvalue2");
    hash1.cuckooInsert("ckey1", "cvalue1");
    hash1.cuckooInsert("ckey2", "cvalue2");
    
    hash1.binarySave(filename.c_str()); //выполняется сохранение в бинарный файл
    
    HASH hash2;
    hash2.binaryLoad(filename.c_str()); //выполняется загрузка из бинарного файла
    
    const char* result1 = hash2.doubleSearch("dkey1"); //выполняется проверка загруженных данных
    const char* result2 = hash2.doubleSearch("dkey2");
    const char* result3 = hash2.cuckooSearch("ckey1");
    const char* result4 = hash2.cuckooSearch("ckey2");
    
    BOOST_REQUIRE(result1 != nullptr);
    BOOST_REQUIRE(result2 != nullptr);
    BOOST_REQUIRE(result3 != nullptr);
    BOOST_REQUIRE(result4 != nullptr);
    
    BOOST_CHECK_EQUAL(string(result1), "dvalue1"); //выполняется проверка корректности данных
    BOOST_CHECK_EQUAL(string(result2), "dvalue2");
    BOOST_CHECK_EQUAL(string(result3), "cvalue1");
    BOOST_CHECK_EQUAL(string(result4), "cvalue2");
    
    remove(filename.c_str()); //выполняется очистка тестового файла
}

// Тест сериализации пустых таблиц
BOOST_AUTO_TEST_CASE(SerializationEmptyTables) {
    const string textFile = "test_empty_hash.txt";
    const string binFile = "test_empty_hash.bin";
    
    remove(textFile.c_str()); //выполняется очистка предыдущих файлов
    remove(binFile.c_str());
    
    HASH emptyHash;
    
    emptyHash.textSerialize(textFile.c_str()); //выполняется сохранение пустой таблицы
    HASH hashFromText;
    hashFromText.textDeserialize(textFile.c_str()); //выполняется загрузка пустой таблицы
    BOOST_CHECK_EQUAL(hashFromText.doubleSize(), 0); //выполняется проверка что таблицы остались пустыми
    BOOST_CHECK_EQUAL(hashFromText.cuckooSize(), 0);
    
    emptyHash.binarySave(binFile.c_str()); //выполняется бинарное сохранение пустой таблицы
    HASH hashFromBin;
    hashFromBin.binaryLoad(binFile.c_str()); //выполняется бинарная загрузка пустой таблицы
    BOOST_CHECK_EQUAL(hashFromBin.doubleSize(), 0); //выполняется проверка что таблицы остались пустыми
    BOOST_CHECK_EQUAL(hashFromBin.cuckooSize(), 0);
    
    remove(textFile.c_str()); //выполняется очистка тестовых файлов
    remove(binFile.c_str());
}

// Тест автосохранения
BOOST_AUTO_TEST_CASE(AutoSave) {
    const string filename = "test_autosave_hash.txt";
    
    remove(filename.c_str()); //выполняется очистка предыдущего файла
    
    HASH hash1(filename.c_str());
    hash1.doubleInsert("autokey1", "autovalue1");
    hash1.cuckooInsert("autokey2", "autovalue2");
    
    ifstream file(filename);
    BOOST_CHECK(file.is_open()); //выполняется проверка что файл создан
    file.close();
    
    HASH hash2;
    hash2.textDeserialize(filename.c_str()); //выполняется загрузка из автосохраненного файла
    
    BOOST_CHECK_EQUAL(hash2.doubleSize(), 1); //выполняется проверка корректности загруженных данных
    BOOST_CHECK_EQUAL(hash2.cuckooSize(), 1);
    
    remove(filename.c_str()); //выполняется очистка тестового файла
}

// Тест вывода статистики
BOOST_AUTO_TEST_CASE(Stats) {
    OutputRedirect redirect;
    HASH hash;
    
    hash.doubleInsert("key1", "value1");
    hash.cuckooInsert("key2", "value2");
    
    hash.printStats(); //выполняется вывод статистики
    string output = redirect.getOutput();
    
    BOOST_CHECK(output.find("СТАТИСТИКА ХЕШ-ТАБЛИЦ") != string::npos); //выполняется проверка заголовка
    BOOST_CHECK(output.find("Double Hashing Table") != string::npos); //выполняется проверка наличия секций таблиц
    BOOST_CHECK(output.find("Cuckoo Hashing Table") != string::npos);
    BOOST_CHECK(output.find("Размер:") != string::npos); //выполняется проверка наличия статистических данных
    BOOST_CHECK(output.find("Емкость:") != string::npos);
    BOOST_CHECK(output.find("Заполнение:") != string::npos);
}

// Тест копирования и присваивания
BOOST_AUTO_TEST_CASE(CopyAndAssignment) {
    HASH hash1;
    hash1.doubleInsert("key1", "value1");
    hash1.cuckooInsert("key2", "value2");
    
    HASH hash2(hash1); //выполняется копирование конструктором
    const char* result1 = hash2.doubleSearch("key1");
    const char* result2 = hash2.cuckooSearch("key2");
    BOOST_REQUIRE(result1 != nullptr);
    BOOST_REQUIRE(result2 != nullptr);
    BOOST_CHECK_EQUAL(string(result1), "value1"); //выполняется проверка корректности скопированных данных
    BOOST_CHECK_EQUAL(string(result2), "value2");
    
    HASH hash3;
    hash3 = hash1; //выполняется присваивание
    const char* result3 = hash3.doubleSearch("key1");
    const char* result4 = hash3.cuckooSearch("key2");
    BOOST_REQUIRE(result3 != nullptr);
    BOOST_REQUIRE(result4 != nullptr);
    BOOST_CHECK_EQUAL(string(result3), "value1"); //выполняется проверка корректности присвоенных данных
    BOOST_CHECK_EQUAL(string(result4), "value2");
}

// Тест обработки ошибок файлов
BOOST_AUTO_TEST_CASE(FileErrorHandling) {
    HASH hash;
    
    BOOST_CHECK_NO_THROW(hash.textDeserialize("nonexistent.txt")); //выполняется проверка обработки несуществующего файла
    BOOST_CHECK_NO_THROW(hash.binaryLoad("nonexistent.bin"));
}

// Тест обработки нулевых указателей
BOOST_AUTO_TEST_CASE(NullptrHandling) {
    HASH hash;
    
    BOOST_CHECK(!hash.doubleInsert(nullptr, "value")); //выполняется проверка обработки нулевого ключа
    BOOST_CHECK(!hash.cuckooInsert(nullptr, "value"));
    
    BOOST_CHECK(hash.doubleSearch(nullptr) == nullptr); //выполняется проверка поиска по нулевому ключу
    BOOST_CHECK(hash.cuckooSearch(nullptr) == nullptr);
    
    BOOST_CHECK(!hash.doubleRemove(nullptr)); //выполняется проверка удаления по нулевому ключу
    BOOST_CHECK(!hash.cuckooRemove(nullptr));
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(UtilityFunctions_Tests)

// Тест базового разделения строки
BOOST_AUTO_TEST_CASE(SplitString_Basic) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(splitString("key:value", part1, part2, ':')); //выполняется разделение строки
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    BOOST_CHECK_EQUAL(string(part1), "key"); //выполняется проверка первой части
    BOOST_CHECK_EQUAL(string(part2), "value"); //выполняется проверка второй части
    
    delete[] part1; //выполняется освобождение памяти
    delete[] part2;
}

// Тест разделения строки с несколькими разделителями
BOOST_AUTO_TEST_CASE(SplitString_MultipleDelimiters) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(splitString("name=John Doe", part1, part2, '=')); //выполняется разделение по знаку равенства
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    BOOST_CHECK_EQUAL(string(part1), "name"); //выполняется проверка первой части
    BOOST_CHECK_EQUAL(string(part2), "John Doe"); //выполняется проверка второй части
    
    delete[] part1;
    delete[] part2;
}

// Тест разделения строки с разделителем в начале
BOOST_AUTO_TEST_CASE(SplitString_DelimiterAtStart) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(splitString(":value", part1, part2, ':')); //выполняется разделение строки с разделителем в начале
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    BOOST_CHECK_EQUAL(string(part1), ""); //выполняется проверка что первая часть пуста
    BOOST_CHECK_EQUAL(string(part2), "value"); //выполняется проверка второй части
    
    delete[] part1;
    delete[] part2;
}

// Тест разделения строки с разделителем в конце
BOOST_AUTO_TEST_CASE(SplitString_DelimiterAtEnd) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(splitString("key:", part1, part2, ':')); //выполняется разделение строки с разделителем в конце
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    BOOST_CHECK_EQUAL(string(part1), "key"); //выполняется проверка первой части
    BOOST_CHECK_EQUAL(string(part2), ""); //выполняется проверка что вторая часть пуста
    
    delete[] part1;
    delete[] part2;
}

// Тест разделения строки только с разделителем
BOOST_AUTO_TEST_CASE(SplitString_OnlyDelimiter) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(splitString(":", part1, part2, ':')); //выполняется разделение строки только с разделителем
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    BOOST_CHECK_EQUAL(string(part1), ""); //выполняется проверка что обе части пусты
    BOOST_CHECK_EQUAL(string(part2), "");
    
    delete[] part1;
    delete[] part2;
}

// Тест разделения строки с несколькими одинаковыми разделителями
BOOST_AUTO_TEST_CASE(SplitString_MultipleSameDelimiters) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(splitString("path::to::file", part1, part2, ':')); //выполняется разделение с несколькими разделителями
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    BOOST_CHECK_EQUAL(string(part1), "path"); //выполняется проверка первой части
    BOOST_CHECK_EQUAL(string(part2), ":to::file"); //выполняется проверка второй части (включая разделители)
    
    delete[] part1;
    delete[] part2;
}

// Тест разделения строки с другим разделителем
BOOST_AUTO_TEST_CASE(SplitString_DifferentDelimiter) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(splitString("first|second", part1, part2, '|')); //выполняется разделение с вертикальной чертой
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    BOOST_CHECK_EQUAL(string(part1), "first"); //выполняется проверка первой части
    BOOST_CHECK_EQUAL(string(part2), "second"); //выполняется проверка второй части
    
    delete[] part1;
    delete[] part2;
}

// Тест разделения строки с пробелом как разделителем
BOOST_AUTO_TEST_CASE(SplitString_SpaceDelimiter) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(splitString("Hello World", part1, part2, ' ')); //выполняется разделение по пробелу
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    BOOST_CHECK_EQUAL(string(part1), "Hello"); //выполняется проверка первой части
    BOOST_CHECK_EQUAL(string(part2), "World"); //выполняется проверка второй части
    
    delete[] part1;
    delete[] part2;
}

// Тест разделения строки без разделителя
BOOST_AUTO_TEST_CASE(SplitString_NoDelimiter) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(!splitString("nodelimiter", part1, part2, ':')); //выполняется попытка разделения без разделителя
    BOOST_CHECK(part1 == nullptr); //выполняется проверка что указатели остались нулевыми
    BOOST_CHECK(part2 == nullptr);
}

// Тест разделения пустой строки
BOOST_AUTO_TEST_CASE(SplitString_EmptyString) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(!splitString("", part1, part2, ':')); //выполняется попытка разделения пустой строки
    BOOST_CHECK(part1 == nullptr); //выполняется проверка что указатели остались нулевыми
    BOOST_CHECK(part2 == nullptr);
}

// Тест разделения нулевой строки
BOOST_AUTO_TEST_CASE(SplitString_NullptrString) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(!splitString(nullptr, part1, part2, ':')); //выполняется попытка разделения нулевой строки
    BOOST_CHECK(part1 == nullptr); //выполняется проверка что указатели остались нулевыми
    BOOST_CHECK(part2 == nullptr);
}

// Тест разделения строки со специальными символами
BOOST_AUTO_TEST_CASE(SplitString_SpecialCharacters) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(splitString("data\n:value\twith\ttabs", part1, part2, ':')); //выполняется разделение строки с управляющими символами
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    BOOST_CHECK_EQUAL(string(part1), "data\n"); //выполняется проверка первой части с символом новой строки
    BOOST_CHECK_EQUAL(string(part2), "value\twith\ttabs"); //выполняется проверка второй части с табуляциями
    
    delete[] part1;
    delete[] part2;
}

// Тест разделения длинных строк
BOOST_AUTO_TEST_CASE(SplitString_LongStrings) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    string longStr1(100, 'a'); //выполняется создание длинных строк
    string longStr2(100, 'b');
    string input = longStr1 + ":" + longStr2;
    
    BOOST_CHECK(splitString(input.c_str(), part1, part2, ':')); //выполняется разделение длинных строк
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    BOOST_CHECK_EQUAL(string(part1), longStr1); //выполняется проверка первой длинной части
    BOOST_CHECK_EQUAL(string(part2), longStr2); //выполняется проверка второй длинной части
    
    delete[] part1;
    delete[] part2;
}

// Тест управления памятью при разделении строк
BOOST_AUTO_TEST_CASE(SplitString_MemoryManagement) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(splitString("first:second", part1, part2, ':')); //выполняется первое разделение
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    
    char* old_part1 = part1; //выполняется сохранение старых указателей
    char* old_part2 = part2;
    
    BOOST_CHECK(splitString("new:data", part1, part2, ':')); //выполняется второе разделение
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    
    BOOST_CHECK(part1 != old_part1); //выполняется проверка что указатели изменились
    BOOST_CHECK(part2 != old_part2);
    BOOST_CHECK_EQUAL(string(part1), "new"); //выполняется проверка новых значений
    BOOST_CHECK_EQUAL(string(part2), "data");
    
    delete[] old_part1; //выполняется освобождение старой памяти
    delete[] old_part2;
    delete[] part1; //выполняется освобождение новой памяти
    delete[] part2;
}

// Тест разделения строки с непечатаемым разделителем
BOOST_AUTO_TEST_CASE(SplitString_NonPrintableDelimiter) {
    char* part1 = nullptr;
    char* part2 = nullptr;
    
    BOOST_CHECK(splitString("part1\x01part2", part1, part2, '\x01')); //выполняется разделение по непечатаемому символу
    BOOST_REQUIRE(part1 != nullptr);
    BOOST_REQUIRE(part2 != nullptr);
    BOOST_CHECK_EQUAL(string(part1), "part1"); //выполняется проверка первой части
    BOOST_CHECK_EQUAL(string(part2), "part2"); //выполняется проверка второй части
    
    delete[] part1;
    delete[] part2;
}

// Тест оператора присваивания для таблицы с двойным хешированием
BOOST_AUTO_TEST_CASE(DoubleHashTable_AssignmentOperator) {
    DoubleHashTable table1;
    table1.insert("key1", "value1");
    table1.insert("key2", "value2");
    table1.insert("key3", "value3");
    
    DoubleHashTable table2;
    
    table2 = table1; //выполняется присваивание
    
    BOOST_CHECK_EQUAL(table2.getSize(), 3); //выполняется проверка размера скопированной таблицы
    BOOST_CHECK_EQUAL(string(table2.search("key1")), "value1"); //выполняется проверка корректности данных
    BOOST_CHECK_EQUAL(string(table2.search("key2")), "value2");
    BOOST_CHECK_EQUAL(string(table2.search("key3")), "value3");
    
    table1.insert("key4", "value4"); //выполняется добавление в оригинальную таблицу
    table2.insert("key5", "value5"); //выполняется добавление в скопированную таблицу
    
    BOOST_CHECK_EQUAL(table1.getSize(), 4); //выполняется проверка независимости таблиц
    BOOST_CHECK_EQUAL(table2.getSize(), 4);
    BOOST_CHECK(table1.search("key4") != nullptr); //выполняется проверка что изменения независимы
    BOOST_CHECK(table2.search("key5") != nullptr);
    BOOST_CHECK(table1.search("key5") == nullptr);
    BOOST_CHECK(table2.search("key4") == nullptr);
}

// Тест присваивания таблицы с двойным хешированием самой себе
BOOST_AUTO_TEST_CASE(DoubleHashTable_AssignmentToSelf) {
    DoubleHashTable table;
    table.insert("key1", "value1");
    table.insert("key2", "value2");
    
    int originalSize = table.getSize();
    const char* originalValue1 = table.search("key1");
    const char* originalValue2 = table.search("key2");
    
    table = table; //выполняется присваивание самой себе
    
    BOOST_CHECK_EQUAL(table.getSize(), originalSize); //выполняется проверка что размер не изменился
    BOOST_CHECK_EQUAL(string(table.search("key1")), string(originalValue1)); //выполняется проверка что данные не изменились
    BOOST_CHECK_EQUAL(string(table.search("key2")), string(originalValue2));
}

// Тест присваивания пустой таблицы с двойным хешированием
BOOST_AUTO_TEST_CASE(DoubleHashTable_AssignmentEmpty) {
    DoubleHashTable table1;
    table1.insert("key1", "value1");
    
    DoubleHashTable table2;
    
    table1 = table2; //выполняется присваивание пустой таблицы
    
    BOOST_CHECK_EQUAL(table1.getSize(), 0); //выполняется проверка что таблица стала пустой
    BOOST_CHECK(table1.search("key1") == nullptr); //выполняется проверка что данные удалены
}

// Тест оператора присваивания для таблицы с кукушечным хешированием
BOOST_AUTO_TEST_CASE(CuckooHashTable_AssignmentOperator) {
    CuckooHashTable table1;
    table1.insert("key1", "value1");
    table1.insert("key2", "value2");
    table1.insert("key3", "value3");
    
    CuckooHashTable table2;
    
    table2 = table1; //выполняется присваивание
    
    BOOST_CHECK_EQUAL(table2.getSize(), 3); //выполняется проверка размера скопированной таблицы
    BOOST_CHECK_EQUAL(string(table2.search("key1")), "value1"); //выполняется проверка корректности данных
    BOOST_CHECK_EQUAL(string(table2.search("key2")), "value2");
    BOOST_CHECK_EQUAL(string(table2.search("key3")), "value3");
    
    table1.insert("key4", "value4"); //выполняется добавление в оригинальную таблицу
    table2.insert("key5", "value5"); //выполняется добавление в скопированную таблицу
    
    BOOST_CHECK_EQUAL(table1.getSize(), 4); //выполняется проверка независимости таблиц
    BOOST_CHECK_EQUAL(table2.getSize(), 4);
    BOOST_CHECK(table1.search("key4") != nullptr); //выполняется проверка что изменения независимы
    BOOST_CHECK(table2.search("key5") != nullptr);
    BOOST_CHECK(table1.search("key5") == nullptr);
    BOOST_CHECK(table2.search("key4") == nullptr);
}

// Тест присваивания таблицы с кукушечным хешированием самой себе
BOOST_AUTO_TEST_CASE(CuckooHashTable_AssignmentToSelf) {
    CuckooHashTable table;
    table.insert("key1", "value1");
    table.insert("key2", "value2");
    
    int originalSize = table.getSize();
    const char* originalValue1 = table.search("key1");
    const char* originalValue2 = table.search("key2");
    
    table = table; //выполняется присваивание самой себе
    
    BOOST_CHECK_EQUAL(table.getSize(), originalSize); //выполняется проверка что размер не изменился
    BOOST_CHECK_EQUAL(string(table.search("key1")), string(originalValue1)); //выполняется проверка что данные не изменились
    BOOST_CHECK_EQUAL(string(table.search("key2")), string(originalValue2));
}

// Тест присваивания пустой таблицы с кукушечным хешированием
BOOST_AUTO_TEST_CASE(CuckooHashTable_AssignmentEmpty) {
    CuckooHashTable table1;
    table1.insert("key1", "value1");
    
    CuckooHashTable table2;
    
    table1 = table2; //выполняется присваивание пустой таблицы
    
    BOOST_CHECK_EQUAL(table1.getSize(), 0); //выполняется проверка что таблица стала пустой
    BOOST_CHECK(table1.search("key1") == nullptr); //выполняется проверка что данные удалены
}

BOOST_AUTO_TEST_SUITE_END()
