// Assignment 19: Huffman Coding (Greedy)
#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <string>
using namespace std;

struct Node
{
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f, Node *l = nullptr, Node *r = nullptr) : ch(c), freq(f), left(l), right(r) {}
};

struct Cmp
{
    bool operator()(Node *a, Node *b) const { return a->freq > b->freq; }
};

void generate(Node *root, string code, map<char, string> &codes)
{
    if (!root)
        return;
    if (!root->left && !root->right)
    {
        codes[root->ch] = code.empty() ? "0" : code;
        return;
    }
    generate(root->left, code + "0", codes);
    generate(root->right, code + "1", codes);
}

void freeTree(Node *r)
{
    if (r)
    {
        freeTree(r->left);
        freeTree(r->right);
        delete r;
    }
}

int main()
{
    int n;
    cout << "Enter number of characters: ";
    cin >> n;
    vector<char> ch(n);
    vector<int> fr(n);
    cout << "Enter each character and its frequency:\n";
    for (int i = 0; i < n; i++)
        cin >> ch[i] >> fr[i];

    priority_queue<Node *, vector<Node *>, Cmp> pq;
    for (int i = 0; i < n; i++)
        pq.push(new Node(ch[i], fr[i]));

    while (pq.size() > 1)
    {
        Node *a = pq.top();
        pq.pop();
        Node *b = pq.top();
        pq.pop();
        pq.push(new Node('#', a->freq + b->freq, a, b));
    }
    Node *root = pq.top();

    map<char, string> codes;
    generate(root, "", codes);

    long long bits = 0;
    cout << "\nChar\tFreq\tHuffman Code\n";
    for (int i = 0; i < n; i++)
    {
        cout << ch[i] << "\t" << fr[i] << "\t" << codes[ch[i]] << "\n";
        bits += (long long)fr[i] * codes[ch[i]].size();
    }
    int total = 0;
    for (int f : fr)
        total += f;
    cout << "\nTotal bits with Huffman = " << bits << "\n";
    cout << "Total bits with fixed-length = " << (long long)total * (n > 1 ? 32 - __builtin_clz(n - 1) : 1) << "\n";
    cout << "\nTime: O(n log n)   Space: O(n)\n";
    freeTree(root);
    return 0;
}

/*
Input format: Number of characters, then character and frequency.
Sample input:
6
a 5
b 9
c 12
d 13
e 16
f 45
*/
