#include <iostream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

// A Huffman tree node
struct Node {
    char data;
    unsigned freq;
    Node *left, *right;

    Node(char data, unsigned freq) {
        left = right = nullptr;
        this->data = data;
        this->freq = freq;
    }
};

// For comparison of two heap nodes (needed in min heap)
struct Compare {
    bool operator()(Node* l, Node* r) {
        return (l->freq > r->freq);
    }
};

// Prints Huffman codes from the root of Huffman Tree.
void printCodes(struct Node* root, string str) {
    if (!root)
        return;

    // If this is a leaf node, then it contains one of the input characters
    if (root->data != '$')
        cout << root->data << ": " << str << "\n";

    printCodes(root->left, str + "0");
    printCodes(root->right, str + "1");
}

// CLRS style HUFFMAN(C)
Node* buildHuffmanTree(const vector<char>& data, const vector<int>& freq, int n) {
    int size = n;
    
    // Q = C
    // Create a min priority queue and insert all characters of data[]
    priority_queue<Node*, vector<Node*>, Compare> Q;

    for (int i = 0; i < size; ++i)
        Q.push(new Node(data[i], freq[i]));

    // for i = 1 to n - 1
    for (int i = 1; i < size; ++i) {
        // allocate a new node z
        // '$' is a special value for internal nodes, not used
        Node* z = new Node('$', 0); 

        // z.left = x = EXTRACT-MIN(Q)
        Node* x = Q.top();
        z->left = x;
        Q.pop();

        // z.right = y = EXTRACT-MIN(Q)
        Node* y = Q.top();
        z->right = y;
        Q.pop();

        // z.freq = x.freq + y.freq
        z->freq = x->freq + y->freq;

        // INSERT(Q, z)
        Q.push(z);
    }

    // return EXTRACT-MIN(Q) - Return the root of the tree
    return Q.top();
}

int main() {
    // Fast I/O for Competitive Programming
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<char> data(n);
    vector<int> freq(n);

    for (int i = 0; i < n; ++i) {
        cin >> data[i] >> freq[i];
    }

    Node* root = buildHuffmanTree(data, freq, n);

    cout << "Huffman Codes:\n";
    printCodes(root, "");

    return 0;
}
