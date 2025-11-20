#define BOOST_TEST_MODULE TREE_Test
#include <boost/test/included/unit_test.hpp>
#include "t.h"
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

BOOST_AUTO_TEST_SUITE(TREE_Tests)

BOOST_AUTO_TEST_CASE(Constructor) {
    TREE tree;
    BOOST_CHECK(tree.TEMPTY() == true); //выполняется проверка пустого дерева
    BOOST_CHECK(tree.THEIGHT() == 0);
    BOOST_CHECK(tree.TSEARCH(10) == false);
}

BOOST_AUTO_TEST_CASE(TINSERT) {
    TREE tree;
    tree.TINSERT(50); //выполняется вставка корневого элемента
    BOOST_CHECK(tree.TEMPTY() == false);
    BOOST_CHECK(tree.TSEARCH(50) == true);
    BOOST_CHECK(tree.THEIGHT() == 1);
    
    tree.TINSERT(30);
    tree.TINSERT(70); //выполняется вставка дочерних элементов
    BOOST_CHECK(tree.TSEARCH(30) == true);
    BOOST_CHECK(tree.TSEARCH(70) == true);
}

BOOST_AUTO_TEST_CASE(TDELETE) {
    TREE tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    tree.TINSERT(20);
    tree.TINSERT(40);
    
    BOOST_CHECK(tree.TSEARCH(30) == true);
    tree.TDELETE(30); //выполняется удаление узла
    BOOST_CHECK(tree.TSEARCH(30) == false);
    BOOST_CHECK(tree.TSEARCH(50) == true);
    
    BOOST_CHECK_NO_THROW(tree.TDELETE(100)); //выполняется удаление несуществующего элемента
}

BOOST_AUTO_TEST_CASE(TSEARCH) {
    TREE tree;
    tree.TINSERT(10);
    tree.TINSERT(20);
    tree.TINSERT(5);
    
    BOOST_CHECK(tree.TSEARCH(10) == true); //выполняется поиск существующих элементов
    BOOST_CHECK(tree.TSEARCH(20) == true);
    BOOST_CHECK(tree.TSEARCH(5) == true);
    BOOST_CHECK(tree.TSEARCH(15) == false); //выполняется поиск несуществующего элемента
}

BOOST_AUTO_TEST_CASE(TPRINT_INORDER) {
    OutputRedirect redirect;
    TREE tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    tree.TPRINT_INORDER(); //выполняется центрированный обход
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("30") != string::npos);
    BOOST_CHECK(output.find("50") != string::npos);
    BOOST_CHECK(output.find("70") != string::npos);
}

BOOST_AUTO_TEST_CASE(TPRINT_PREORDER) {
    OutputRedirect redirect;
    TREE tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    tree.TPRINT_PREORDER(); //выполняется прямой обход
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("50") != string::npos);
    BOOST_CHECK(output.find("30") != string::npos);
    BOOST_CHECK(output.find("70") != string::npos);
}

BOOST_AUTO_TEST_CASE(TPRINT_POSTORDER) {
    OutputRedirect redirect;
    TREE tree;
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    tree.TPRINT_POSTORDER(); //выполняется обратный обход
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("30") != string::npos);
    BOOST_CHECK(output.find("70") != string::npos);
    BOOST_CHECK(output.find("50") != string::npos);
}

BOOST_AUTO_TEST_CASE(TPRINT_TREE) {
    OutputRedirect redirect;
    TREE tree;
    tree.TPRINT_TREE();
    string output = redirect.getOutput();
    BOOST_CHECK(output.find("Дерево пусто") != string::npos); //выполняется визуализация пустого дерева
    
    redirect.clear();
    tree.TINSERT(50);
    tree.TINSERT(30);
    tree.TINSERT(70);
    tree.TPRINT_TREE(); //выполняется визуализация дерева
    output = redirect.getOutput();
    BOOST_CHECK(output.find("50") != string::npos);
}

BOOST_AUTO_TEST_CASE(THEIGHT) {
    TREE tree;
    BOOST_CHECK(tree.THEIGHT() == 0); //выполняется проверка высоты пустого дерева
    
    tree.TINSERT(50);
    BOOST_CHECK(tree.THEIGHT() == 1); //выполняется проверка высоты дерева с одним элементом
    
    tree.TINSERT(30);
    tree.TINSERT(70);
    BOOST_CHECK(tree.THEIGHT() >= 1); //выполняется проверка высоты сбалансированного дерева
}

BOOST_AUTO_TEST_CASE(TCLEAR) {
    TREE tree;
    tree.TINSERT(10);
    tree.TINSERT(20);
    tree.TINSERT(30);
    
    BOOST_CHECK(tree.TEMPTY() == false);
    tree.TCLEAR(); //выполняется очистка дерева
    BOOST_CHECK(tree.TEMPTY() == true);
    BOOST_CHECK(tree.THEIGHT() == 0);
}

