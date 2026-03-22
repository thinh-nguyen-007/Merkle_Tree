#include <iostream>
#include <cstdint>
#include <string> 
#include <vector>
#include "MerkleTree.h"
#include "ManualSHA256.h"

using namespace std;

void MerkleTree::Traverse(Node* root, int index) {
    if (root == nullptr) {
        return;
    }
    else {
        Traverse(root->left, index);
        node.push_back(root->value);
        if (root->index == index) {
            StonePoint = node.size() - 1;
        }
        Traverse(root->right, index);
    }
}

void MerkleTree::InsertItem(Node* root, Node* data) {
    if (data->index < root->index) {
        if (root->left == nullptr) {
            root->left = data;
        }
        else {
            InsertItem(root->left, data);
        }
    }
    else {
        if (root->right == nullptr) {
            root->right = data;
        }
        else {
            InsertItem(root->right, data);
        }
    }
}

void MerkleTree::Insert(int index, string data) {
    int idx = GetHashID(index);
    string hashValue = Hash(ConvertBinaryToHex(ProcessRawIntoBinary(data)));
    
    if (tree[idx].root == nullptr) {
        tree[idx].root = new Node;
        tree[idx].root->index = index;
        tree[idx].root->value = hashValue;
        tree[idx].root->left = nullptr;
        tree[idx].root->right = nullptr;
    }
    else {
        Node* temp = Search(tree[idx].root, index);

        if (temp != nullptr) {
            temp->value = hashValue;
        }
        else { 
            Node* newNode = new Node;
            newNode->index = index;
            newNode->value = hashValue;
            newNode->left = nullptr;
            newNode->right = nullptr;
            
            InsertItem(tree[idx].root, newNode);
        }
    }
}

MerkleTree::Node* MerkleTree::Search(Node* root, int index) {
    if (root == nullptr || root->index == index) {
        return root;
    }

    if (index < root->index) {
        return Search(root->left, index);
    } else {
        return Search(root->right, index);
    }
}

MerkleTree::Node* MerkleTree::DeleteItem(Node* root, int index) {
    if (root == nullptr) {
        return nullptr;
    }
    else { 
        if (index < root->index) {
            root->left = DeleteItem(root->left, index);
        }
        else if (index > root->index) {
            root->right = DeleteItem(root->right, index);
        }
        else {
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                return nullptr;
            }
            
            if (root->left == nullptr) {
                Node* temp = root->right;
                delete root;
                return temp;
            }

            if (root->right == nullptr) {
                Node* temp = root->left;
                delete root;
                return temp;
            }

            Node* temp = root->right;
            
            while (temp->left != nullptr) {
                temp = temp->left;
            }

            root->index = temp->index;
            root->value = temp->value;
            root->right = DeleteItem(root->right, temp->index);
            return root;
        }
    }

    return nullptr;
}

void MerkleTree::Delete(int index) {
    int idx = GetHashID(index);

    if (tree[idx].root == nullptr) {
        return;
    }
    else {
        Node* temp = Search(tree[idx].root, index);
        if (temp == nullptr) {
            return;
        }
        else {
            tree[idx].root = DeleteItem(tree[idx].root, index);
        }
    }
}

string MerkleTree::CalculateMerkleRoot() {
    string result = "";

    int n = node.size();

    while (n > 1) { 
        for (int i = 0; i < n; i += 2) {
            node[i / 2] = Hash(Combine(node[i], node[min(n - 1, i + 1)]));
        }

        n = (n + 1) / 2;
    }

    result = node[0];
    root = node[0];

    return result;
}

void MerkleTree::GenerateMerkleProof(int index) {
    int idx = GetHashID(index);
    if (tree[idx].root == nullptr) {
        return;
    }
    else {
        Traverse(tree[idx].root, index);

        int n = node.size();
        
        while (n > 1) {
            if (StonePoint % 2 == 0) 
                proof.push_back(node[min(n - 1, StonePoint + 1)]);
            else 
                proof.push_back(node[StonePoint - 1]);

            for (int i = 0; i < n; i += 2) {
                node[i / 2] = Hash(Combine(node[i], node[min(n - 1, i + 1)]));
            }

            n = (n + 1) / 2;
            StonePoint = StonePoint / 2;
        }

        root = node[0];
    }
}

bool MerkleTree::VerifyMerkleProof(int index, string leaf) {
    string hashValue = Hash(ConvertBinaryToHex(ProcessRawIntoBinary(leaf)));

    GenerateMerkleProof(index);

    for (int i = 0; i < proof.size(); i++) {
        if (StonePoint % 2 == 0) {
            hashValue = Hash(Combine(hashValue, proof[i]));
        }
        else {
            hashValue = Hash(Combine(proof[i], hashValue));
        }
    }

    return hashValue == root;
}
