#ifndef T_H
#define T_H

#include <string>
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <queue>

using namespace std;

class TREE {
private:
    struct TreeNode {
        int data;
        TreeNode* left;
        TreeNode* right;
        int height;
        TreeNode(int val);
    };

    TreeNode* root;
    string filename;
    
    int getHeight(TreeNode* node);
    int getBalance(TreeNode* node);
    int max(int a, int b);
    TreeNode* rightRotate(TreeNode* y);
    TreeNode* leftRotate(TreeNode* x);
    TreeNode* insertNode(TreeNode* node, int data);
    TreeNode* minValueNode(TreeNode* node);
    TreeNode* deleteNode(TreeNode* root, int data);
    bool searchNode(TreeNode* node, int data);
    void inOrderTraversal(TreeNode* node);
    void preOrderTraversal(TreeNode* node);
    void postOrderTraversal(TreeNode* node);
    void printTreeVisual(TreeNode* node, int space, int gap);
    void clearTree(TreeNode* node);
    void clear();
    void autoSave();
    void saveToFile(TreeNode* node, ofstream& file);
    TreeNode* loadFromFile(ifstream& file);
    void binarySaveNode(TreeNode* node, ofstream& file);
    TreeNode* binaryLoadNode(ifstream& file);

public:
    TREE();
    TREE(const string& file);
    ~TREE();
    void TINSERT(int value);
    void TDELETE(int value);
    bool TSEARCH(int value);
    void TPRINT_INORDER();
    void TPRINT_PREORDER();
    void TPRINT_POSTORDER();
    void TPRINT_TREE();
    void TCLEAR();
    bool TEMPTY();
    int THEIGHT();
    
    void textSerialize(const string& filename);
    void textDeserialize(const string& filename);
    void binarySave(const string& filename);
    void binaryLoad(const string& filename);
};

#endif
