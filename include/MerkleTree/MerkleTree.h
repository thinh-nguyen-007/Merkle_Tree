#include <iostream>
#include <vector>
#include <cstdint>
#include <string>
#pragma once

using namespace std;

class MerkleTree {
private:

    struct Node {
        int index;
        string value;
        Node* left;
        Node* right;
    };

    struct BST {
        Node* root;
    };

    BST* tree = new BST[100];

    int StonePoint = -1;
    string root;
    vector <string> node;
    vector <string> proof;
    static const inline int n = 100;

public:
    
    void Traverse(Node*root, int index);
    void Insert(int index, string data);
    void GenerateMerkleProof(int index);
    void InsertItem(Node* root, Node* data);
    void Delete(int index);
    bool VerifyMerkleProof(int index, string leaf);
    int GetHashID(int index) {
        return (index % n);
    }
    string CalculateMerkleRoot();
    Node* Search(Node* root, int index);
    Node* DeleteItem(Node* root, int index);
};