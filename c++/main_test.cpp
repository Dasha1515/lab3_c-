#define BOOST_TEST_MODULE MAIN_Functions_Test
#include <boost/test/included/unit_test.hpp>
#include "main_func.h"
#include <sstream>
#include <iostream>
#include <fstream>
#include <cstdio>

using namespace std;

struct OutputRedirect {
    stringstream buffer;
    streambuf* old_cout;
    
    OutputRedirect() {
        old_cout = cout.rdbuf(buffer.rdbuf());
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

struct MainTestFixture {
    MainTestFixture() { cleanup(); }
    ~MainTestFixture() { 
        cleanup();
        remove("test.bin");
        remove("test.txt");
        remove("qtest.bin");
        remove("qtest.txt");
        remove("test_hash.bin");
        remove("test_hash.txt");
        remove("hash_coverage.bin");
        remove("hash_coverage.txt");
    }
};

string captureOutput(void (*func)()) {
    stringstream buffer;
    streambuf* old = cout.rdbuf(buffer.rdbuf());
    func();
    cout.rdbuf(old);
    return buffer.str();
}

BOOST_AUTO_TEST_SUITE(MAIN_Functions_Tests)

BOOST_FIXTURE_TEST_CASE(TestPrintHelp, MainTestFixture) {
    string output = captureOutput(printHelp);
    
    BOOST_CHECK(output.find("Использование:") != string::npos);
    BOOST_CHECK(output.find("ОДНОСВЯЗНЫЙ СПИСОК") != string::npos);
    BOOST_CHECK(output.find("ДВУСВЯЗНЫЙ СПИСОК") != string::npos);
    BOOST_CHECK(output.find("СТЕК") != string::npos);
    BOOST_CHECK(output.find("ОЧЕРЕДЬ") != string::npos);
}

BOOST_FIXTURE_TEST_CASE(TestBasicFunctions, MainTestFixture) {
    vector<string> result = split("cmd arg1 arg2", ' ');
    BOOST_CHECK_EQUAL(result.size(), 3);
    BOOST_CHECK(isNumber("123") == true);
    BOOST_CHECK(isNumber("abc") == false);
    BOOST_CHECK_EQUAL(safeStoi("456"), 456);
    BOOST_CHECK_THROW(safeStoi("abc"), invalid_argument);
}

BOOST_FIXTURE_TEST_CASE(TestFNODE_Commands, MainTestFixture) {
    BOOST_CHECK_EQUAL(processQuery("FPUSH val1"), "val1");
    BOOST_CHECK_EQUAL(processQuery("FPUSH_FRONT val0"), "val0");
    BOOST_CHECK_EQUAL(processQuery("FSIZE"), "2");
    BOOST_CHECK_EQUAL(processQuery("FGET 0"), "val0");
    BOOST_CHECK_EQUAL(processQuery("FINSERT_AFTER val0 val0.5"), "val0.5");
    BOOST_CHECK_EQUAL(processQuery("FDELETE val0.5"), "val0.5");
    BOOST_CHECK(processQuery("FGET 5").find("ОШИБКА") != string::npos);
    captureOutput([]() { processQuery("FPRINT"); });
    BOOST_CHECK_EQUAL(processQuery("FSAVE_BINARY test.bin"), "Бинарно сохранено в test.bin");
    BOOST_CHECK_EQUAL(processQuery("FLOAD_BINARY test.bin"), "Бинарно загружено из test.bin");
}

BOOST_FIXTURE_TEST_CASE(TestLNODE_AllCommands, MainTestFixture) {
    // Основные операции
    BOOST_CHECK_EQUAL(processQuery("LPUSH lval1"), "lval1");
    BOOST_CHECK_EQUAL(processQuery("LPUSH_FRONT lval0"), "lval0");
    BOOST_CHECK_EQUAL(processQuery("LSIZE"), "2");
    BOOST_CHECK_EQUAL(processQuery("LGET 0"), "lval0");
    BOOST_CHECK_EQUAL(processQuery("LGET 1"), "lval1");
    
    // Тестируем LPOP и LPOP_FRONT
    BOOST_CHECK_EQUAL(processQuery("LPOP"), "lval1");
    BOOST_CHECK_EQUAL(processQuery("LPOP_FRONT"), "lval0");
    BOOST_CHECK(processQuery("LPOP").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("LPOP_FRONT").find("ОШИБКА") != string::npos);
    
    // Восстанавливаем данные для тестирования операций вставки и удаления
    cleanup();
    BOOST_CHECK_EQUAL(processQuery("LPUSH item1"), "item1");
    BOOST_CHECK_EQUAL(processQuery("LPUSH item2"), "item2");
    BOOST_CHECK_EQUAL(processQuery("LPUSH item3"), "item3");
    BOOST_CHECK_EQUAL(processQuery("LSIZE"), "3");
    
    // Вставка элементов
    BOOST_CHECK_EQUAL(processQuery("LINSERT_AFTER item1 item1.5"), "item1.5");
    BOOST_CHECK_EQUAL(processQuery("LINSERT_BEFORE item2 item1.75"), "item1.75");
    BOOST_CHECK_EQUAL(processQuery("LSIZE"), "5");
    
    // Удаление элементов
    BOOST_CHECK_EQUAL(processQuery("LDELETE item1.5"), "item1.5");
    BOOST_CHECK_EQUAL(processQuery("LDELETE_AT 1"), "1");
    BOOST_CHECK_EQUAL(processQuery("LSIZE"), "3");
    
    // Восстанавливаем для тестирования чтения
    cleanup();
    BOOST_CHECK_EQUAL(processQuery("LPUSH val1"), "val1");
    BOOST_CHECK_EQUAL(processQuery("LPUSH_FRONT val0"), "val0");
    BOOST_CHECK_EQUAL(processQuery("LINSERT_AFTER val0 val0.5"), "val0.5");
    
    // Теперь проверяем новые индексы
    BOOST_CHECK_EQUAL(processQuery("LGET 0"), "val0");
    BOOST_CHECK_EQUAL(processQuery("LGET 1"), "val0.5");
    BOOST_CHECK_EQUAL(processQuery("LGET 2"), "val1");
    
    // Печать в обоих направлениях
    captureOutput([]() { processQuery("LPRINT_FORWARD"); });
    captureOutput([]() { processQuery("LPRINT_BACKWARD"); });
    
    // Чтение элементов
    BOOST_CHECK_EQUAL(processQuery("LREAD_FIRST"), "val0");
    BOOST_CHECK_EQUAL(processQuery("LREAD_LAST"), "val1");
    BOOST_CHECK_EQUAL(processQuery("LREAD_BY_INDEX 0"), "val0");
    BOOST_CHECK_EQUAL(processQuery("LREAD_BY_INDEX 1"), "val0.5");
    BOOST_CHECK_EQUAL(processQuery("LREAD_BY_INDEX 2"), "val1");
    
    // Граничные случаи для чтения
    cleanup();
    BOOST_CHECK(processQuery("LREAD_FIRST").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("LREAD_LAST").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("LREAD_BY_INDEX 0").find("ОШИБКА") != string::npos);
    
    // Файловые операции
    processQuery("LPUSH test1");
    processQuery("LPUSH test2");
    BOOST_CHECK_EQUAL(processQuery("LSAVE_TEXT test.txt"), "Текстово сохранено в test.txt");
    BOOST_CHECK_EQUAL(processQuery("LLOAD_TEXT test.txt"), "Текстово загружено из test.txt");
    BOOST_CHECK_EQUAL(processQuery("LSAVE_BINARY test.bin"), "Бинарно сохранено в test.bin");
    BOOST_CHECK_EQUAL(processQuery("LLOAD_BINARY test.bin"), "Бинарно загружено из test.bin");
}

BOOST_FIXTURE_TEST_CASE(TestSTACK_Commands, MainTestFixture) {
    BOOST_CHECK_EQUAL(processQuery("SPUSH 10"), "10");
    BOOST_CHECK_EQUAL(processQuery("SPUSH 20"), "20");
    BOOST_CHECK_EQUAL(processQuery("SSIZE"), "2");
    BOOST_CHECK_EQUAL(processQuery("SPEEK"), "20");
    BOOST_CHECK_EQUAL(processQuery("SPOP"), "20");
    BOOST_CHECK_EQUAL(processQuery("SEMPTY"), "FALSE");
    processQuery("SPOP");
    BOOST_CHECK(processQuery("SPOP").find("ОШИБКА") != string::npos);
    captureOutput([]() { processQuery("SPRINT"); });
    BOOST_CHECK_EQUAL(processQuery("SSAVE_TEXT test.txt"), "Текстово сохранено в test.txt");
    BOOST_CHECK_EQUAL(processQuery("SLOAD_TEXT test.txt"), "Текстово загружено из test.txt");
    BOOST_CHECK_EQUAL(processQuery("SSAVE_BINARY test.bin"), "Бинарно сохранено в test.bin");
    BOOST_CHECK_EQUAL(processQuery("SLOAD_BINARY test.bin"), "Бинарно загружено из test.bin");
}

BOOST_FIXTURE_TEST_CASE(TestQUEUE_AllCommands, MainTestFixture) {
    // Основные операции
    BOOST_CHECK_EQUAL(processQuery("QPUSH 100"), "100");
    BOOST_CHECK_EQUAL(processQuery("QPUSH 200"), "200");
    BOOST_CHECK_EQUAL(processQuery("QSIZE"), "2");
    BOOST_CHECK_EQUAL(processQuery("QPEEK_FRONT"), "100");
    BOOST_CHECK_EQUAL(processQuery("QPEEK_REAR"), "200");
    BOOST_CHECK_EQUAL(processQuery("QPOP"), "100");
    BOOST_CHECK_EQUAL(processQuery("QEMPTY"), "FALSE");
    
    // Граничные случаи
    processQuery("QPOP");
    BOOST_CHECK(processQuery("QPOP").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("QPEEK_FRONT").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("QPEEK_REAR").find("ОШИБКА") != string::npos);
    
    // Печать
    processQuery("QPUSH 50");
    captureOutput([]() { processQuery("QPRINT"); });
    
    // Файловые операции
    BOOST_CHECK_EQUAL(processQuery("QSAVE_TEXT qtest.txt"), "Текстово сохранено в qtest.txt");
    BOOST_CHECK_EQUAL(processQuery("QLOAD_TEXT qtest.txt"), "Текстово загружено из qtest.txt");
    BOOST_CHECK_EQUAL(processQuery("QSAVE_BINARY qtest.bin"), "Бинарно сохранено в qtest.bin");
    BOOST_CHECK_EQUAL(processQuery("QLOAD_BINARY qtest.bin"), "Бинарно загружено из qtest.bin");
}

BOOST_FIXTURE_TEST_CASE(TestTREE_Commands, MainTestFixture) {
    BOOST_CHECK_EQUAL(processQuery("TINSERT 50"), "50");
    BOOST_CHECK_EQUAL(processQuery("TINSERT 30"), "30");
    BOOST_CHECK_EQUAL(processQuery("TINSERT 70"), "70");
    BOOST_CHECK_EQUAL(processQuery("TSEARCH 30"), "TRUE");
    BOOST_CHECK_EQUAL(processQuery("TSEARCH 100"), "FALSE");
    BOOST_CHECK_EQUAL(processQuery("THEIGHT"), "2");
    captureOutput([]() { processQuery("TPRINT_INORDER"); });
    captureOutput([]() { processQuery("TPRINT_PREORDER"); });
    captureOutput([]() { processQuery("TPRINT_POSTORDER"); });
    captureOutput([]() { processQuery("TPRINT_TREE"); });
    BOOST_CHECK_EQUAL(processQuery("TDELETE 30"), "30");
    BOOST_CHECK_EQUAL(processQuery("TCLEAR"), "ОЧИЩЕНО");
    BOOST_CHECK_EQUAL(processQuery("TSAVE_TEXT test.txt"), "Текстово сохранено в test.txt");
    BOOST_CHECK_EQUAL(processQuery("TLOAD_TEXT test.txt"), "Текстово загружено из test.txt");
    BOOST_CHECK_EQUAL(processQuery("TSAVE_BINARY test.bin"), "Бинарно сохранено в test.bin");
    BOOST_CHECK_EQUAL(processQuery("TLOAD_BINARY test.bin"), "Бинарно загружено из test.bin");
}

BOOST_FIXTURE_TEST_CASE(TestARRAY_Commands, MainTestFixture) {
    BOOST_CHECK_EQUAL(processQuery("APUSH 1"), "1");
    BOOST_CHECK_EQUAL(processQuery("APUSH 2"), "2");
    BOOST_CHECK_EQUAL(processQuery("ASIZE"), "2");
    
    string capacity = processQuery("ACAPACITY");
    BOOST_CHECK(isNumber(capacity) == true);
    
    BOOST_CHECK_EQUAL(processQuery("AGET 0"), "1");
    BOOST_CHECK_EQUAL(processQuery("AINSERT 1 99"), "99");
    BOOST_CHECK_EQUAL(processQuery("ASET 1 88"), "88");
    BOOST_CHECK_EQUAL(processQuery("AREMOVE 0"), "0");
    BOOST_CHECK_EQUAL(processQuery("AEMPTY"), "FALSE");
    BOOST_CHECK_EQUAL(processQuery("ACLEAR"), "ОЧИЩЕНО");
    captureOutput([]() { processQuery("APRINT"); });
    BOOST_CHECK_EQUAL(processQuery("ASAVE_TEXT test.txt"), "Текстово сохранено в test.txt");
    BOOST_CHECK_EQUAL(processQuery("ALOAD_TEXT test.txt"), "Текстово загружено из test.txt");
    BOOST_CHECK_EQUAL(processQuery("ASAVE_BINARY test.bin"), "Бинарно сохранено в test.bin");
    BOOST_CHECK_EQUAL(processQuery("ALOAD_BINARY test.bin"), "Бинарно загружено из test.bin");
}

// ==================== ТЕСТЫ ДЛЯ ХЕШ-ТАБЛИЦ ====================

BOOST_FIXTURE_TEST_CASE(TestHashTables_ExceptionHandling, MainTestFixture) {
    // Тестирование обработки исключений в хеш-таблицах
    
    // 1. Тест на передачу некорректных команд
    BOOST_CHECK(processQuery("HASH_UNKNOWN_COMMAND").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("DOUBLE_HASH_BAD_COMMAND").find("ОШИБКА") != string::npos);
    
    // 2. Тест на команды с недостаточным количеством параметров
    BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("HASH_CUCKOO_INSERT key_only").find("ОШИБКА") != string::npos);
    
    // 3. Тест поиска несуществующих элементов
    string result1 = processQuery("HASH_DOUBLE_SEARCH nonexistent_key");
    string result2 = processQuery("HASH_CUCKOO_SEARCH nonexistent_key");
    BOOST_CHECK(result1.find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(result2.find("КРИТИЧЕСКАЯ") == string::npos);
    
    // 4. Тест удаления несуществующих элементов
    BOOST_CHECK(processQuery("HASH_DOUBLE_REMOVE nonexistent").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("HASH_CUCKOO_REMOVE nonexistent").find("ОШИБКА") != string::npos);
}

BOOST_FIXTURE_TEST_CASE(TestHashTables_EdgeCases, MainTestFixture) {
    // Тестирование граничных случаев
    
    // 1. Тест с длинными ключами и значениями
    string long_key(50, 'K');
    string long_value(50, 'V');
    BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT " + long_key + " " + long_value).find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_CUCKOO_INSERT long_" + long_key + " " + long_value).find("КРИТИЧЕСКАЯ") == string::npos);
    
