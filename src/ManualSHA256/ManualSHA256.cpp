#include <iostream>
#include <vector>
#include <cstdint>
#include <string>
#include "ManualSHA256.h"

using namespace std;

string RotateRight(string x, int n) {
    return x.substr(32 - n) + x.substr(0, 32 - n);
}

string ShiftRight(string x, int n) {
    return string(n, '0') + x.substr(0, 32 - n);
}

string ConvertIntoBinary(unsigned int x, unsigned int length) {
    string result = "";

    while (x) {
        result = (x % 2 == 0 ? "0" : "1") + result;
        x /= 2;
    }

    while (result.size() < length) {
        result = "0" + result;
    }

    return result;
}

string ConvertIntoHex(unsigned int x, unsigned int length) {
    string result = "";

    while (x > 0) {
        result = hexChars[x % 16] + result;
        x /= 16;
    }

    while (result.size() < length) {
        result = "0" + result;
    }

    return result;
}

string ConvertBinaryToHex(string x) {
    string result = "";

    while (x.size() % 4 != 0) {
        x = "0" + x;
    }

    for (int i = 0; i < x.size(); i += 4) {
        int ID = 0;
        ID = (x[i] - '0') * 8 + (x[i + 1] - '0') * 4 + (x[i + 2] - '0') * 2 + (x[i + 3] - '0');
        result += hexChars[ID];
    }

    return result;
}

string ConvertHexToBinary(string x) {
    string result = "";

    for (int i = 0; i < x.size(); i++) {
        int ID;
        if (x[i] >= '0' && x[i] <= '9') {
            ID = x[i] - '0';
        } else {
            ID = (x[i] - 'a') + 10;
        }

        result += ConvertIntoBinary(ID, 4);
    }

    return result;
}

string Combine(string s, string t) {
    string result = "";
    result = s + t;
    return result;
}

string ProcessRawIntoBinary(string x) {
    string result = "";
    
    for (int i = 0; i < x.size(); i++) {
        result += ConvertIntoBinary((unsigned int)(x[i]), 8);
    }

    return result;
}

string XOR(string s, string t) {
    string result = "";

    while (s.size() < t.size()) s = "0" + s;
    while (t.size() < s.size()) t = "0" + t;

    for (int i = 0; i < s.size(); i++) {
        if (s[i] == t[i]) {
            result += "0";
        } else {
            result += "1";
        }
    }

    return result;
}

string AND(string s, string t) {
    string result = "";

    while (s.size() < t.size()) s = "0" + s;
    while (t.size() < s.size()) t = "0" + t;

    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '1' && t[i] == '1') {
            result += "1";
        } else {
            result += "0";
        }
    }

    return result;
}

string OR(string s, string t) {
    string result = "";

    while (s.size() < t.size()) s = "0" + s;
    while (t.size() < s.size()) t = "0" + t;

    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '1' || t[i] == '1') {
            result += "1";
        } else {
            result += "0";
        }
    }

    return result;
}

string NOT(string s) {
    string result = "";

    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '1') {
            result += "0";
        } else {
            result += "1";
        }
    }

    return result;
}

string ADD(string s, string t) {
    string result = "";
    int carry = 0;

    while (s.size() < t.size()) s = "0" + s;
    while (t.size() < s.size()) t = "0" + t;


    for (int i = s.size() - 1; i >= 0; i--) {
        int sum = (s[i] - '0') + (t[i] - '0') + carry;
        result = char((sum % 2) + '0') + result;
        carry = sum / 2;
    }

    return result;
}

string Majority(string s, string t, string u) {
    string result = "";
    
    result = XOR(XOR(AND(s, t), AND(s, u)), AND(t, u));
    return result;
}

string Choice(string s, string t, string u) {
    string result = "";

    result = XOR(AND(s, t), AND(NOT(s), u));

    return result;
}

string Sigma0(string x) {
    string result = "";

    result = XOR(XOR(RotateRight(x, 2), RotateRight(x, 13)), RotateRight(x, 22));

    return result;
}

string Sigma1(string x) {
    string result = "";

    result = XOR(XOR(RotateRight(x, 6), RotateRight(x, 11)), RotateRight(x, 25));

    return result;
}

string Hash(string s) {
    string result = s;

    unsigned int slength = result.size();
    result += "1";
    
    while ((result.size() % 512) != 448) {
        result += "0";
    }

    result += ConvertIntoBinary(slength, 64);

    vector <string> blocks;
    vector <string> W(64);

    for (int i = 0; i < result.size(); i += 512) {
        blocks.push_back(result.substr(i, 512));
    }

    string a = ConvertHexToBinary(H[0]);
    string b = ConvertHexToBinary(H[1]);
    string c = ConvertHexToBinary(H[2]);
    string d = ConvertHexToBinary(H[3]);
    string e = ConvertHexToBinary(H[4]);
    string f = ConvertHexToBinary(H[5]);
    string g = ConvertHexToBinary(H[6]);
    string h = ConvertHexToBinary(H[7]);

    for (int i = 0; i < blocks.size(); i++) {
        for (int j = 0; j < 16; j++) {
            W[j] = blocks[i].substr(j * 32, 32);
        }

        for (int j = 16; j < 64; j++) {
            string s0 = XOR(XOR(RotateRight(W[j - 15], 7), RotateRight(W[j - 15], 18)), ShiftRight(W[j - 15], 3));
            string s1 = XOR(XOR(RotateRight(W[j - 2], 17), RotateRight(W[j - 2], 19)), ShiftRight(W[j - 2], 10));
            W[j] = ADD(ADD(ADD(W[j - 16], s0), W[j - 7]), s1);
        }

        for (int j = 0; j < 64; j++) {
            string T1 = ADD(ADD(ADD(ADD(h, Sigma1(e)), Choice(e, f, g)), K[j]), W[j]);
            string T2 = ADD(Sigma0(a), Majority(a, b, c));
            h = g;
            g = f;
            f = e;
            e = ADD(d, T1);
            d = c;
            c = b;
            b = a;
            a = ADD(T1, T2);
        }

        a = ADD(a, ConvertHexToBinary(H[0]));
        b = ADD(b, ConvertHexToBinary(H[1]));
        c = ADD(c, ConvertHexToBinary(H[2]));
        d = ADD(d, ConvertHexToBinary(H[3]));
        e = ADD(e, ConvertHexToBinary(H[4]));
        f = ADD(f, ConvertHexToBinary(H[5]));
        g = ADD(g, ConvertHexToBinary(H[6]));
        h = ADD(h, ConvertHexToBinary(H[7]));
    }

    result = a + b + c + d + e + f + g + h;
    result = ConvertBinaryToHex(result);

    return result;
}