BOOST_AUTO_TEST_CASE(AVL_LeftRotation) {
    TREE tree;
    tree.TINSERT(10);
    tree.TINSERT(20);
    tree.TINSERT(30); //выполняется тест левого поворота AVL
    
    BOOST_CHECK(tree.TSEARCH(10) == true);
    BOOST_CHECK(tree.TSEARCH(20) == true);
    BOOST_CHECK(tree.TSEARCH(30) == true);
}

BOOST_AUTO_TEST_CASE(AVL_RightRotation) {
    TREE tree;
    tree.TINSERT(30);
    tree.TINSERT(20);
    tree.TINSERT(10); //выполняется тест правого поворота AVL
    
    BOOST_CHECK(tree.TSEARCH(10) == true);
    BOOST_CHECK(tree.TSEARCH(20) == true);
    BOOST_CHECK(tree.TSEARCH(30) == true);
}

BOOST_AUTO_TEST_CASE(ComplexOperations) {
    TREE tree;
    
    for (int i = 0; i < 10; i++) {
        tree.TINSERT(i * 10); //выполняется массовая вставка элементов
    }
    
    BOOST_CHECK(tree.TEMPTY() == false);
    BOOST_CHECK(tree.THEIGHT() > 0);
    
    for (int i = 0; i < 5; i++) {
        tree.TDELETE(i * 10); //выполняется массовое удаление элементов
    }
    
    for (int i = 5; i < 10; i++) {
        BOOST_CHECK(tree.TSEARCH(i * 10) == true); //выполняется проверка оставшихся элементов
    }
}

BOOST_AUTO_TEST_CASE(Destructor) {
    TREE* tree = new TREE();
    tree->TINSERT(10);
    tree->TINSERT(20);
    tree->TINSERT(30);
    delete tree; //выполняется проверка деструктора
}

BOOST_AUTO_TEST_CASE(TextSerialize_Deserialize) {
    const string filename = "test_serialize_deserialize.txt";
    
    TREE tree1;
    tree1.TINSERT(50);
    tree1.TINSERT(30);
    tree1.TINSERT(70);
    tree1.TINSERT(20);
    tree1.TINSERT(40);
    
    tree1.textSerialize(filename); //выполняется текстовая сериализация
    
    TREE tree2;
    tree2.textDeserialize(filename); //выполняется текстовая десериализация
    
    BOOST_CHECK(tree2.TEMPTY() == false);
    BOOST_CHECK(tree2.TSEARCH(50) == true);
    BOOST_CHECK(tree2.TSEARCH(30) == true);
    BOOST_CHECK(tree2.TSEARCH(70) == true);
    BOOST_CHECK(tree2.TSEARCH(20) == true);
    BOOST_CHECK(tree2.TSEARCH(40) == true);
    
    remove(filename.c_str());
}

BOOST_AUTO_TEST_CASE(BinarySerialize_Deserialize) {
    const string filename = "test_binary_serialize.bin";
    
    TREE tree1;
    tree1.TINSERT(100);
    tree1.TINSERT(50);
    tree1.TINSERT(150);
    tree1.TINSERT(25);
    tree1.TINSERT(75);
    
    tree1.binarySave(filename); //выполняется бинарная сериализация
    
    TREE tree2;
    tree2.binaryLoad(filename); //выполняется бинарная десериализация
    
    BOOST_CHECK(tree2.TEMPTY() == false);
    BOOST_CHECK(tree2.TSEARCH(100) == true);
    BOOST_CHECK(tree2.TSEARCH(50) == true);
    BOOST_CHECK(tree2.TSEARCH(150) == true);
    BOOST_CHECK(tree2.TSEARCH(25) == true);
    BOOST_CHECK(tree2.TSEARCH(75) == true);
    
    remove(filename.c_str());
}

BOOST_AUTO_TEST_CASE(Serialize_AfterDelete) {
    const string filename = "test_delete_tree.txt";
    
    TREE tree1;
    tree1.TINSERT(100);
    tree1.TINSERT(50);
    tree1.TINSERT(150);
    tree1.TDELETE(50); //выполняется удаление перед сериализацией
    
    tree1.textSerialize(filename);
    
    TREE tree2;
    tree2.textDeserialize(filename);
    
    BOOST_CHECK(tree2.TSEARCH(100) == true);
    BOOST_CHECK(tree2.TSEARCH(150) == true);
    BOOST_CHECK(tree2.TSEARCH(50) == false); //выполняется проверка что удаленный элемент отсутствует
    
    remove(filename.c_str());
}

BOOST_AUTO_TEST_SUITE_END()