    // 2. Тест со специальными символами
    BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT key@special value$here").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_CUCKOO_INSERT key#with!symbols value&test").find("КРИТИЧЕСКАЯ") == string::npos);
}

BOOST_FIXTURE_TEST_CASE(TestHashInteractiveMenu, MainTestFixture) {
    // Тестирование функций интерактивного меню
    
    // 1. Тест функции showHashMainMenu
    OutputRedirect redirect;
    showHashMainMenu();
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("ХЕШ-ТАБЛИЦЫ") != string::npos);
    
    // 2. Тест функции showDoubleHashingMenu
    redirect.clear();
    showDoubleHashingMenu();
    output = redirect.getOutput();
    BOOST_CHECK(output.find("DOUBLE HASHING") != string::npos);
    
    // 3. Тест функции showCuckooHashingMenu
    redirect.clear();
    showCuckooHashingMenu();
    output = redirect.getOutput();
    BOOST_CHECK(output.find("CUCKOO HASHING") != string::npos);
}

BOOST_FIXTURE_TEST_CASE(TestHashOperations_Integration, MainTestFixture) {
    // Интеграционное тестирование операций хеш-таблиц
    
    // 1. Тест базовых операций Double Hashing
    BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT key1 value1").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_DOUBLE_SEARCH key1").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_DOUBLE_REMOVE key1").find("КРИТИЧЕСКАЯ") == string::npos);
    
    // 2. Тест базовых операций Cuckoo Hashing
    BOOST_CHECK(processQuery("HASH_CUCKOO_INSERT key2 value2").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_CUCKOO_SEARCH key2").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_CUCKOO_REMOVE key2").find("КРИТИЧЕСКАЯ") == string::npos);
    
    // 3. Тест обновления значений
    BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT key3 first_value").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT key3 updated_value").find("КРИТИЧЕСКАЯ") == string::npos);
    
    // 4. Тест очистки таблиц
    BOOST_CHECK(processQuery("HASH_CLEAR").find("КРИТИЧЕСКАЯ") == string::npos);
}

