#ifndef MAIN_FUNCTIONS_H
#define MAIN_FUNCTIONS_H

#include <string>
#include <vector>

using namespace  std;

extern class FNODE* defaultFList;
extern class LNODE* defaultLList;
extern class STACK* defaultStack;
extern class QUEUE* defaultQueue;
extern class TREE* defaultTree;
extern class ARRAY* defaultArray;
extern class HASH* defaultHash;

vector<string> split(const string& str, char delimiter);
bool isNumber(const string& str);
int safeStoi(const string& str);
string processQuery(const string& query, const string& filename = "");
void cleanup();
void printHelp();

// Объявления функций обработки команд с поддержкой файла
string processFNODECommand(const vector<string>& tokens, const string& filename = "");
string processLNODECommand(const vector<string>& tokens, const string& filename = "");
string processSTACKCommand(const vector<std::string>& tokens, const string& filename = "");
string processQUEUECommand(const vector<string>& tokens, const string& filename = "");
string processTREECommand(const vector<std::string>& tokens, const string& filename = "");
string processARRAYCommand(const vector<string>& tokens, const string& filename = "");

// Функции для работы с хеш-таблицами через меню
void startHashTableMenu();
void showHashMainMenu();
void showDoubleHashingMenu();
void showCuckooHashingMenu();
void handleDoubleHashingOperations();
void handleCuckooHashingOperations();
void handleHashFileOperations();

#endif

