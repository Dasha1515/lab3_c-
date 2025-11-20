#include "t.h"

//конструктор дерева узла
TREE::TreeNode::TreeNode(int val) : data(val), left(nullptr), right(nullptr), height(1) {}

//конструктор дерева по умолчанию
TREE::TREE() : root(nullptr), filename("") {}

//конструктор с именем файла
TREE::TREE(const string& file) : root(nullptr), filename(file) {
    if (!filename.empty()) {
        textDeserialize(filename);
    }
}

//деструктор дерева
TREE::~TREE() {
    if (!filename.empty()) {
        autoSave();
    }
    clear();
}

void TREE::autoSave() {
    if (filename.empty()) return;
    textSerialize(filename);
}

void TREE::textSerialize(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) return;

    saveToFile(root, file); //рекурсивное сохранение дерева
    file.close();
}

void TREE::textDeserialize(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return;
    
    clear();
    root = loadFromFile(file); //рукурсивная загрузка дерева
    file.close();
}

//рекурсивное сохранение узла в текстовый файл
void TREE::saveToFile(TreeNode* node, ofstream& file) {
    if (node == nullptr) { //если пустой
        file << "NULL" << endl;
        return;
    }
    file << node->data << endl; //запист данных узла
    saveToFile(node->left, file); //рекурс сохр левое поддерерво
    saveToFile(node->right, file);
}

//рекурсивная загрузка узла из тектсового файла
TREE::TreeNode* TREE::loadFromFile(ifstream& file) {
    string line; //для чтения
    if (!getline(file, line) || line == "NULL") return nullptr;
    
    int value = stoi(line); //строка в число
    TreeNode* node = new TreeNode(value);
    node->left = loadFromFile(file); //рекурсивно левое поддерево загружаем
    node->right = loadFromFile(file);
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    return node;
}
//получание высоты узла
int TREE::getHeight(TreeNode* node) {
    return node == nullptr ? 0 : node->height;
}

//балан фактор
int TREE::getBalance(TreeNode* node) {
    return node == nullptr ? 0 : getHeight(node->left) - getHeight(node->right);
}

int TREE::max(int a, int b) {
    return (a > b) ? a : b;
}
//правый поворот для балансировки
TREE::TreeNode* TREE::rightRotate(TreeNode* y) {
    TreeNode* x = y->left;
    TreeNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    //обновление высот
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    return x;
}

TREE::TreeNode* TREE::leftRotate(TreeNode* x) {
    TreeNode* y = x->right;
    TreeNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    return y;
}
//рекурсивная вставка узла
TREE::TreeNode* TREE::insertNode(TreeNode* node, int data) {
    if (node == nullptr) return new TreeNode(data);
    //рекурсивная вставка в левое и в правое поддерево
    if (data < node->data) node->left = insertNode(node->left, data);
    else if (data > node->data) node->right = insertNode(node->right, data);
    else return node;
    //обновление высоты текущ узла
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);
    //балансировка
    //LL
    if (balance > 1 && data < node->left->data) return rightRotate(node);
    //RR
    if (balance < -1 && data > node->right->data) return leftRotate(node);
    //LR
    if (balance > 1 && data > node->left->data) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    //RL
    if (balance < -1 && data < node->right->data) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}
//поиск узла с минимальным значением
TREE::TreeNode* TREE::minValueNode(TreeNode* node) {
    TreeNode* current = node;
    while (current->left != nullptr) current = current->left;
    return current;
}
//рекурсивное удааление узла
TREE::TreeNode* TREE::deleteNode(TreeNode* root, int data) {
    if (root == nullptr) return root;
    //рекурсивный поиск удаляемого
    if (data < root->data) root->left = deleteNode(root->left, data);
    else if (data > root->data) root->right = deleteNode(root->right, data);
    else {
	//узел с одним или без потомков
        if ((root->left == nullptr) || (root->right == nullptr)) {
            TreeNode* temp = root->left ? root->left : root->right;
            if (temp == nullptr) {
                temp = root;
                root = nullptr;
            } else *root = *temp;
            delete temp;
        } else {
	    //узел с двумя потомками
            TreeNode* temp = minValueNode(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }
    }
    if (root == nullptr) return root;
    //обновление выосты
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));
    int balance = getBalance(root);
    //балансировка
    if (balance > 1 && getBalance(root->left) >= 0) return rightRotate(root);
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0) return leftRotate(root);
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}
//рекурсивный поиск значения
bool TREE::searchNode(TreeNode* node, int data) {
    if (node == nullptr) return false;
    if (node->data == data) return true;
    //поиск в левом или в правом поддереве
    return data < node->data ? searchNode(node->left, data) : searchNode(node->right, data);
}
//обход центрированный
void TREE::inOrderTraversal(TreeNode* node) {
    if (node != nullptr) {
        inOrderTraversal(node->left);
        cout << node->data << " ";
        inOrderTraversal(node->right);
    }
}
//прямой обход
void TREE::preOrderTraversal(TreeNode* node) {
    if (node != nullptr) {
        cout << node->data << " ";
        preOrderTraversal(node->left);
        preOrderTraversal(node->right);
    }
}
//обратный обход
void TREE::postOrderTraversal(TreeNode* node) {
    if (node != nullptr) {
        postOrderTraversal(node->left);
        postOrderTraversal(node->right);
        cout << node->data << " ";
    }
}