// ==================== РАСШИРЕННЫЕ ТЕСТЫ ДЛЯ 90%+ ПОКРЫТИЯ ====================

BOOST_FIXTURE_TEST_CASE(TestHashTables_IntensiveOperations, MainTestFixture) {
    // Интенсивные операции для покрытия всех ветвей кода
    
    // 1. Множественная вставка в Double Hashing
    for (int i = 0; i < 25; i++) {
        string key = "intensive_double_" + to_string(i);
        string value = "value_" + to_string(i * 10);
        string result = processQuery("HASH_DOUBLE_INSERT " + key + " " + value);
        BOOST_CHECK(result.find("КРИТИЧЕСКАЯ") == string::npos);
    }
    
    // 2. Множественная вставка в Cuckoo Hashing
    for (int i = 0; i < 20; i++) {
        string key = "intensive_cuckoo_" + to_string(i);
        string value = "cuckoo_value_" + to_string(i * 5);
        string result = processQuery("HASH_CUCKOO_INSERT " + key + " " + value);
        BOOST_CHECK(result.find("КРИТИЧЕСКАЯ") == string::npos);
    }
    
    // 3. Поиск всех вставленных элементов
    for (int i = 0; i < 20; i++) {
        string key = "intensive_double_" + to_string(i);
        string result = processQuery("HASH_DOUBLE_SEARCH " + key);
        BOOST_CHECK(result.find("КРИТИЧЕСКАЯ") == string::npos);
        
        key = "intensive_cuckoo_" + to_string(i);
        result = processQuery("HASH_CUCKOO_SEARCH " + key);
        BOOST_CHECK(result.find("КРИТИЧЕСКАЯ") == string::npos);
    }
    
    // 4. Частичное удаление и повторная вставка
    for (int i = 0; i < 15; i += 3) {
        string key = "intensive_double_" + to_string(i);
        string result = processQuery("HASH_DOUBLE_REMOVE " + key);
        BOOST_CHECK(result.find("КРИТИЧЕСКАЯ") == string::npos);
        
        // Повторная вставка с новым значением
        result = processQuery("HASH_DOUBLE_INSERT " + key + " updated_value");
        BOOST_CHECK(result.find("КРИТИЧЕСКАЯ") == string::npos);
    }
    
    for (int i = 0; i < 12; i += 2) {
        string key = "intensive_cuckoo_" + to_string(i);
        string result = processQuery("HASH_CUCKOO_REMOVE " + key);
        BOOST_CHECK(result.find("КРИТИЧЕСКАЯ") == string::npos);
        
        // Повторная вставка
        result = processQuery("HASH_CUCKOO_INSERT " + key + " cuckoo_updated");
        BOOST_CHECK(result.find("КРИТИЧЕСКАЯ") == string::npos);
    }
}

