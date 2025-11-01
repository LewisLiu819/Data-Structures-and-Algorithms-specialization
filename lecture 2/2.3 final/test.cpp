#include <iostream>
#include <string>
#include <cmath>

using namespace std;

const int prime = 101; // 哈希函数中使用的质数

int hash_func(string str, int len) {
    int hash = 0;
    for (int i = 0; i < len; i++) {
        hash += (int)str[i] * pow(prime, i);
    }
    return hash;
}

void RabinKarp(string text, string pattern) {
    int n = text.length();
    int m = pattern.length();
    int patternHash = hash_func(pattern, m); // 计算模式串的哈希值
    int textHash = hash_func(text, m); // 计算第一个窗口的哈希值
    for (int i = 0; i <= n - m; i++) {
        if (patternHash == textHash) { // 如果哈希值相等，再逐一比较字符
            int j;
            for (j = 0; j < m; j++) {
                if (text[i+j] != pattern[j]) {
                    break;
                }
            }
            if (j == m) {
                cout << "Pattern found at index " << i << endl;
            }
        }
        if (i < n - m) { // 计算下一个窗口的哈希值
            textHash = (textHash - (int)text[i] * pow(prime, 0)) / prime;
            textHash += (int)text[i+m] * pow(prime, m-1);
        }
    }
}

int main() {
    string text = "baaaaaaa";
    string pattern = "aaaaa";
    RabinKarp(text, pattern);
    return 0;
}