void TREE::printTreeVisual(TreeNode* node, int space, int gap) {
    if (node == nullptr) return;
    space += gap;
    printTreeVisual(node->right, space, gap);
    cout << endl;
    for (int i = gap; i < space; i++) cout << " ";
    cout << node->data << "\n";
    printTreeVisual(node->left, space, gap);
}

void TREE::clearTree(TreeNode* node) {
    if (node != nullptr) {
        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }
}

void TREE::clear() {
    clearTree(root);
    root = nullptr;
}

void TREE::TINSERT(int value) {
    root = insertNode(root, value);
    autoSave();
}

void TREE::TDELETE(int value) {
    root = deleteNode(root, value);
    autoSave();
}

bool TREE::TSEARCH(int value) {
    return searchNode(root, value);
}

void TREE::TPRINT_INORDER() {
    cout << "In-order обход: ";
    inOrderTraversal(root);
    cout << endl;
}

void TREE::TPRINT_PREORDER() {
    cout << "Pre-order обход: ";
    preOrderTraversal(root);
    cout << endl;
}

void TREE::TPRINT_POSTORDER() {
    cout << "Post-order обход: ";
    postOrderTraversal(root);
    cout << endl;
}

void TREE::TPRINT_TREE() {
    if (root == nullptr) {
        cout << "Дерево пусто" << endl;
        return;
    }
    cout << "Визуализация дерева:" << endl;
    printTreeVisual(root, 0, 5);
}

void TREE::TCLEAR() {
    clear();
    autoSave();
}

bool TREE::TEMPTY() {
    return root == nullptr;
}

int TREE::THEIGHT() {
    return getHeight(root);
}

void TREE::binarySave(const string& filename) {
    string originalFilename = this->filename;
    this->filename = "";
    
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        this->filename = originalFilename;
        return;
    }
    
    binarySaveNode(root, file); //рекурсивное сохранение
    file.close();
    
    this->filename = originalFilename;
}
//рекурсивное бинар сохранение узла
void TREE::binarySaveNode(TreeNode* node, ofstream& file) {
    bool isNull = (node == nullptr);
    file.write(reinterpret_cast<const char*>(&isNull), sizeof(isNull));
    
    if (!isNull) { //если не пустой узел
        file.write(reinterpret_cast<const char*>(&node->data), sizeof(node->data));
        binarySaveNode(node->left, file); //рекурсия для левого поддререва
        binarySaveNode(node->right, file);
    }
}
//бинарная загрузка дерева
void TREE::binaryLoad(const string& filename) {
    string originalFilename = this->filename;
    this->filename = "";
    
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        this->filename = originalFilename;
        return;
    }
    
    clear();
    root = binaryLoadNode(file);
    file.close();
    
    this->filename = originalFilename;
    autoSave();
}

TREE::TreeNode* TREE::binaryLoadNode(ifstream& file) {
    bool isNull;
    file.read(reinterpret_cast<char*>(&isNull), sizeof(isNull));
    
    if (isNull) return nullptr;
    
    int data;
    file.read(reinterpret_cast<char*>(&data), sizeof(data));
    
    TreeNode* newNode = new TreeNode(data);
    newNode->left = binaryLoadNode(file);
    newNode->right = binaryLoadNode(file);
    newNode->height = 1 + max(getHeight(newNode->left), getHeight(newNode->right)); //вычисление
    
    return newNode;
}