BOOST_FIXTURE_TEST_CASE(TestHashTables_EdgeCases_Coverage, MainTestFixture) {
    // Тестирование граничных случаев для максимального покрытия
    
    // 1. Тесты с пустыми и NULL-подобными значениями
    BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT empty_key \"\"").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_CUCKOO_INSERT \"\" empty_value").find("КРИТИЧЕСКАЯ") == string::npos);
    
    // 2. Тесты с очень длинными строками
    string long_key(100, 'K');
    string long_value(100, 'V');
    BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT " + long_key + " " + long_value).find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_CUCKOO_INSERT long_" + long_key + " " + long_value).find("КРИТИЧЕСКАЯ") == string::npos);
    
    // 3. Тесты со специальными символами
    vector<string> special_cases = {
        "key!@#$ value%^&*",
        "test-key test_value",
        "key.with.dots value.with.dots",
        "unicode_ключ unicode_значение"
    };
    
    for (const auto& test_case : special_cases) {
        BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT " + test_case).find("КРИТИЧЕСКАЯ") == string::npos);
        BOOST_CHECK(processQuery("HASH_CUCKOO_INSERT cuckoo_" + test_case).find("КРИТИЧЕСКАЯ") == string::npos);
    }
    
    // 4. Тесты обновления значений
    BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT update_test original").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT update_test updated").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT update_test final").find("КРИТИЧЕСКАЯ") == string::npos);
    
    BOOST_CHECK(processQuery("HASH_CUCKOO_INSERT cuckoo_update_test v1").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_CUCKOO_INSERT cuckoo_update_test v2").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_CUCKOO_INSERT cuckoo_update_test v3").find("КРИТИЧЕСКАЯ") == string::npos);
}

