#include <iostream>
#include <cstdint>
#include <string>
#include <vector>
#include "MerkleTree.h"
#include "ManualSHA256.h"
#include "SHA256.h"

using namespace std;

int main() {
    MerkleTree tree;

    string s = "abc";

    cout << Hash(ProcessRawIntoBinary(s)) << endl;
    cout << sha256(s) << endl;

    return 0;
}