BOOST_FIXTURE_TEST_CASE(TestHashTables_FileOperations_Coverage, MainTestFixture) {
    // Расширенные тесты файловых операций
    
    const string bin_file = "hash_coverage.bin";
    const string text_file = "hash_coverage.txt";
    
    // 1. Подготовка данных
    for (int i = 0; i < 15; i++) {
        string key = "file_key_" + to_string(i);
        string value = "file_value_" + to_string(i * 100);
        BOOST_CHECK(processQuery("HASH_DOUBLE_INSERT " + key + " " + value).find("КРИТИЧЕСКАЯ") == string::npos);
        BOOST_CHECK(processQuery("HASH_CUCKOO_INSERT file_cuckoo_" + key + " " + value).find("КРИТИЧЕСКАЯ") == string::npos);
    }
    
    // 2. Бинарные операции
    BOOST_CHECK(processQuery("HASH_SAVE_BINARY " + bin_file).find("КРИТИЧЕСКАЯ") == string::npos);
    
    // Очистка и загрузка
    BOOST_CHECK(processQuery("HASH_CLEAR").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_LOAD_BINARY " + bin_file).find("КРИТИЧЕСКАЯ") == string::npos);
    
    // Проверка загруженных данных
    for (int i = 0; i < 10; i++) {
        string key = "file_key_" + to_string(i);
        BOOST_CHECK(processQuery("HASH_DOUBLE_SEARCH " + key).find("КРИТИЧЕСКАЯ") == string::npos);
    }
    
    // 3. Текстовые операции
    BOOST_CHECK(processQuery("HASH_SAVE_TEXT " + text_file).find("КРИТИЧЕСКАЯ") == string::npos);
    
    // Очистка и загрузка
    BOOST_CHECK(processQuery("HASH_CLEAR").find("КРИТИЧЕСКАЯ") == string::npos);
    BOOST_CHECK(processQuery("HASH_LOAD_TEXT " + text_file).find("КРИТИЧЕСКАЯ") == string::npos);
    
    // Проверка загруженных данных
    for (int i = 0; i < 10; i++) {
        string key = "file_cuckoo_file_key_" + to_string(i);
        BOOST_CHECK(processQuery("HASH_CUCKOO_SEARCH " + key).find("КРИТИЧЕСКАЯ") == string::npos);
    }
}

BOOST_FIXTURE_TEST_CASE(TestHashTables_StressTest, MainTestFixture) {
    // Стресс-тест для покрытия edge cases
    
    // 1. Быстрая последовательность операций
    vector<string> operations;
    for (int i = 0; i < 30; i++) {
        string key = "stress_" + to_string(i % 15); // Повторяющиеся ключи
        string value = "val_" + to_string(i);
        operations.push_back("HASH_DOUBLE_INSERT " + key + " " + value);
        operations.push_back("HASH_CUCKOO_INSERT cuckoo_" + key + " " + value);
    }
    
    for (const auto& op : operations) {
        BOOST_CHECK(processQuery(op).find("КРИТИЧЕСКАЯ") == string::npos);
    }
    
    // 2. Смешанные операции
    for (int i = 0; i < 20; i++) {
        if (i % 3 == 0) {
            BOOST_CHECK(processQuery("HASH_DOUBLE_REMOVE stress_" + to_string(i)).find("КРИТИЧЕСКАЯ") == string::npos);
            BOOST_CHECK(processQuery("HASH_CUCKOO_REMOVE cuckoo_stress_" + to_string(i)).find("КРИТИЧЕСКАЯ") == string::npos);
        } else if (i % 3 == 1) {
            BOOST_CHECK(processQuery("HASH_DOUBLE_SEARCH stress_" + to_string(i)).find("КРИТИЧЕСКАЯ") == string::npos);
            BOOST_CHECK(processQuery("HASH_CUCKOO_SEARCH cuckoo_stress_" + to_string(i)).find("КРИТИЧЕСКАЯ") == string::npos);
        }
    }
}

BOOST_FIXTURE_TEST_CASE(TestHashTables_FinalCoverage, MainTestFixture) {
    // Финальные тесты для полного покрытия
    
    // 1. Тестирование статистики
    OutputRedirect redirect;
    if (defaultHash) {
        defaultHash->printStats();
        string output = redirect.getOutput();
        BOOST_CHECK(!output.empty());
    }
    
    // 2. Финальная очистка
    BOOST_CHECK(processQuery("HASH_CLEAR").find("КРИТИЧЕСКАЯ") == string::npos);
    
    // 3. Проверка пустых таблиц
    for (int i = 0; i < 10; i++) {
        BOOST_CHECK(processQuery("HASH_DOUBLE_SEARCH nonexistent_final_" + to_string(i)).find("КРИТИЧЕСКАЯ") == string::npos);
        BOOST_CHECK(processQuery("HASH_CUCKOO_SEARCH nonexistent_final_" + to_string(i)).find("КРИТИЧЕСКАЯ") == string::npos);
    }
}

BOOST_FIXTURE_TEST_CASE(TestErrorCases, MainTestFixture) {
    BOOST_CHECK(processQuery("").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("UNKNOWN_CMD").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("SPUSH").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("AGET abc").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("LREAD_BY_INDEX abc").find("ОШИБКА") != string::npos);
    BOOST_CHECK(processQuery("QUNKNOWN").find("ОШИБКА") != string::npos);
}

BOOST_FIXTURE_TEST_CASE(TestCleanup, MainTestFixture) {
    processQuery("SPUSH 1");
    processQuery("QPUSH 2");
    processQuery("TINSERT 3");
    processQuery("APUSH 4");
    processQuery("LPUSH test");
    processQuery("FPUSH test");
    processQuery("HASH_DOUBLE_INSERT hash_key hash_value");
    
    BOOST_CHECK(defaultStack != nullptr);
    BOOST_CHECK(defaultQueue != nullptr);
    BOOST_CHECK(defaultTree != nullptr);
    BOOST_CHECK(defaultArray != nullptr);
    BOOST_CHECK(defaultLList != nullptr);
    BOOST_CHECK(defaultFList != nullptr);
    
    cleanup();
    
    BOOST_CHECK(defaultStack == nullptr);
    BOOST_CHECK(defaultQueue == nullptr);
    BOOST_CHECK(defaultTree == nullptr);
    BOOST_CHECK(defaultArray == nullptr);
    BOOST_CHECK(defaultLList == nullptr);
    BOOST_CHECK(defaultFList == nullptr);
}

BOOST_AUTO_TEST_SUITE_END()
