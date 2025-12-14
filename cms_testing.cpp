#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <map>
#include <set>
#include <queue>
#include <stack>
#include <functional>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <memory>
#include <utility>
#include <tuple>
#include <climits>
#include <bitset>
#include <numeric>
#include <cmath>
#include <ctime>
#include <random>
#include <iomanip>
#include <chrono>
#include <cassert>
#include <regex>
#include <thread>
#include <mutex>
using namespace std;

// ============================================================================
//                     COURSE MANAGEMENT SYSTEM - COMPLETE DSA
// ============================================================================
// Comprehensive implementation covering ALL Data Structures & Algorithms
// From Beginner to Advanced Level
// ============================================================================

// ============================================================================
//                              CONSTANTS & ENUMS
// ============================================================================

enum class Year { Freshman, Sophomore, Junior, Senior };
enum class Department { CS, Math, Physics, Engineering, Business, Biology, Chemistry };
enum class UserRole { Admin, Professor, Student, Registrar };
enum class CourseStatus { Active, Inactive, Archived };
enum class EnrollmentStatus { Enrolled, Waitlisted, Dropped, Completed };

const int DAYS = 7;
const int HOURS = 24;
const int TOTAL_SLOTS = DAYS * HOURS;
const int MAX_LOG_ENTRIES = 10000;
const int BPLUS_TREE_ORDER = 4;

// ============================================================================
//                          BEGINNER DSA: BASIC STRUCTURES
// ============================================================================

// 1. ARRAYS/VECTORS - Dynamic arrays
class DynamicArray {
private:
    int* arr;
    int capacity;
    int size;
    
public:
    DynamicArray() : capacity(10), size(0) {
        arr = new int[capacity];
    }
    
    void push_back(int value) {
        if (size == capacity) {
            capacity *= 2;
            int* new_arr = new int[capacity];
            for (int i = 0; i < size; i++) {
                new_arr[i] = arr[i];
            }
            delete[] arr;
            arr = new_arr;
        }
        arr[size++] = value;
    }
    
    int get(int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of bounds");
        }
        return arr[index];
    }
    
    int get_size() const { return size; }
    
    ~DynamicArray() {
        delete[] arr;
    }
};

// 2. STRINGS - Custom string class
class CustomString {
private:
    char* data;
    size_t length;
    
public:
    CustomString(const char* str = "") {
        length = strlen(str);
        data = new char[length + 1];
        strcpy(data, str);
    }
    
    CustomString(const CustomString& other) {
        length = other.length;
        data = new char[length + 1];
        strcpy(data, other.data);
    }
    
    ~CustomString() {
        delete[] data;
    }
    
    size_t get_length() const { return length; }
    
    const char* c_str() const { return data; }
    
    CustomString& operator=(const CustomString& other) {
        if (this != &other) {
            delete[] data;
            length = other.length;
            data = new char[length + 1];
            strcpy(data, other.data);
        }
        return *this;
    }
};

// 3. LINKED LIST - Singly, Doubly, Circular
template<typename T>
class SinglyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node(T val) : data(val), next(nullptr) {}
    };
    
    Node* head;
    int size;
    
public:
    SinglyLinkedList() : head(nullptr), size(0) {}
    
    void insert_at_beginning(T val) {
        Node* new_node = new Node(val);
        new_node->next = head;
        head = new_node;
        size++;
    }
    
    void insert_at_end(T val) {
        Node* new_node = new Node(val);
        if (!head) {
            head = new_node;
        } else {
            Node* temp = head;
            while (temp->next) {
                temp = temp->next;
            }
            temp->next = new_node;
        }
        size++;
    }
    
    bool search(T val) {
        Node* temp = head;
        while (temp) {
            if (temp->data == val) return true;
            temp = temp->next;
        }
        return false;
    }
    
    void display() {
        Node* temp = head;
        while (temp) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
    
    ~SinglyLinkedList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

template<typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(T val) : data(val), prev(nullptr), next(nullptr) {}
    };
    
    Node* head;
    Node* tail;
    int size;
    
public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}
    
    void insert_at_end(T val) {
        Node* new_node = new Node(val);
        if (!head) {
            head = tail = new_node;
        } else {
            tail->next = new_node;
            new_node->prev = tail;
            tail = new_node;
        }
        size++;
    }
    
    void insert_at_beginning(T val) {
        Node* new_node = new Node(val);
        if (!head) {
            head = tail = new_node;
        } else {
            new_node->next = head;
            head->prev = new_node;
            head = new_node;
        }
        size++;
    }
    
    void display_forward() {
        Node* temp = head;
        while (temp) {
            cout << temp->data << " <-> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
    
    void display_backward() {
        Node* temp = tail;
        while (temp) {
            cout << temp->data << " <-> ";
            temp = temp->prev;
        }
        cout << "NULL" << endl;
    }
    
    ~DoublyLinkedList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ============================================================================
//                         INTERMEDIATE DSA: TREES & GRAPHS
// ============================================================================

// 4. BINARY SEARCH TREE
template<typename K, typename V>
class BinarySearchTree {
private:
    struct TreeNode {
        K key;
        V value;
        TreeNode* left;
        TreeNode* right;
        TreeNode(K k, V v) : key(k), value(v), left(nullptr), right(nullptr) {}
    };
    
    TreeNode* root;
    
    TreeNode* insert(TreeNode* node, K key, V value) {
        if (!node) return new TreeNode(key, value);
        
        if (key < node->key)
            node->left = insert(node->left, key, value);
        else if (key > node->key)
            node->right = insert(node->right, key, value);
        else
            node->value = value;
        
        return node;
    }
    
    V search(TreeNode* node, K key) {
        if (!node) return V();
        if (key == node->key) return node->value;
        if (key < node->key) return search(node->left, key);
        return search(node->right, key);
    }
    
    void inorder(TreeNode* node, vector<pair<K, V>>& result) {
        if (!node) return;
        inorder(node->left, result);
        result.emplace_back(node->key, node->value);
        inorder(node->right, result);
    }
    
public:
    BinarySearchTree() : root(nullptr) {}
    
    void insert(K key, V value) {
        root = insert(root, key, value);
    }
    
    V search(K key) {
        return search(root, key);
    }
    
    vector<pair<K, V>> inorder_traversal() {
        vector<pair<K, V>> result;
        inorder(root, result);
        return result;
    }
};

// 5. AVL TREE (Self-balancing)
template<typename K, typename V>
class AVLTree {
private:
    struct AVLNode {
        K key;
        V value;
        AVLNode* left;
        AVLNode* right;
        int height;
        AVLNode(K k, V v) : key(k), value(v), left(nullptr), right(nullptr), height(1) {}
    };
    
    AVLNode* root;
    
    int height(AVLNode* node) {
        return node ? node->height : 0;
    }
    
    int balance_factor(AVLNode* node) {
        return node ? height(node->left) - height(node->right) : 0;
    }
    
    AVLNode* right_rotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        
        x->right = y;
        y->left = T2;
        
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        
        return x;
    }
    
    AVLNode* left_rotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        
        y->left = x;
        x->right = T2;
        
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;
        
        return y;
    }
    
    AVLNode* insert(AVLNode* node, K key, V value) {
        if (!node) return new AVLNode(key, value);
        
        if (key < node->key)
            node->left = insert(node->left, key, value);
        else if (key > node->key)
            node->right = insert(node->right, key, value);
        else {
            node->value = value;
            return node;
        }
        
        node->height = 1 + max(height(node->left), height(node->right));
        int bf = balance_factor(node);
        
        // Left Left Case
        if (bf > 1 && key < node->left->key)
            return right_rotate(node);
        
        // Right Right Case
        if (bf < -1 && key > node->right->key)
            return left_rotate(node);
        
        // Left Right Case
        if (bf > 1 && key > node->left->key) {
            node->left = left_rotate(node->left);
            return right_rotate(node);
        }
        
        // Right Left Case
        if (bf < -1 && key < node->right->key) {
            node->right = right_rotate(node->right);
            return left_rotate(node);
        }
        
        return node;
    }
    
public:
    AVLTree() : root(nullptr) {}
    
    void insert(K key, V value) {
        root = insert(root, key, value);
    }
    
    V search(K key) {
        AVLNode* current = root;
        while (current) {
            if (key < current->key)
                current = current->left;
            else if (key > current->key)
                current = current->right;
            else
                return current->value;
        }
        return V();
    }
};

// 6. RED-BLACK TREE
template<typename K, typename V>
class RedBlackTree {
private:
    enum Color { RED, BLACK };
    
    struct RBNode {
        K key;
        V value;
        RBNode* left;
        RBNode* right;
        RBNode* parent;
        Color color;
        RBNode(K k, V v) : key(k), value(v), left(nullptr), right(nullptr), 
                          parent(nullptr), color(RED) {}
    };
    
    RBNode* root;
    RBNode* nil;
    
    void left_rotate(RBNode* x) {
        RBNode* y = x->right;
        x->right = y->left;
        if (y->left != nil) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nil) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }
    
    void right_rotate(RBNode* y) {
        RBNode* x = y->left;
        y->left = x->right;
        if (x->right != nil) x->right->parent = y;
        x->parent = y->parent;
        if (y->parent == nil) root = x;
        else if (y == y->parent->right) y->parent->right = x;
        else y->parent->left = x;
        x->right = y;
        y->parent = x;
    }
    
    void fix_insert(RBNode* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                RBNode* y = z->parent->parent->right;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        left_rotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    right_rotate(z->parent->parent);
                }
            } else {
                RBNode* y = z->parent->parent->left;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        right_rotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    left_rotate(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }
    
public:
    RedBlackTree() {
        nil = new RBNode(K(), V());
        nil->color = BLACK;
        root = nil;
    }
    
    void insert(K key, V value) {
        RBNode* z = new RBNode(key, value);
        RBNode* y = nil;
        RBNode* x = root;
        
        while (x != nil) {
            y = x;
            if (z->key < x->key) x = x->left;
            else x = x->right;
        }
        
        z->parent = y;
        if (y == nil) root = z;
        else if (z->key < y->key) y->left = z;
        else y->right = z;
        
        z->left = nil;
        z->right = nil;
        z->color = RED;
        
        fix_insert(z);
    }
};

// 7. B-TREE
class BTree {
private:
    struct BTreeNode {
        vector<int> keys;
        vector<BTreeNode*> children;
        bool leaf;
        int t;  // Minimum degree
        
        BTreeNode(int _t, bool _leaf) : t(_t), leaf(_leaf) {}
    };
    
    BTreeNode* root;
    int t;
    
    void traverse(BTreeNode* node) {
        int i;
        for (i = 0; i < node->keys.size(); i++) {
            if (!node->leaf) traverse(node->children[i]);
            cout << node->keys[i] << " ";
        }
        if (!node->leaf) traverse(node->children[i]);
    }
    
public:
    BTree(int _t) : t(_t), root(nullptr) {}
    
    void traverse() {
        if (root) traverse(root);
    }
    
    void insert(int k) {
        if (!root) {
            root = new BTreeNode(t, true);
            root->keys.push_back(k);
        } else {
            if (root->keys.size() == 2*t-1) {
                BTreeNode* s = new BTreeNode(t, false);
                s->children.push_back(root);
                split_child(s, 0);
                insert_non_full(s, k);
                root = s;
            } else {
                insert_non_full(root, k);
            }
        }
    }
    
private:
    void insert_non_full(BTreeNode* node, int k) {
        int i = node->keys.size() - 1;
        if (node->leaf) {
            node->keys.push_back(0);
            while (i >= 0 && k < node->keys[i]) {
                node->keys[i+1] = node->keys[i];
                i--;
            }
            node->keys[i+1] = k;
        } else {
            while (i >= 0 && k < node->keys[i]) i--;
            i++;
            if (node->children[i]->keys.size() == 2*t-1) {
                split_child(node, i);
                if (k > node->keys[i]) i++;
            }
            insert_non_full(node->children[i], k);
        }
    }
    
    void split_child(BTreeNode* parent, int i) {
        BTreeNode* y = parent->children[i];
        BTreeNode* z = new BTreeNode(t, y->leaf);
        parent->children.insert(parent->children.begin() + i + 1, z);
        parent->keys.insert(parent->keys.begin() + i, y->keys[t-1]);
        
        z->keys.assign(y->keys.begin() + t, y->keys.end());
        y->keys.resize(t-1);
        
        if (!y->leaf) {
            z->children.assign(y->children.begin() + t, y->children.end());
            y->children.resize(t);
        }
    }
};

// 8. B+ TREE
class BPlusTree {
private:
    struct BPlusNode {
        bool leaf;
        vector<int> keys;
        vector<string> values;
        vector<BPlusNode*> children;
        BPlusNode* next;
        
        BPlusNode(bool is_leaf = false) : leaf(is_leaf), next(nullptr) {}
    };
    
    BPlusNode* root;
    int order;
    
public:
    BPlusTree(int t = 3) : root(nullptr), order(t) {}
    
    void insert(int key, string value) {
        if (!root) {
            root = new BPlusNode(true);
            root->keys.push_back(key);
            root->values.push_back(value);
            return;
        }
        
        BPlusNode* current = root;
        vector<BPlusNode*> parents;
        
        while (!current->leaf) {
            parents.push_back(current);
            int idx = upper_bound(current->keys.begin(), current->keys.end(), key) - current->keys.begin();
            current = current->children[idx];
        }
        
        // Insert in leaf
        auto pos = lower_bound(current->keys.begin(), current->keys.end(), key);
        int idx = pos - current->keys.begin();
        current->keys.insert(pos, key);
        current->values.insert(current->values.begin() + idx, value);
        
        // Check if leaf needs splitting
        if (current->keys.size() > order - 1) {
            split_leaf(current, parents);
        }
    }
    
    string search(int key) {
        if (!root) return "Not Found";
        
        BPlusNode* current = root;
        while (!current->leaf) {
            int idx = upper_bound(current->keys.begin(), current->keys.end(), key) - current->keys.begin();
            current = current->children[idx];
        }
        
        auto it = find(current->keys.begin(), current->keys.end(), key);
        if (it != current->keys.end()) {
            int idx = it - current->keys.begin();
            return current->values[idx];
        }
        return "Not Found";
    }
    
private:
    void split_leaf(BPlusNode* leaf, vector<BPlusNode*>& parents) {
        int mid = leaf->keys.size() / 2;
        BPlusNode* new_leaf = new BPlusNode(true);
        
        new_leaf->keys.assign(leaf->keys.begin() + mid, leaf->keys.end());
        new_leaf->values.assign(leaf->values.begin() + mid, leaf->values.end());
        
        leaf->keys.resize(mid);
        leaf->values.resize(mid);
        
        new_leaf->next = leaf->next;
        leaf->next = new_leaf;
        
        if (parents.empty()) {
            root = new BPlusNode(false);
            root->keys.push_back(new_leaf->keys[0]);
            root->children.push_back(leaf);
            root->children.push_back(new_leaf);
        } else {
            BPlusNode* parent = parents.back();
            parents.pop_back();
            
            int idx = lower_bound(parent->keys.begin(), parent->keys.end(), new_leaf->keys[0]) - parent->keys.begin();
            parent->keys.insert(parent->keys.begin() + idx, new_leaf->keys[0]);
            parent->children.insert(parent->children.begin() + idx + 1, new_leaf);
            
            if (parent->keys.size() > order - 1) {
                split_internal(parent, parents);
            }
        }
    }
    
    void split_internal(BPlusNode* node, vector<BPlusNode*>& parents) {
        int mid = node->keys.size() / 2;
        int key_up = node->keys[mid];
        
        BPlusNode* new_node = new BPlusNode(false);
        new_node->keys.assign(node->keys.begin() + mid + 1, node->keys.end());
        new_node->children.assign(node->children.begin() + mid + 1, node->children.end());
        
        node->keys.resize(mid);
        node->children.resize(mid + 1);
        
        if (parents.empty()) {
            BPlusNode* new_root = new BPlusNode(false);
            new_root->keys.push_back(key_up);
            new_root->children.push_back(node);
            new_root->children.push_back(new_node);
            root = new_root;
        } else {
            BPlusNode* parent = parents.back();
            parents.pop_back();
            
            int idx = lower_bound(parent->keys.begin(), parent->keys.end(), key_up) - parent->keys.begin();
            parent->keys.insert(parent->keys.begin() + idx, key_up);
            parent->children.insert(parent->children.begin() + idx + 1, new_node);
            
            if (parent->keys.size() > order - 1) {
                split_internal(parent, parents);
            }
        }
    }
};

// ============================================================================
//                      ADVANCED DSA: ADVANCED STRUCTURES
// ============================================================================

// 9. SEGMENT TREE
class SegmentTree {
private:
    vector<int> tree;
    vector<int> arr;
    int n;
    
    void build(int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
        } else {
            int mid = (start + end) / 2;
            build(node * 2, start, mid);
            build(node * 2 + 1, mid + 1, end);
            tree[node] = max(tree[node * 2], tree[node * 2 + 1]);
        }
    }
    
    void update(int node, int start, int end, int idx, int val) {
        if (start == end) {
            arr[idx] = val;
            tree[node] = val;
        } else {
            int mid = (start + end) / 2;
            if (start <= idx && idx <= mid) {
                update(node * 2, start, mid, idx, val);
            } else {
                update(node * 2 + 1, mid + 1, end, idx, val);
            }
            tree[node] = max(tree[node * 2], tree[node * 2 + 1]);
        }
    }
    
    int query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return INT_MIN;
        if (l <= start && end <= r) return tree[node];
        int mid = (start + end) / 2;
        int left = query(node * 2, start, mid, l, r);
        int right = query(node * 2 + 1, mid + 1, end, l, r);
        return max(left, right);
    }
    
public:
    SegmentTree(const vector<int>& array) {
        arr = array;
        n = array.size();
        tree.resize(4 * n);
        build(1, 0, n - 1);
    }
    
    void update(int idx, int val) {
        update(1, 0, n - 1, idx, val);
    }
    
    int range_max_query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }
};

// 10. FENWICK TREE (Binary Indexed Tree)
class FenwickTree {
private:
    vector<int> bit;
    int n;
    
public:
    FenwickTree(int size) : n(size + 1) {
        bit.assign(n, 0);
    }
    
    void update(int idx, int delta) {
        for (++idx; idx < n; idx += idx & -idx) {
            bit[idx] += delta;
        }
    }
    
    int query(int idx) {
        int sum = 0;
        for (++idx; idx > 0; idx -= idx & -idx) {
            sum += bit[idx];
        }
        return sum;
    }
    
    int range_sum(int l, int r) {
        return query(r) - query(l - 1);
    }
};

// 11. SPARSE TABLE
class SparseTable {
private:
    vector<vector<int>> st;
    vector<int> log;
    int n;
    function<int(int, int)> combine;
    
public:
    SparseTable(const vector<int>& arr, function<int(int, int)> f) {
        n = arr.size();
        combine = f;
        int k = log2(n) + 1;
        st.assign(n, vector<int>(k));
        log.resize(n + 1);
        
        log[1] = 0;
        for (int i = 2; i <= n; i++) {
            log[i] = log[i/2] + 1;
        }
        
        for (int i = 0; i < n; i++) {
            st[i][0] = arr[i];
        }
        
        for (int j = 1; j < k; j++) {
            for (int i = 0; i + (1 << j) <= n; i++) {
                st[i][j] = combine(st[i][j-1], st[i + (1 << (j-1))][j-1]);
            }
        }
    }
    
    int query(int l, int r) {
        int j = log[r - l + 1];
        return combine(st[l][j], st[r - (1 << j) + 1][j]);
    }
};

// 12. TRIE
class Trie {
private:
    struct TrieNode {
        unordered_map<char, TrieNode*> children;
        bool is_end;
        vector<string> courses;
        
        TrieNode() : is_end(false) {}
    };
    
    TrieNode* root;
    
public:
    Trie() {
        root = new TrieNode();
    }
    
    void insert(const string& word, const string& course_code) {
        TrieNode* node = root;
        for (char c : word) {
            if (!node->children[c]) {
                node->children[c] = new TrieNode();
            }
            node = node->children[c];
        }
        node->is_end = true;
        node->courses.push_back(course_code);
    }
    
    vector<string> search_prefix(const string& prefix) {
        TrieNode* node = root;
        for (char c : prefix) {
            if (!node->children[c]) {
                return {};
            }
            node = node->children[c];
        }
        
        vector<string> results;
        collect_all(node, results);
        return results;
    }
    
    bool search_exact(const string& word) {
        TrieNode* node = root;
        for (char c : word) {
            if (!node->children[c]) {
                return false;
            }
            node = node->children[c];
        }
        return node->is_end;
    }
    
private:
    void collect_all(TrieNode* node, vector<string>& results) {
        if (!node) return;
        if (node->is_end) {
            results.insert(results.end(), node->courses.begin(), node->courses.end());
        }
        for (auto& child : node->children) {
            collect_all(child.second, results);
        }
    }
};

// 13. SUFFIX ARRAY
class SuffixArray {
private:
    vector<int> suffix_array;
    string text;
    
    void build_suffix_array() {
        int n = text.length();
        vector<int> rank(n), temp_rank(n);
        suffix_array.resize(n);
        
        for (int i = 0; i < n; i++) {
            suffix_array[i] = i;
            rank[i] = text[i];
        }
        
        for (int k = 1; k < n; k *= 2) {
            auto cmp = [&](int i, int j) {
                if (rank[i] != rank[j]) return rank[i] < rank[j];
                int ri = (i + k < n) ? rank[i + k] : -1;
                int rj = (j + k < n) ? rank[j + k] : -1;
                return ri < rj;
            };
            
            sort(suffix_array.begin(), suffix_array.end(), cmp);
            
            temp_rank[suffix_array[0]] = 0;
            for (int i = 1; i < n; i++) {
                temp_rank[suffix_array[i]] = temp_rank[suffix_array[i-1]] + 
                                            cmp(suffix_array[i-1], suffix_array[i]);
            }
            rank = temp_rank;
        }
    }
    
public:
    SuffixArray(const string& s) : text(s + "$") {
        build_suffix_array();
    }
    
    vector<int> search(const string& pattern) {
        vector<int> occurrences;
        int n = text.length();
        int m = pattern.length();
        
        int l = 0, r = n - 1;
        while (l <= r) {
            int mid = (l + r) / 2;
            string suffix = text.substr(suffix_array[mid], min(m, n - suffix_array[mid]));
            
            if (suffix == pattern) {
                occurrences.push_back(suffix_array[mid]);
                
                // Check left side
                int left = mid - 1;
                while (left >= 0 && text.substr(suffix_array[left], min(m, n - suffix_array[left])) == pattern) {
                    occurrences.push_back(suffix_array[left--]);
                }
                
                // Check right side
                int right = mid + 1;
                while (right < n && text.substr(suffix_array[right], min(m, n - suffix_array[right])) == pattern) {
                    occurrences.push_back(suffix_array[right++]);
                }
                
                break;
            } else if (suffix < pattern) {
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        
        return occurrences;
    }
};

// 14. BLOOM FILTER
class BloomFilter {
private:
    vector<bool> bits;
    vector<function<size_t(const string&)>> hash_functions;
    int size;

public:
    BloomFilter() : size(0) {}
    BloomFilter(int n, int num_hashes = 3) : size(n) {
        bits.resize(n, false);
        
        hash_functions.push_back([](const string& s) {
            hash<string> hasher;
            return hasher(s);
        });
        
        hash_functions.push_back([](const string& s) {
            size_t hash = 5381;
            for (char c : s) {
                hash = ((hash << 5) + hash) + c;
            }
            return hash;
        });
        
        hash_functions.push_back([](const string& s) {
            size_t hash = 0;
            for (char c : s) {
                hash = c + (hash << 6) + (hash << 16) - hash;
            }
            return hash;
        });
    }
    
    void insert(const string& item) {
        for (auto& hash_fn : hash_functions) {
            size_t idx = hash_fn(item) % size;
            bits[idx] = true;
        }
    }
    
    bool contains(const string& item) {
        for (auto& hash_fn : hash_functions) {
            size_t idx = hash_fn(item) % size;
            if (!bits[idx]) {
                return false;
            }
        }
        return true;
    }
};

// 15. SKIP LIST
class SkipList {
private:
    struct Node {
        int key;
        string value;
        vector<Node*> forward;
        Node(int k, string v, int level) : key(k), value(v), forward(level + 1, nullptr) {}
    };

    Node* header;
    int max_level;
    float probability;
    int level;
    mt19937 gen;
    uniform_real_distribution<> dis;
    SkipList(const SkipList&) = delete;
    // SkipList& operator=(const SkipList&) = delete;

    int random_level() {
        int lvl = 0;
        while (dis(gen) < probability && lvl < max_level) {
            lvl++;
        }
        return lvl;
    }

public:
    SkipList(int max_lvl = 16, float p = 0.5) : max_level(max_lvl), probability(p),
                                                level(0), gen(random_device{}()), dis(0.0, 1.0) {
        header = new Node(-1, "", max_level);
    }
    
    void insert(int key, string value) {
        vector<Node*> update(max_level + 1);
        Node* current = header;
        
        for (int i = level; i >= 0; i--) {
            while (current->forward[i] && current->forward[i]->key < key) {
                current = current->forward[i];
            }
            update[i] = current;
        }
        
        current = current->forward[0];
        
        if (!current || current->key != key) {
            int new_level = random_level();
            
            if (new_level > level) {
                for (int i = level + 1; i <= new_level; i++) {
                    update[i] = header;
                }
                level = new_level;
            }
            
            Node* new_node = new Node(key, value, new_level);
            
            for (int i = 0; i <= new_level; i++) {
                new_node->forward[i] = update[i]->forward[i];
                update[i]->forward[i] = new_node;
            }
        }
    }
    
    string search(int key) {
        Node* current = header;
        for (int i = level; i >= 0; i--) {
            while (current->forward[i] && current->forward[i]->key < key) {
                current = current->forward[i];
            }
        }
        current = current->forward[0];
        return (current && current->key == key) ? current->value : "Not Found";
    }
    
    void display() {
        cout << "Skip List:" << endl;
        for (int i = 0; i <= level; i++) {
            Node* node = header->forward[i];
            cout << "Level " << i << ": ";
            while (node) {
                cout << node->key << " ";
                node = node->forward[i];
            }
            cout << endl;
        }
    }
    
    ~SkipList() {
        Node* current = header;
        while (current) {
            Node* temp = current;
            current = current->forward[0];
            delete temp;
        }
    }
};

// 16. DISJOINT SET UNION (Union-Find)
class DSU {
private:
    vector<int> parent;
    vector<int> rank;
    vector<int> size;
    int n;
    
public:
    DSU(int n) : n(n) {
        parent.resize(n);
        rank.resize(n, 0);
        size.resize(n, 1);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }
    
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }
    
    void unite(int x, int y) {
        int px = find(x);
        int py = find(y);
        if (px == py) return;
        
        if (rank[px] < rank[py]) {
            parent[px] = py;
            size[py] += size[px];
        } else if (rank[px] > rank[py]) {
            parent[py] = px;
            size[px] += size[py];
        } else {
            parent[py] = px;
            rank[px]++;
            size[px] += size[py];
        }
    }
    
    bool connected(int x, int y) {
        return find(x) == find(y);
    }
    
    int get_size(int x) {
        return size[find(x)];
    }
};

// ============================================================================
//                      GRAPH ALGORITHMS SECTION
// ============================================================================

class Graph {
private:
    unordered_map<string, vector<pair<string, int>>> adj_list;
    unordered_map<string, vector<string>> prerequisites;
    
public:
    void add_edge(const string& u, const string& v, int weight = 1, bool directed = true) {
        adj_list[u].emplace_back(v, weight);
        if (!directed) {
            adj_list[v].emplace_back(u, weight);
        }
    }
    
    void add_prerequisite(const string& course, const string& prereq) {
        prerequisites[course].push_back(prereq);
    }
    
    // 17. DEPTH FIRST SEARCH (DFS)
    vector<string> dfs(const string& start) {
        vector<string> result;
        unordered_set<string> visited;
        
        function<void(const string&)> dfs_util = [&](const string& u) {
            visited.insert(u);
            result.push_back(u);
            
            for (const auto& neighbor : adj_list[u]) {
                if (visited.find(neighbor.first) == visited.end()) {
                    dfs_util(neighbor.first);
                }
            }
        };
        
        dfs_util(start);
        return result;
    }
    
    // 18. BREADTH FIRST SEARCH (BFS)
    vector<string> bfs(const string& start) {
        vector<string> result;
        unordered_set<string> visited;
        queue<string> q;
        
        visited.insert(start);
        q.push(start);
        
        while (!q.empty()) {
            string u = q.front();
            q.pop();
            result.push_back(u);
            
            for (const auto& neighbor : adj_list[u]) {
                if (visited.find(neighbor.first) == visited.end()) {
                    visited.insert(neighbor.first);
                    q.push(neighbor.first);
                }
            }
        }
        
        return result;
    }
    
    // 19. DIJKSTRA'S ALGORITHM
    unordered_map<string, int> dijkstra(const string& start) {
        unordered_map<string, int> dist;
        priority_queue<pair<int, string>, vector<pair<int, string>>, greater<>> pq;
        
        for (const auto& node : adj_list) {
            dist[node.first] = INT_MAX;
        }
        dist[start] = 0;
        pq.push({0, start});
        
        while (!pq.empty()) {
            auto [current_dist, u] = pq.top();
            pq.pop();
            
            if (current_dist > dist[u]) continue;
            
            for (const auto& neighbor : adj_list[u]) {
                int new_dist = current_dist + neighbor.second;
                if (new_dist < dist[neighbor.first]) {
                    dist[neighbor.first] = new_dist;
                    pq.push({new_dist, neighbor.first});
                }
            }
        }
        
        return dist;
    }
    
    // 20. BELLMAN-FORD ALGORITHM
    unordered_map<string, int> bellman_ford(const string& start) {
        unordered_map<string, int> dist;
        
        for (const auto& node : adj_list) {
            dist[node.first] = INT_MAX;
        }
        dist[start] = 0;
        
        // Relax edges V-1 times
        for (int i = 0; i < adj_list.size() - 1; i++) {
            for (const auto& u : adj_list) {
                for (const auto& neighbor : u.second) {
                    if (dist[u.first] != INT_MAX && dist[u.first] + neighbor.second < dist[neighbor.first]) {
                        dist[neighbor.first] = dist[u.first] + neighbor.second;
                    }
                }
            }
        }
        
        // Check for negative cycles
        for (const auto& u : adj_list) {
            for (const auto& neighbor : u.second) {
                if (dist[u.first] != INT_MAX && dist[u.first] + neighbor.second < dist[neighbor.first]) {
                    throw runtime_error("Graph contains negative cycle");
                }
            }
        }
        
        return dist;
    }
    
    // 21. FLOYD-WARSHALL ALGORITHM
    unordered_map<string, unordered_map<string, int>> floyd_warshall() {
        unordered_map<string, unordered_map<string, int>> dist;
        
        // Initialize distances
        for (const auto& u : adj_list) {
            for (const auto& v : adj_list) {
                if (u.first == v.first) {
                    dist[u.first][v.first] = 0;
                } else {
                    dist[u.first][v.first] = INT_MAX;
                }
            }
            for (const auto& neighbor : u.second) {
                dist[u.first][neighbor.first] = neighbor.second;
            }
        }
        
        // Floyd-Warshall algorithm
        for (const auto& k : adj_list) {
            for (const auto& i : adj_list) {
                for (const auto& j : adj_list) {
                    if (dist[i.first][k.first] != INT_MAX && dist[k.first][j.first] != INT_MAX) {
                        dist[i.first][j.first] = min(dist[i.first][j.first], 
                                                    dist[i.first][k.first] + dist[k.first][j.first]);
                    }
                }
            }
        }
        
        return dist;
    }
    
    // 22. TOPOLOGICAL SORT
    vector<string> topological_sort() {
        vector<string> result;
        unordered_map<string, int> in_degree;
        queue<string> q;
        
        // Calculate in-degrees
        for (const auto& u : adj_list) {
            in_degree[u.first] = 0;
        }
        
        for (const auto& u : adj_list) {
            for (const auto& neighbor : u.second) {
                in_degree[neighbor.first]++;
            }
        }
        
        // Find vertices with 0 in-degree
        for (const auto& node : in_degree) {
            if (node.second == 0) {
                q.push(node.first);
            }
        }
        
        // Kahn's algorithm
        while (!q.empty()) {
            string u = q.front();
            q.pop();
            result.push_back(u);
            
            for (const auto& neighbor : adj_list[u]) {
                in_degree[neighbor.first]--;
                if (in_degree[neighbor.first] == 0) {
                    q.push(neighbor.first);
                }
            }
        }
        
        if (result.size() != adj_list.size()) {
            throw runtime_error("Graph has a cycle");
        }
        
        return result;
    }
    
    // 23. KRUSKAL'S ALGORITHM (MST)
    vector<tuple<string, string, int>> kruskal_mst() {
        vector<tuple<int, string, string>> edges;
        unordered_map<string, int> node_id;
        int id = 0;
        
        // Create edge list with weights
        for (const auto& u : adj_list) {
            if (node_id.find(u.first) == node_id.end()) {
                node_id[u.first] = id++;
            }
            for (const auto& neighbor : u.second) {
                if (node_id.find(neighbor.first) == node_id.end()) {
                    node_id[neighbor.first] = id++;
                }
                edges.emplace_back(neighbor.second, u.first, neighbor.first);
            }
        }
        
        // Sort edges by weight
        sort(edges.begin(), edges.end());
        
        // Initialize DSU
        DSU dsu(id);
        vector<tuple<string, string, int>> mst;
        
        // Kruskal's algorithm
        for (const auto& edge : edges) {
            auto [weight, u, v] = edge;
            if (dsu.find(node_id[u]) != dsu.find(node_id[v])) {
                dsu.unite(node_id[u], node_id[v]);
                mst.emplace_back(u, v, weight);
            }
        }
        
        return mst;
    }
    
    // 24. PRIM'S ALGORITHM (MST)
    vector<tuple<string, string, int>> prim_mst(const string& start) {
        vector<tuple<string, string, int>> mst;
        unordered_set<string> visited;
        priority_queue<tuple<int, string, string>, 
                      vector<tuple<int, string, string>>, 
                      greater<>> pq;
        
        visited.insert(start);
        for (const auto& neighbor : adj_list[start]) {
            pq.emplace(neighbor.second, start, neighbor.first);
        }
        
        while (!pq.empty() && visited.size() < adj_list.size()) {
            auto [weight, u, v] = pq.top();
            pq.pop();
            
            if (visited.find(v) != visited.end()) continue;
            
            visited.insert(v);
            mst.emplace_back(u, v, weight);
            
            for (const auto& neighbor : adj_list[v]) {
                if (visited.find(neighbor.first) == visited.end()) {
                    pq.emplace(neighbor.second, v, neighbor.first);
                }
            }
        }
        
        return mst;
    }
    
    // 25. STRONGLY CONNECTED COMPONENTS (Kosaraju's Algorithm)
    vector<vector<string>> kosaraju_scc() {
        unordered_set<string> visited;
        stack<string> order;
        
        // First DFS for topological order
        function<void(const string&)> dfs1 = [&](const string& u) {
            visited.insert(u);
            for (const auto& neighbor : adj_list[u]) {
                if (visited.find(neighbor.first) == visited.end()) {
                    dfs1(neighbor.first);
                }
            }
            order.push(u);
        };
        
        for (const auto& node : adj_list) {
            if (visited.find(node.first) == visited.end()) {
                dfs1(node.first);
            }
        }
        
        // Transpose graph
        unordered_map<string, vector<string>> transpose;
        for (const auto& u : adj_list) {
            for (const auto& neighbor : u.second) {
                transpose[neighbor.first].push_back(u.first);
            }
        }
        
        // Second DFS on transpose
        visited.clear();
        vector<vector<string>> scc;
        
        function<void(const string&, vector<string>&)> dfs2 = [&](const string& u, vector<string>& component) {
            visited.insert(u);
            component.push_back(u);
            for (const auto& neighbor : transpose[u]) {
                if (visited.find(neighbor) == visited.end()) {
                    dfs2(neighbor, component);
                }
            }
        };
        
        while (!order.empty()) {
            string u = order.top();
            order.pop();
            
            if (visited.find(u) == visited.end()) {
                vector<string> component;
                dfs2(u, component);
                scc.push_back(component);
            }
        }
        
        return scc;
    }
    
    // 26. ARTICULATION POINTS
    vector<string> find_articulation_points() {
        vector<string> articulation_points;
        unordered_map<string, int> disc, low;
        unordered_map<string, string> parent;
        unordered_map<string, bool> visited;
        int time = 0;
        
        function<void(const string&)> dfs = [&](const string& u) {
            visited[u] = true;
            disc[u] = low[u] = ++time;
            int children = 0;
            
            for (const auto& neighbor : adj_list[u]) {
                string v = neighbor.first;
                if (!visited[v]) {
                    children++;
                    parent[v] = u;
                    dfs(v);
                    
                    low[u] = min(low[u], low[v]);
                    
                    if (parent[u].empty() && children > 1) {
                        articulation_points.push_back(u);
                    }
                    if (!parent[u].empty() && low[v] >= disc[u]) {
                        articulation_points.push_back(u);
                    }
                } else if (v != parent[u]) {
                    low[u] = min(low[u], disc[v]);
                }
            }
        };
        
        for (const auto& node : adj_list) {
            if (!visited[node.first]) {
                dfs(node.first);
            }
        }
        
        return articulation_points;
    }
    
    // 27. BRIDGES IN GRAPH
    vector<pair<string, string>> find_bridges() {
        vector<pair<string, string>> bridges;
        unordered_map<string, int> disc, low;
        unordered_map<string, string> parent;
        unordered_map<string, bool> visited;
        int time = 0;
        
        function<void(const string&)> dfs = [&](const string& u) {
            visited[u] = true;
            disc[u] = low[u] = ++time;
            
            for (const auto& neighbor : adj_list[u]) {
                string v = neighbor.first;
                if (!visited[v]) {
                    parent[v] = u;
                    dfs(v);
                    
                    low[u] = min(low[u], low[v]);
                    
                    if (low[v] > disc[u]) {
                        bridges.emplace_back(u, v);
                    }
                } else if (v != parent[u]) {
                    low[u] = min(low[u], disc[v]);
                }
            }
        };
        
        for (const auto& node : adj_list) {
            if (!visited[node.first]) {
                dfs(node.first);
            }
        }
        
        return bridges;
    }
    
    // 28. MAXIMUM FLOW (Edmonds-Karp)
    int max_flow(const string& source, const string& sink) {
        unordered_map<string, unordered_map<string, int>> capacity;
        
        // Initialize capacities
        for (const auto& u : adj_list) {
            for (const auto& neighbor : u.second) {
                capacity[u.first][neighbor.first] = neighbor.second;
                capacity[neighbor.first][u.first] = 0; // For residual graph
            }
        }
        
        int flow = 0;
        
        while (true) {
            // BFS to find augmenting path
            unordered_map<string, string> parent;
            queue<string> q;
            q.push(source);
            parent[source] = "";
            
            while (!q.empty()) {
                string u = q.front();
                q.pop();
                
                for (const auto& v : adj_list) {
                    if (!parent.count(v.first) && capacity[u][v.first] > 0) {
                        parent[v.first] = u;
                        q.push(v.first);
                    }
                }
            }
            
            if (!parent.count(sink)) break;
            
            // Find minimum capacity on path
            int path_flow = INT_MAX;
            for (string v = sink; v != source; v = parent[v]) {
                string u = parent[v];
                path_flow = min(path_flow, capacity[u][v]);
            }
            
            // Update capacities
            for (string v = sink; v != source; v = parent[v]) {
                string u = parent[v];
                capacity[u][v] -= path_flow;
                capacity[v][u] += path_flow;
            }
            
            flow += path_flow;
        }
        
        return flow;
    }
    
    // 29. MINIMUM CUT
    vector<pair<string, string>> min_cut(const string& source, const string& sink) {
        // First compute max flow
        max_flow(source, sink);
        
        // Then find reachable vertices from source in residual graph
        unordered_set<string> visited;
        queue<string> q;
        q.push(source);
        visited.insert(source);
        
        while (!q.empty()) {
            string u = q.front();
            q.pop();
            
            for (const auto& v : adj_list) {
                // Check if edge has remaining capacity
                auto it = adj_list[u].begin();
                while (it != adj_list[u].end()) {
                    if (it->first == v.first && it->second > 0 && !visited.count(v.first)) {
                        visited.insert(v.first);
                        q.push(v.first);
                    }
                    ++it;
                }
            }
        }
        
        // Edges from visited to non-visited are in min cut
        vector<pair<string, string>> cut;
        for (const auto& u : visited) {
            for (const auto& neighbor : adj_list[u]) {
                if (!visited.count(neighbor.first)) {
                    cut.emplace_back(u, neighbor.first);
                }
            }
        }
        
        return cut;
    }
};

// ============================================================================
//                      SEARCHING & SORTING ALGORITHMS
// ============================================================================

class SearchSort {
public:
    // 30. LINEAR SEARCH
    template<typename T>
    int linear_search(const vector<T>& arr, const T& target) {
        for (int i = 0; i < arr.size(); i++) {
            if (arr[i] == target) {
                return i;
            }
        }
        return -1;
    }
    
    // 31. BINARY SEARCH
    template<typename T>
    int binary_search(const vector<T>& arr, const T& target) {
        int left = 0, right = arr.size() - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] == target) {
                return mid;
            } else if (arr[mid] < target) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return -1;
    }
    
    // 32. JUMP SEARCH
    template<typename T>
    int jump_search(const vector<T>& arr, const T& target) {
        int n = arr.size();
        int step = sqrt(n);
        int prev = 0;
        
        while (arr[min(step, n) - 1] < target) {
            prev = step;
            step += sqrt(n);
            if (prev >= n) return -1;
        }
        
        while (arr[prev] < target) {
            prev++;
            if (prev == min(step, n)) return -1;
        }
        
        return (arr[prev] == target) ? prev : -1;
    }
    
    // 33. INTERPOLATION SEARCH
    int interpolation_search(const vector<int>& arr, int target) {
        int low = 0, high = arr.size() - 1;
        
        while (low <= high && target >= arr[low] && target <= arr[high]) {
            if (low == high) {
                return (arr[low] == target) ? low : -1;
            }
            
            int pos = low + ((target - arr[low]) * (high - low)) / (arr[high] - arr[low]);
            
            if (arr[pos] == target) return pos;
            if (arr[pos] < target) low = pos + 1;
            else high = pos - 1;
        }
        return -1;
    }
    
    // 34. EXPONENTIAL SEARCH
    template<typename T>
    int exponential_search(const vector<T>& arr, const T& target) {
        if (arr[0] == target) return 0;
        
        int i = 1;
        int n = arr.size();
        while (i < n && arr[i] <= target) {
            i *= 2;
        }
        
        // Binary search in the range [i/2, min(i, n-1)]
        return binary_search_in_range(arr, target, i/2, min(i, n-1));
    }
    
    // 35. BUBBLE SORT
    template<typename T>
    void bubble_sort(vector<T>& arr) {
        int n = arr.size();
        for (int i = 0; i < n-1; i++) {
            for (int j = 0; j < n-i-1; j++) {
                if (arr[j] > arr[j+1]) {
                    swap(arr[j], arr[j+1]);
                }
            }
        }
    }
    
    // 36. SELECTION SORT
    template<typename T>
    void selection_sort(vector<T>& arr) {
        int n = arr.size();
        for (int i = 0; i < n-1; i++) {
            int min_idx = i;
            for (int j = i+1; j < n; j++) {
                if (arr[j] < arr[min_idx]) {
                    min_idx = j;
                }
            }
            swap(arr[i], arr[min_idx]);
        }
    }
    
    // 37. INSERTION SORT
    template<typename T>
    void insertion_sort(vector<T>& arr) {
        int n = arr.size();
        for (int i = 1; i < n; i++) {
            T key = arr[i];
            int j = i - 1;
            while (j >= 0 && arr[j] > key) {
                arr[j+1] = arr[j];
                j--;
            }
            arr[j+1] = key;
        }
    }
    
    // 38. MERGE SORT
    template<typename T>
    void merge_sort(vector<T>& arr, int left, int right) {
        if (left < right) {
            int mid = left + (right - left) / 2;
            merge_sort(arr, left, mid);
            merge_sort(arr, mid + 1, right);
            merge(arr, left, mid, right);
        }
    }
    
    // 39. QUICK SORT
    template<typename T>
    void quick_sort(vector<T>& arr, int low, int high) {
        if (low < high) {
            int pi = partition(arr, low, high);
            quick_sort(arr, low, pi - 1);
            quick_sort(arr, pi + 1, high);
        }
    }
    
    // 40. HEAP SORT
    template<typename T>
    void heap_sort(vector<T>& arr) {
        int n = arr.size();
        
        // Build heap
        for (int i = n/2 - 1; i >= 0; i--) {
            heapify(arr, n, i);
        }
        
        // Extract elements from heap
        for (int i = n-1; i > 0; i--) {
            swap(arr[0], arr[i]);
            heapify(arr, i, 0);
        }
    }
    
    // 41. COUNTING SORT
    void counting_sort(vector<int>& arr) {
        if (arr.empty()) return;
        
        int max_val = *max_element(arr.begin(), arr.end());
        int min_val = *min_element(arr.begin(), arr.end());
        int range = max_val - min_val + 1;
        
        vector<int> count(range, 0);
        vector<int> output(arr.size());
        
        for (int num : arr) {
            count[num - min_val]++;
        }
        
        for (int i = 1; i < range; i++) {
            count[i] += count[i-1];
        }
        
        for (int i = arr.size() - 1; i >= 0; i--) {
            output[count[arr[i] - min_val] - 1] = arr[i];
            count[arr[i] - min_val]--;
        }
        
        arr = output;
    }
    
    // 42. RADIX SORT
    void radix_sort(vector<int>& arr) {
        if (arr.empty()) return;
        
        int max_val = *max_element(arr.begin(), arr.end());
        
        for (int exp = 1; max_val/exp > 0; exp *= 10) {
            counting_sort_by_digit(arr, exp);
        }
    }
    
    // 43. BUCKET SORT
    void bucket_sort(vector<float>& arr) {
        if (arr.empty()) return;
        
        int n = arr.size();
        vector<vector<float>> buckets(n);
        
        for (float num : arr) {
            int bucket_idx = n * num;
            buckets[bucket_idx].push_back(num);
        }
        
        for (auto& bucket : buckets) {
            sort(bucket.begin(), bucket.end());
        }
        
        int index = 0;
        for (auto& bucket : buckets) {
            for (float num : bucket) {
                arr[index++] = num;
            }
        }
    }
    
private:
    template<typename T>
    int binary_search_in_range(const vector<T>& arr, const T& target, int left, int right) {
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] == target) return mid;
            if (arr[mid] < target) left = mid + 1;
            else right = mid - 1;
        }
        return -1;
    }
    
    template<typename T>
    void merge(vector<T>& arr, int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;
        
        vector<T> L(n1), R(n2);
        
        for (int i = 0; i < n1; i++) L[i] = arr[left + i];
        for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
        
        int i = 0, j = 0, k = left;
        while (i < n1 && j < n2) {
            if (L[i] <= R[j]) {
                arr[k] = L[i];
                i++;
            } else {
                arr[k] = R[j];
                j++;
            }
            k++;
        }
        
        while (i < n1) {
            arr[k] = L[i];
            i++; k++;
        }
        
        while (j < n2) {
            arr[k] = R[j];
            j++; k++;
        }
    }
    
    template<typename T>
    int partition(vector<T>& arr, int low, int high) {
        T pivot = arr[high];
        int i = low - 1;
        
        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                swap(arr[i], arr[j]);
            }
        }
        swap(arr[i+1], arr[high]);
        return i + 1;
    }
    
    template<typename T>
    void heapify(vector<T>& arr, int n, int i) {
        int largest = i;
        int left = 2*i + 1;
        int right = 2*i + 2;
        
        if (left < n && arr[left] > arr[largest]) {
            largest = left;
        }
        if (right < n && arr[right] > arr[largest]) {
            largest = right;
        }
        if (largest != i) {
            swap(arr[i], arr[largest]);
            heapify(arr, n, largest);
        }
    }
    
    void counting_sort_by_digit(vector<int>& arr, int exp) {
        int n = arr.size();
        vector<int> output(n);
        vector<int> count(10, 0);
        
        for (int num : arr) {
            count[(num / exp) % 10]++;
        }
        
        for (int i = 1; i < 10; i++) {
            count[i] += count[i-1];
        }
        
        for (int i = n-1; i >= 0; i--) {
            output[count[(arr[i] / exp) % 10] - 1] = arr[i];
            count[(arr[i] / exp) % 10]--;
        }
        
        arr = output;
    }
};

// ============================================================================
//                     DYNAMIC PROGRAMMING ALGORITHMS
// ============================================================================

class DynamicProgramming {
public:
    // 44. KNAPSACK 0/1
    int knapsack_01(const vector<int>& weights, const vector<int>& values, int capacity) {
        int n = weights.size();
        vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));
        
        for (int i = 1; i <= n; i++) {
            for (int w = 0; w <= capacity; w++) {
                if (weights[i-1] <= w) {
                    dp[i][w] = max(dp[i-1][w], dp[i-1][w - weights[i-1]] + values[i-1]);
                } else {
                    dp[i][w] = dp[i-1][w];
                }
            }
        }
        
        return dp[n][capacity];
    }
    
    // 45. LONGEST COMMON SUBSEQUENCE
    string longest_common_subsequence(const string& text1, const string& text2) {
        int m = text1.length(), n = text2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (text1[i-1] == text2[j-1]) {
                    dp[i][j] = dp[i-1][j-1] + 1;
                } else {
                    dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
                }
            }
        }
        
        // Reconstruct LCS
        string lcs;
        int i = m, j = n;
        while (i > 0 && j > 0) {
            if (text1[i-1] == text2[j-1]) {
                lcs = text1[i-1] + lcs;
                i--; j--;
            } else if (dp[i-1][j] > dp[i][j-1]) {
                i--;
            } else {
                j--;
            }
        }
        
        return lcs;
    }
    
    // 46. MATRIX CHAIN MULTIPLICATION
    int matrix_chain_multiplication(const vector<int>& dimensions) {
        int n = dimensions.size() - 1;
        vector<vector<int>> dp(n, vector<int>(n, 0));
        
        for (int length = 2; length <= n; length++) {
            for (int i = 0; i <= n - length; i++) {
                int j = i + length - 1;
                dp[i][j] = INT_MAX;
                for (int k = i; k < j; k++) {
                    int cost = dp[i][k] + dp[k+1][j] + 
                               dimensions[i] * dimensions[k+1] * dimensions[j+1];
                    dp[i][j] = min(dp[i][j], cost);
                }
            }
        }
        
        return dp[0][n-1];
    }
    
    // 47. COIN CHANGE
    int coin_change(const vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, amount + 1);
        dp[0] = 0;
        
        for (int i = 1; i <= amount; i++) {
            for (int coin : coins) {
                if (coin <= i) {
                    dp[i] = min(dp[i], dp[i - coin] + 1);
                }
            }
        }
        
        return dp[amount] > amount ? -1 : dp[amount];
    }
    
    // 48. EDIT DISTANCE
    int edit_distance(const string& word1, const string& word2) {
        int m = word1.length(), n = word2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        for (int i = 0; i <= m; i++) dp[i][0] = i;
        for (int j = 0; j <= n; j++) dp[0][j] = j;
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (word1[i-1] == word2[j-1]) {
                    dp[i][j] = dp[i-1][j-1];
                } else {
                    dp[i][j] = 1 + min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
                }
            }
        }
        
        return dp[m][n];
    }
    
    // 49. LONGEST INCREASING SUBSEQUENCE
    int longest_increasing_subsequence(const vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n, 1);
        
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[i] > nums[j]) {
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }
        }
        
        return *max_element(dp.begin(), dp.end());
    }
    
    // 50. MAXIMUM SUBARRAY SUM (Kadane's Algorithm)
    int max_subarray_sum(const vector<int>& nums) {
        int max_so_far = INT_MIN, max_ending_here = 0;
        
        for (int num : nums) {
            max_ending_here = max(num, max_ending_here + num);
            max_so_far = max(max_so_far, max_ending_here);
        }
        
        return max_so_far;
    }
    
    // 51. FIBONACCI WITH MEMOIZATION
    int fibonacci(int n) {
        static unordered_map<int, int> memo;
        if (n <= 1) return n;
        if (memo.find(n) != memo.end()) return memo[n];
        memo[n] = fibonacci(n-1) + fibonacci(n-2);
        return memo[n];
    }
    
    // 52. 0/1 KNAPSACK WITH MEMOIZATION
    int knapsack_memo(const vector<int>& weights, const vector<int>& values, int capacity, int n) {
        static unordered_map<string, int> memo;
        string key = to_string(n) + "_" + to_string(capacity);
        if (memo.find(key) != memo.end()) return memo[key];
        
        if (n == 0 || capacity == 0) return 0;
        
        if (weights[n-1] > capacity) {
            memo[key] = knapsack_memo(weights, values, capacity, n-1);
        } else {
            memo[key] = max(
                knapsack_memo(weights, values, capacity, n-1),
                values[n-1] + knapsack_memo(weights, values, capacity - weights[n-1], n-1)
            );
        }
        
        return memo[key];
    }
};

// ============================================================================
//                      GREEDY ALGORITHMS
// ============================================================================

class GreedyAlgorithms {
public:
    // 53. ACTIVITY SELECTION
    vector<pair<int, int>> activity_selection(vector<pair<int, int>>& activities) {
        sort(activities.begin(), activities.end(), 
             [](const pair<int, int>& a, const pair<int, int>& b) {
                 return a.second < b.second;
             });
        
        vector<pair<int, int>> selected;
        int last_end = 0;
        
        for (const auto& activity : activities) {
            if (activity.first >= last_end) {
                selected.push_back(activity);
                last_end = activity.second;
            }
        }
        
        return selected;
    }
    
    // 54. HUFFMAN CODING
    struct HuffmanNode {
        char ch;
        int freq;
        HuffmanNode* left;
        HuffmanNode* right;
        
        HuffmanNode(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
    };
    
    struct Compare {
        bool operator()(HuffmanNode* a, HuffmanNode* b) {
            return a->freq > b->freq;
        }
    };
    
    unordered_map<char, string> huffman_coding(const string& text) {
        // Count frequencies
        unordered_map<char, int> freq;
        for (char c : text) freq[c]++;
        
        // Create priority queue
        priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare> pq;
        for (const auto& p : freq) {
            pq.push(new HuffmanNode(p.first, p.second));
        }
        
        // Build Huffman tree
        while (pq.size() > 1) {
            HuffmanNode* left = pq.top(); pq.pop();
            HuffmanNode* right = pq.top(); pq.pop();
            
            HuffmanNode* parent = new HuffmanNode('\0', left->freq + right->freq);
            parent->left = left;
            parent->right = right;
            pq.push(parent);
        }
        
        // Generate codes
        unordered_map<char, string> codes;
        generate_codes(pq.top(), "", codes);
        
        return codes;
    }
    
    // 55. FRACTIONAL KNAPSACK
    double fractional_knapsack(vector<pair<int, int>>& items, int capacity) {
        sort(items.begin(), items.end(), 
             [](const pair<int, int>& a, const pair<int, int>& b) {
                 return (double)a.second / a.first > (double)b.second / b.first;
             });
        
        double total_value = 0;
        for (const auto& item : items) {
            if (capacity >= item.first) {
                capacity -= item.first;
                total_value += item.second;
            } else {
                total_value += item.second * ((double)capacity / item.first);
                break;
            }
        }
        
        return total_value;
    }
    
    // 56. DIJKSTRA'S (Already in Graph section)
    // 57. PRIM'S (Already in Graph section)
    // 58. KRUSKAL'S (Already in Graph section)
    
private:
    void generate_codes(HuffmanNode* root, string code, unordered_map<char, string>& codes) {
        if (!root) return;
        if (!root->left && !root->right) {
            codes[root->ch] = code;
            return;
        }
        generate_codes(root->left, code + "0", codes);
        generate_codes(root->right, code + "1", codes);
    }
};

// ============================================================================
//                      BACKTRACKING ALGORITHMS
// ============================================================================

class Backtracking {
public:
    // 59. N-QUEENS PROBLEM
    vector<vector<string>> solve_n_queens(int n) {
        vector<vector<string>> solutions;
        vector<string> board(n, string(n, '.'));
        vector<bool> cols(n, false);
        vector<bool> diag1(2*n-1, false);
        vector<bool> diag2(2*n-1, false);
        
        solve_n_queens_util(0, n, board, cols, diag1, diag2, solutions);
        return solutions;
    }
    
    // 60. SUDOKU SOLVER
    bool solve_sudoku(vector<vector<char>>& board) {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (board[i][j] == '.') {
                    for (char c = '1'; c <= '9'; c++) {
                        if (is_valid_sudoku(board, i, j, c)) {
                            board[i][j] = c;
                            if (solve_sudoku(board)) return true;
                            board[i][j] = '.';
                        }
                    }
                    return false;
                }
            }
        }
        return true;
    }
    
    // 61. PERMUTATIONS
    vector<vector<int>> permutations(vector<int>& nums) {
        vector<vector<int>> result;
        vector<int> current;
        vector<bool> used(nums.size(), false);
        permutations_util(nums, used, current, result);
        return result;
    }
    
    // 62. COMBINATIONS
    vector<vector<int>> combinations(int n, int k) {
        vector<vector<int>> result;
        vector<int> current;
        combinations_util(1, n, k, current, result);
        return result;
    }
    
    // 63. SUBSET SUM
    vector<vector<int>> subset_sum(vector<int>& nums, int target) {
        vector<vector<int>> result;
        vector<int> current;
        subset_sum_util(nums, 0, target, current, result);
        return result;
    }
    
    // 64. RAT IN A MAZE
    vector<string> rat_in_maze(vector<vector<int>>& maze) {
        vector<string> result;
        string path;
        int n = maze.size();
        vector<vector<bool>> visited(n, vector<bool>(n, false));
        
        if (maze[0][0] == 1) {
            rat_in_maze_util(0, 0, n, maze, visited, path, result);
        }
        
        return result;
    }
    
    // 65. KNIGHT'S TOUR
    vector<vector<int>> knights_tour(int n) {
        vector<vector<int>> board(n, vector<int>(n, -1));
        vector<pair<int, int>> moves = {
            {2, 1}, {1, 2}, {-1, 2}, {-2, 1},
            {-2, -1}, {-1, -2}, {1, -2}, {2, -1}
        };
        
        board[0][0] = 0;
        if (knights_tour_util(0, 0, 1, board, moves, n)) {
            return board;
        }
        return {};
    }
    
    // 66. TUG OF WAR
    pair<vector<int>, vector<int>> tug_of_war(vector<int>& nums) {
        vector<int> first, second, current_first, current_second;
        int min_diff = INT_MAX;
        int total_sum = accumulate(nums.begin(), nums.end(), 0);
        
        tug_of_war_util(nums, 0, current_first, current_second, 0, 0, 
                       first, second, min_diff, total_sum);
        
        return {first, second};
    }
    
    // 67. HAMILTONIAN CYCLE
    vector<int> hamiltonian_cycle(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> path(n, -1);
        path[0] = 0;
        
        if (hamiltonian_cycle_util(graph, path, 1)) {
            return path;
        }
        return {};
    }
    
    // 68. M-COLORING PROBLEM
    bool graph_coloring(vector<vector<int>>& graph, int m) {
        int n = graph.size();
        vector<int> color(n, 0);
        return graph_coloring_util(graph, m, color, 0);
    }
    
    // 69. WORD BREAK
    vector<string> word_break(string s, vector<string>& word_dict) {
        unordered_set<string> dict(word_dict.begin(), word_dict.end());
        vector<string> result;
        string current;
        word_break_util(s, dict, 0, current, result);
        return result;
    }
    
    // 70. GENERATE PARENTHESES
    vector<string> generate_parentheses(int n) {
        vector<string> result;
        string current;
        generate_parentheses_util(n, n, current, result);
        return result;
    }
    
private:
    void solve_n_queens_util(int row, int n, vector<string>& board, 
                            vector<bool>& cols, vector<bool>& diag1, 
                            vector<bool>& diag2, vector<vector<string>>& solutions) {
        if (row == n) {
            solutions.push_back(board);
            return;
        }
        
        for (int col = 0; col < n; col++) {
            int d1 = row - col + n - 1;
            int d2 = row + col;
            
            if (!cols[col] && !diag1[d1] && !diag2[d2]) {
                board[row][col] = 'Q';
                cols[col] = diag1[d1] = diag2[d2] = true;
                solve_n_queens_util(row + 1, n, board, cols, diag1, diag2, solutions);
                cols[col] = diag1[d1] = diag2[d2] = false;
                board[row][col] = '.';
            }
        }
    }
    
    bool is_valid_sudoku(vector<vector<char>>& board, int row, int col, char c) {
        for (int i = 0; i < 9; i++) {
            if (board[row][i] == c) return false;
            if (board[i][col] == c) return false;
            if (board[3*(row/3) + i/3][3*(col/3) + i%3] == c) return false;
        }
        return true;
    }
    
    void permutations_util(vector<int>& nums, vector<bool>& used, 
                          vector<int>& current, vector<vector<int>>& result) {
        if (current.size() == nums.size()) {
            result.push_back(current);
            return;
        }
        
        for (int i = 0; i < nums.size(); i++) {
            if (!used[i]) {
                used[i] = true;
                current.push_back(nums[i]);
                permutations_util(nums, used, current, result);
                current.pop_back();
                used[i] = false;
            }
        }
    }
    
    void combinations_util(int start, int n, int k, 
                          vector<int>& current, vector<vector<int>>& result) {
        if (current.size() == k) {
            result.push_back(current);
            return;
        }
        
        for (int i = start; i <= n; i++) {
            current.push_back(i);
            combinations_util(i + 1, n, k, current, result);
            current.pop_back();
        }
    }
    
    void subset_sum_util(vector<int>& nums, int index, int target,
                        vector<int>& current, vector<vector<int>>& result) {
        if (target == 0) {
            result.push_back(current);
            return;
        }
        
        if (index == nums.size() || target < 0) return;
        
        // Include current element
        current.push_back(nums[index]);
        subset_sum_util(nums, index + 1, target - nums[index], current, result);
        current.pop_back();
        
        // Exclude current element
        subset_sum_util(nums, index + 1, target, current, result);
    }
    
    void rat_in_maze_util(int i, int j, int n, vector<vector<int>>& maze,
                         vector<vector<bool>>& visited, string& path, 
                         vector<string>& result) {
        if (i == n-1 && j == n-1) {
            result.push_back(path);
            return;
        }
        
        // Down
        if (i+1 < n && maze[i+1][j] == 1 && !visited[i+1][j]) {
            visited[i][j] = true;
            path.push_back('D');
            rat_in_maze_util(i+1, j, n, maze, visited, path, result);
            path.pop_back();
            visited[i][j] = false;
        }
        
        // Right
        if (j+1 < n && maze[i][j+1] == 1 && !visited[i][j+1]) {
            visited[i][j] = true;
            path.push_back('R');
            rat_in_maze_util(i, j+1, n, maze, visited, path, result);
            path.pop_back();
            visited[i][j] = false;
        }
        
        // Up
        if (i-1 >= 0 && maze[i-1][j] == 1 && !visited[i-1][j]) {
            visited[i][j] = true;
            path.push_back('U');
            rat_in_maze_util(i-1, j, n, maze, visited, path, result);
            path.pop_back();
            visited[i][j] = false;
        }
        
        // Left
        if (j-1 >= 0 && maze[i][j-1] == 1 && !visited[i][j-1]) {
            visited[i][j] = true;
            path.push_back('L');
            rat_in_maze_util(i, j-1, n, maze, visited, path, result);
            path.pop_back();
            visited[i][j] = false;
        }
    }
    
    bool knights_tour_util(int x, int y, int move_count, vector<vector<int>>& board,
                          vector<pair<int, int>>& moves, int n) {
        if (move_count == n * n) return true;
        
        for (const auto& move : moves) {
            int next_x = x + move.first;
            int next_y = y + move.second;
            
            if (next_x >= 0 && next_x < n && next_y >= 0 && next_y < n && 
                board[next_x][next_y] == -1) {
                board[next_x][next_y] = move_count;
                if (knights_tour_util(next_x, next_y, move_count + 1, board, moves, n)) {
                    return true;
                }
                board[next_x][next_y] = -1;
            }
        }
        return false;
    }
    
    void tug_of_war_util(vector<int>& nums, int index, 
                        vector<int>& current_first, vector<int>& current_second,
                        int sum_first, int sum_second,
                        vector<int>& best_first, vector<int>& best_second,
                        int& min_diff, int total_sum) {
        if (index == nums.size()) {
            int diff = abs(sum_first - sum_second);
            if (diff < min_diff) {
                min_diff = diff;
                best_first = current_first;
                best_second = current_second;
            }
            return;
        }
        
        // Add to first team
        if (current_first.size() < (nums.size() + 1) / 2) {
            current_first.push_back(nums[index]);
            tug_of_war_util(nums, index + 1, current_first, current_second,
                          sum_first + nums[index], sum_second,
                          best_first, best_second, min_diff, total_sum);
            current_first.pop_back();
        }
        
        // Add to second team
        if (current_second.size() < (nums.size() + 1) / 2) {
            current_second.push_back(nums[index]);
            tug_of_war_util(nums, index + 1, current_first, current_second,
                          sum_first, sum_second + nums[index],
                          best_first, best_second, min_diff, total_sum);
            current_second.pop_back();
        }
    }
    
    bool hamiltonian_cycle_util(vector<vector<int>>& graph, vector<int>& path, int pos) {
        int n = graph.size();
        if (pos == n) {
            return graph[path[pos-1]][path[0]] == 1;
        }
        
        for (int v = 1; v < n; v++) {
            if (is_safe_hamiltonian(v, graph, path, pos)) {
                path[pos] = v;
                if (hamiltonian_cycle_util(graph, path, pos + 1)) {
                    return true;
                }
                path[pos] = -1;
            }
        }
        return false;
    }
    
    bool is_safe_hamiltonian(int v, vector<vector<int>>& graph, 
                            vector<int>& path, int pos) {
        if (graph[path[pos-1]][v] == 0) return false;
        for (int i = 0; i < pos; i++) {
            if (path[i] == v) return false;
        }
        return true;
    }
    
    bool graph_coloring_util(vector<vector<int>>& graph, int m, 
                            vector<int>& color, int v) {
        int n = graph.size();
        if (v == n) return true;
        
        for (int c = 1; c <= m; c++) {
            if (is_safe_color(v, graph, color, c)) {
                color[v] = c;
                if (graph_coloring_util(graph, m, color, v + 1)) {
                    return true;
                }
                color[v] = 0;
            }
        }
        return false;
    }
    
    bool is_safe_color(int v, vector<vector<int>>& graph, 
                      vector<int>& color, int c) {
        for (int i = 0; i < graph.size(); i++) {
            if (graph[v][i] && color[i] == c) return false;
        }
        return true;
    }
    
    void word_break_util(string s, unordered_set<string>& dict, 
                        int index, string& current, vector<string>& result) {
        if (index == s.length()) {
            result.push_back(current);
            return;
        }
        
        for (int i = index; i < s.length(); i++) {
            string word = s.substr(index, i - index + 1);
            if (dict.find(word) != dict.end()) {
                string new_current = current.empty() ? word : current + " " + word;
                word_break_util(s, dict, i + 1, new_current, result);
            }
        }
    }
    
    void generate_parentheses_util(int open, int close, 
                                  string& current, vector<string>& result) {
        if (open == 0 && close == 0) {
            result.push_back(current);
            return;
        }
        
        if (open > 0) {
            current.push_back('(');
            generate_parentheses_util(open - 1, close, current, result);
            current.pop_back();
        }
        
        if (close > open) {
            current.push_back(')');
            generate_parentheses_util(open, close - 1, current, result);
            current.pop_back();
        }
    }
};

// ============================================================================
//                      BIT MANIPULATION ALGORITHMS
// ============================================================================

class BitManipulation {
public:
    // 71. COUNT SET BITS
    int count_set_bits(int n) {
        int count = 0;
        while (n) {
            n &= (n - 1);
            count++;
        }
        return count;
    }
    
    // 72. CHECK POWER OF TWO
    bool is_power_of_two(int n) {
        return n > 0 && (n & (n - 1)) == 0;
    }
    
    // 73. FIND SINGLE NUMBER
    int single_number(vector<int>& nums) {
        int result = 0;
        for (int num : nums) {
            result ^= num;
        }
        return result;
    }
    
    // 74. SUBSET GENERATION USING BIT MANIPULATION
    vector<vector<int>> subsets_bit(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> result;
        
        for (int mask = 0; mask < (1 << n); mask++) {
            vector<int> subset;
            for (int i = 0; i < n; i++) {
                if (mask & (1 << i)) {
                    subset.push_back(nums[i]);
                }
            }
            result.push_back(subset);
        }
        
        return result;
    }
    
    // 75. FIND TWO SINGLE NUMBERS
    pair<int, int> two_single_numbers(vector<int>& nums) {
        int xor_all = 0;
        for (int num : nums) xor_all ^= num;
        
        int rightmost_set_bit = xor_all & -xor_all;
        int num1 = 0, num2 = 0;
        
        for (int num : nums) {
            if (num & rightmost_set_bit) {
                num1 ^= num;
            } else {
                num2 ^= num;
            }
        }
        
        return {num1, num2};
    }
    
    // 76. BITWISE ADDITION
    int add_without_plus(int a, int b) {
        while (b != 0) {
            int carry = a & b;
            a = a ^ b;
            b = carry << 1;
        }
        return a;
    }
    
    // 77. BITWISE MULTIPLICATION
    int multiply(int a, int b) {
        int result = 0;
        while (b > 0) {
            if (b & 1) {
                result = add_without_plus(result, a);
            }
            a <<= 1;
            b >>= 1;
        }
        return result;
    }
    
    // 78. REVERSE BITS
    uint32_t reverse_bits(uint32_t n) {
        uint32_t result = 0;
        for (int i = 0; i < 32; i++) {
            result <<= 1;
            result |= (n & 1);
            n >>= 1;
        }
        return result;
    }
    
    // 79. FIND MISSING NUMBER
    int find_missing_number(vector<int>& nums) {
        int n = nums.size();
        int xor_all = 0;
        for (int i = 1; i <= n; i++) xor_all ^= i;
        for (int num : nums) xor_all ^= num;
        return xor_all;
    }
    
    // 80. DIVIDE WITHOUT DIVISION
    int divide(int dividend, int divisor) {
        if (divisor == 0) throw runtime_error("Division by zero");
        if (dividend == INT_MIN && divisor == -1) return INT_MAX;
        
        long long a = abs((long long)dividend);
        long long b = abs((long long)divisor);
        int result = 0;
        
        while (a >= b) {
            long long temp = b, multiple = 1;
            while (a >= (temp << 1)) {
                temp <<= 1;
                multiple <<= 1;
            }
            a -= temp;
            result += multiple;
        }
        
        return ((dividend < 0) ^ (divisor < 0)) ? -result : result;
    }
};

// ============================================================================
//                      STRING ALGORITHMS
// ============================================================================

class StringAlgorithms {
public:
    // 81. KMP (Knuth-Morris-Pratt)
    vector<int> kmp_search(const string& text, const string& pattern) {
        vector<int> positions;
        int n = text.length();
        int m = pattern.length();
        
        vector<int> lps(m, 0);
        compute_lps(pattern, lps);
        
        int i = 0, j = 0;
        while (i < n) {
            if (pattern[j] == text[i]) {
                i++; j++;
            }
            if (j == m) {
                positions.push_back(i - j);
                j = lps[j-1];
            } else if (i < n && pattern[j] != text[i]) {
                if (j != 0) {
                    j = lps[j-1];
                } else {
                    i++;
                }
            }
        }
        
        return positions;
    }
    
    // 82. RABIN-KARP
    vector<int> rabin_karp_search(const string& text, const string& pattern) {
        vector<int> positions;
        int n = text.length();
        int m = pattern.length();
        const int prime = 101;
        
        long long pattern_hash = 0, text_hash = 0;
        long long h = 1;
        
        for (int i = 0; i < m - 1; i++) {
            h = (h * 256) % prime;
        }
        
        for (int i = 0; i < m; i++) {
            pattern_hash = (256 * pattern_hash + pattern[i]) % prime;
            text_hash = (256 * text_hash + text[i]) % prime;
        }
        
        for (int i = 0; i <= n - m; i++) {
            if (pattern_hash == text_hash) {
                if (text.substr(i, m) == pattern) {
                    positions.push_back(i);
                }
            }
            if (i < n - m) {
                text_hash = (256 * (text_hash - text[i] * h) + text[i + m]) % prime;
                if (text_hash < 0) text_hash += prime;
            }
        }
        
        return positions;
    }
    
    // 83. Z-ALGORITHM
    vector<int> z_algorithm_search(const string& text, const string& pattern) {
        string concat = pattern + "$" + text;
        int n = concat.length();
        vector<int> z(n, 0);
        
        int l = 0, r = 0;
        for (int i = 1; i < n; i++) {
            if (i <= r) {
                z[i] = min(r - i + 1, z[i - l]);
            }
            while (i + z[i] < n && concat[z[i]] == concat[i + z[i]]) {
                z[i]++;
            }
            if (i + z[i] - 1 > r) {
                l = i;
                r = i + z[i] - 1;
            }
        }
        
        vector<int> positions;
        for (int i = pattern.length() + 1; i < n; i++) {
            if (z[i] == pattern.length()) {
                positions.push_back(i - pattern.length() - 1);
            }
        }
        
        return positions;
    }
    
    // 84. MANACHER'S ALGORITHM
    string longest_palindromic_substring(const string& s) {
        string t = "^#";
        for (char c : s) {
            t += c;
            t += '#';
        }
        t += "$";
        
        int n = t.length();
        vector<int> p(n, 0);
        int center = 0, right = 0;
        
        for (int i = 1; i < n - 1; i++) {
            int mirror = 2 * center - i;
            if (i < right) {
                p[i] = min(right - i, p[mirror]);
            }
            
            while (t[i + p[i] + 1] == t[i - p[i] - 1]) {
                p[i]++;
            }
            
            if (i + p[i] > right) {
                center = i;
                right = i + p[i];
            }
        }
        
        int max_len = 0, center_index = 0;
        for (int i = 1; i < n - 1; i++) {
            if (p[i] > max_len) {
                max_len = p[i];
                center_index = i;
            }
        }
        
        int start = (center_index - max_len) / 2;
        return s.substr(start, max_len);
    }
    
    // 85. AHO-CORASICK
    class AhoCorasick {
    private:
        struct TrieNode {
            unordered_map<char, TrieNode*> children;
            TrieNode* fail;
            vector<int> output;
            TrieNode() : fail(nullptr) {}
        };
        
        TrieNode* root;
        
    public:
        AhoCorasick() {
            root = new TrieNode();
        }
        
        void insert(const string& word, int pattern_index) {
            TrieNode* node = root;
            for (char c : word) {
                if (!node->children[c]) {
                    node->children[c] = new TrieNode();
                }
                node = node->children[c];
            }
            node->output.push_back(pattern_index);
        }
        
        void build_failure_links() {
            queue<TrieNode*> q;
            
            // First level nodes
            for (auto& child : root->children) {
                child.second->fail = root;
                q.push(child.second);
            }
            
            // BFS to build failure links
            while (!q.empty()) {
                TrieNode* current = q.front();
                q.pop();
                
                for (auto& child : current->children) {
                    char c = child.first;
                    TrieNode* node = child.second;
                    TrieNode* fail_node = current->fail;
                    
                    while (fail_node && !fail_node->children[c]) {
                        fail_node = fail_node->fail;
                    }
                    
                    node->fail = fail_node ? fail_node->children[c] : root;
                    node->output.insert(node->output.end(), 
                                       node->fail->output.begin(), 
                                       node->fail->output.end());
                    
                    q.push(node);
                }
            }
        }
        
        vector<vector<int>> search(const string& text, int num_patterns) {
            vector<vector<int>> result(num_patterns);
            TrieNode* current = root;
            
            for (int i = 0; i < text.length(); i++) {
                char c = text[i];
                
                while (current && !current->children[c]) {
                    current = current->fail;
                }
                
                current = current ? current->children[c] : root;
                
                for (int pattern_index : current->output) {
                    result[pattern_index].push_back(i);
                }
            }
            
            return result;
        }
    };
    
private:
    void compute_lps(const string& pattern, vector<int>& lps) {
        int len = 0;
        int i = 1;
        int m = pattern.length();
        
        while (i < m) {
            if (pattern[i] == pattern[len]) {
                len++;
                lps[i] = len;
                i++;
            } else {
                if (len != 0) {
                    len = lps[len-1];
                } else {
                    lps[i] = 0;
                    i++;
                }
            }
        }
    }
};

// ============================================================================
//                      MAIN DATA STRUCTURES FOR CMS
// ============================================================================

struct User {
    int id;
    string username;
    string password;
    string name;
    string email;
    UserRole role;
    bool is_active;

    User() : id(0), role(UserRole::Student), is_active(false) {}
    User(int i, string u, string p, string n, string e, UserRole r)
        : id(i), username(u), password(p), name(n), email(e), role(r), is_active(true) {}
    
    bool authenticate(const string& pass) const {
        return password == pass;
    }
    
    bool has_admin_access() const {
        return role == UserRole::Admin || role == UserRole::Registrar;
    }
    
    bool has_professor_access() const {
        return role == UserRole::Professor || has_admin_access();
    }
    
    void display() const {
        cout << "ID: " << id << " | Username: " << username << " | Name: " << name 
             << " | Role: " << static_cast<int>(role) << " | Active: " << (is_active ? "Yes" : "No") << endl;
    }
};

struct StudentRecord {
    int id;
    string name;
    string email;
    Year year;
    double gpa;
    vector<int> completed_courses;
    vector<string> enrolled_sections;
    vector<pair<string, char>> grades; // course_code, grade
    int advisor_id;
    
    void update_gpa() {
        double total_points = 0;
        double total_credits = 0;
        
        // GPA calculation logic
        for (const auto& grade : grades) {
            char g = grade.second;
            int points = 0;
            if (g == 'A') points = 4;
            else if (g == 'B') points = 3;
            else if (g == 'C') points = 2;
            else if (g == 'D') points = 1;
            
            total_points += points;
            total_credits += 1;
        }
        
        gpa = (total_credits > 0) ? total_points / total_credits : 0.0;
    }
    
    void display() const {
        cout << "Student ID: " << id << " | Name: " << name 
             << " | Year: " << static_cast<int>(year) << " | GPA: " << fixed << setprecision(2) << gpa << endl;
    }
};

struct CourseRecord {
    string code;
    string title;
    string description;
    int credits;
    int capacity;
    CourseStatus status;
    vector<string> prerequisites;
    int department_id;
    
    void display() const {
        cout << "Code: " << code << " | Title: " << title 
             << " | Credits: " << credits << " | Capacity: " << capacity 
             << " | Status: " << static_cast<int>(status) << endl;
    }
};

struct SectionRecord {
    string course_code;
    int section_id;
    int instructor_id;
    vector<pair<int, int>> schedule; // (day, hour)
    bitset<TOTAL_SLOTS> schedule_mask;
    int capacity;
    unordered_set<int> enrolled_students;
    priority_queue<tuple<int, int, int>> waitlist; // (priority, timestamp, student_id)
    string room;
    
    string get_key() const {
        return course_code + "_" + to_string(section_id);
    }
    
    void display() const {
        cout << "Course: " << course_code << " | Section: " << section_id 
             << " | Instructor: " << instructor_id << " | Capacity: " << capacity 
             << " | Enrolled: " << enrolled_students.size() 
             << " | Waitlist: " << waitlist.size() << endl;
    }
};

struct InstructorRecord {
    int id;
    string name;
    Department department;
    vector<string> teaching_sections;
    vector<string> research_interests;
    
    void display() const {
        cout << "Instructor ID: " << id << " | Name: " << name 
             << " | Department: " << static_cast<int>(department) 
             << " | Sections: " << teaching_sections.size() << endl;
    }
};

// ============================================================================
//                      COURSE MANAGEMENT SYSTEM
// ============================================================================

class CourseManagementSystem {
private:
    // Core Data Stores
    unordered_map<int, User> users;
    unordered_map<int, StudentRecord> students;
    unordered_map<string, CourseRecord> courses;
    unordered_map<int, InstructorRecord> instructors;
    unordered_map<string, SectionRecord> sections;
    unordered_map<int, vector<pair<string, char>>> enrollments;
    
    // Advanced DSA Structures
    Trie course_trie;
    AVLTree<string, CourseRecord> course_avl;
    SkipList student_skiplist;
    BloomFilter course_bloom_filter;
    BPlusTree course_bplus_tree;
    Graph course_graph;
    SearchSort search_sort;
    DynamicProgramming dp;
    GreedyAlgorithms greedy;
    Backtracking backtracking;
    BitManipulation bit_manip;
    StringAlgorithms string_algo;
    
    // Utility
    stack<function<void()>> undo_stack;
    int current_user_id;
    int next_id;
    
    // Helper functions
    bitset<TOTAL_SLOTS> get_student_schedule(int student_id) {
        bitset<TOTAL_SLOTS> schedule;
        if (students.find(student_id) == students.end()) return schedule;
        
        for (const auto& section_key : students[student_id].enrolled_sections) {
            if (sections.find(section_key) != sections.end()) {
                schedule |= sections[section_key].schedule_mask;
            }
        }
        return schedule;
    }
    
    bool check_prerequisites(int student_id, const string& course_code) {
        if (courses.find(course_code) == courses.end()) return false;
        if (students.find(student_id) == students.end()) return false;
        
        const auto& prereqs = courses[course_code].prerequisites;
        const auto& completed = students[student_id].completed_courses;
        
        for (const auto& prereq : prereqs) {
            bool found = false;
            for (int completed_course : completed) {
                if (courses.find(prereq) != courses.end()) {
                    // Check if student has completed this course
                    for (const auto& grade : students[student_id].grades) {
                        if (grade.first == prereq && (grade.second == 'A' || grade.second == 'B' || 
                            grade.second == 'C' || grade.second == 'D')) {
                            found = true;
                            break;
                        }
                    }
                }
                if (found) break;
            }
            if (!found) return false;
        }
        return true;
    }
    
    void add_to_history(const string& action) {
        // Log action to history
        ofstream log_file("system_log.txt", ios::app);
        if (log_file.is_open()) {
            auto now = chrono::system_clock::now();
            auto now_time = chrono::system_clock::to_time_t(now);
            log_file << ctime(&now_time) << "User " << current_user_id << ": " << action << endl;
            log_file.close();
        }
    }
    
public:
    CourseManagementSystem() : current_user_id(-1), next_id(1000) {
        // Initialize with admin user
        users[1] = User(1, "admin", "admin123", "System Administrator", 
                       "admin@university.edu", UserRole::Admin);
        
        // Initialize other structures
        course_bloom_filter = BloomFilter(10000, 3);
        student_skiplist = SkipList(16, 0.5);
        course_bplus_tree = BPlusTree(BPLUS_TREE_ORDER);
        
        cout << "Course Management System Initialized!" << endl;
        cout << "Default Admin: username=admin, password=admin123" << endl;
    }
    
    // ==================== USER MANAGEMENT ====================
    bool login(const string& username, const string& password) {
        for (const auto& user : users) {
            if (user.second.username == username && user.second.authenticate(password)) {
                current_user_id = user.first;
                cout << "Login successful! Welcome " << user.second.name << endl;
                add_to_history("Logged in");
                return true;
            }
        }
        cout << "Invalid username or password!" << endl;
        return false;
    }
    
    void logout() {
        if (current_user_id != -1) {
            add_to_history("Logged out");
            cout << "Logged out successfully!" << endl;
        }
        current_user_id = -1;
    }
    
    void add_user(UserRole role, const string& username, const string& password, 
                 const string& name, const string& email) {
        if (current_user_id == -1 || !users[current_user_id].has_admin_access()) {
            cout << "Access denied! Admin privileges required." << endl;
            return;
        }
        
        int new_id = ++next_id;
        users[new_id] = User(new_id, username, password, name, email, role);
        
        cout << "User added successfully with ID: " << new_id << endl;
        add_to_history("Added user: " + username);
        
        undo_stack.push([this, new_id]() {
            users.erase(new_id);
        });
    }
    
    // ==================== STUDENT MANAGEMENT ====================
    void add_student(const string& name, const string& email, Year year, int advisor_id = -1) {
        if (current_user_id == -1 || !users[current_user_id].has_admin_access()) {
            cout << "Access denied!" << endl;
            return;
        }
        
        int new_id = ++next_id;
        StudentRecord new_student{new_id, name, email, year, 0.0, {}, {}, {}, advisor_id};
        students[new_id] = new_student;
        student_skiplist.insert(new_id, name);
        
        cout << "Student added successfully with ID: " << new_id << endl;
        add_to_history("Added student: " + name);
        
        undo_stack.push([this, new_id]() {
            students.erase(new_id);
        });
    }
    
    void update_student_gpa(int student_id) {
        if (students.find(student_id) == students.end()) {
            cout << "Student not found!" << endl;
            return;
        }
        
        students[student_id].update_gpa();
        cout << "GPA updated successfully!" << endl;
        add_to_history("Updated GPA for student: " + to_string(student_id));
    }
    
    // ==================== COURSE MANAGEMENT ====================
    void add_course(const string& code, const string& title, const string& description,
                   int credits, int capacity, const vector<string>& prerequisites,
                   int department_id) {
        if (current_user_id == -1 || !users[current_user_id].has_professor_access()) {
            cout << "Access denied!" << endl;
            return;
        }
        
        CourseRecord new_course{code, title, description, credits, capacity, 
                               CourseStatus::Active, prerequisites, department_id};
        courses[code] = new_course;
        course_trie.insert(title, code);
        course_avl.insert(code, new_course);
        course_bloom_filter.insert(code);
        course_bplus_tree.insert(stoi(code.substr(2)), code);
        
        // Add to course graph
        for (const auto& prereq : prerequisites) {
            course_graph.add_prerequisite(code, prereq);
        }
        
        cout << "Course added successfully!" << endl;
        add_to_history("Added course: " + code);
        
        undo_stack.push([this, code]() {
            courses.erase(code);
            course_avl.insert(code, CourseRecord()); // Remove from AVL
        });
    }
    
    // ==================== INSTRUCTOR MANAGEMENT ====================
    void add_instructor(const string& name, Department department,
                       const vector<string>& research_interests = {}) {
        if (current_user_id == -1 || !users[current_user_id].has_admin_access()) {
            cout << "Access denied!" << endl;
            return;
        }
        
        int new_id = ++next_id;
        InstructorRecord new_instructor{new_id, name, department, {}, research_interests};
        instructors[new_id] = new_instructor;
        
        cout << "Instructor added successfully with ID: " << new_id << endl;
        add_to_history("Added instructor: " + name);
        
        undo_stack.push([this, new_id]() {
            instructors.erase(new_id);
        });
    }
    
    // ==================== SECTION MANAGEMENT ====================
    void add_section(const string& course_code, int section_id, int instructor_id,
                    const vector<pair<int, int>>& schedule, int capacity,
                    const string& room = "") {
        if (current_user_id == -1 || !users[current_user_id].has_professor_access()) {
            cout << "Access denied!" << endl;
            return;
        }
        
        string section_key = course_code + "_" + to_string(section_id);
        
        SectionRecord new_section;
        new_section.course_code = course_code;
        new_section.section_id = section_id;
        new_section.instructor_id = instructor_id;
        new_section.schedule = schedule;
        new_section.capacity = capacity;
        new_section.room = room;
        
        // Build schedule mask
        for (const auto& slot : schedule) {
            int day = slot.first;
            int hour = slot.second;
            if (day >= 0 && day < DAYS && hour >= 0 && hour < HOURS) {
                int idx = day * HOURS + hour;
                new_section.schedule_mask.set(idx);
            }
        }
        
        sections[section_key] = new_section;
        
        if (instructors.find(instructor_id) != instructors.end()) {
            instructors[instructor_id].teaching_sections.push_back(section_key);
        }
        
        cout << "Section added successfully!" << endl;
        add_to_history("Added section: " + section_key);
        
        undo_stack.push([this, section_key, instructor_id]() {
            sections.erase(section_key);
            if (instructors.find(instructor_id) != instructors.end()) {
                auto& instr_sections = instructors[instructor_id].teaching_sections;
                instr_sections.erase(remove(instr_sections.begin(), instr_sections.end(), 
                                          section_key), instr_sections.end());
            }
        });
    }
    
    // ==================== ENROLLMENT MANAGEMENT ====================
    void enroll_student(int student_id, const string& section_key) {
        if (current_user_id == -1) {
            cout << "Please login first!" << endl;
            return;
        }
        
        if (students.find(student_id) == students.end()) {
            cout << "Student not found!" << endl;
            return;
        }
        
        if (sections.find(section_key) == sections.end()) {
            cout << "Section not found!" << endl;
            return;
        }
        
        SectionRecord& section = sections[section_key];
        StudentRecord& student = students[student_id];
        CourseRecord& course = courses[section.course_code];
        
        // Check prerequisites
        if (!check_prerequisites(student_id, section.course_code)) {
            cout << "Prerequisites not satisfied for course: " << section.course_code << endl;
            return;
        }
        
        // Check schedule conflict
        bitset<TOTAL_SLOTS> student_schedule = get_student_schedule(student_id);
        if ((student_schedule & section.schedule_mask).any()) {
            cout << "Schedule conflict detected!" << endl;
            return;
        }
        
        // Check capacity
        if (section.enrolled_students.size() < section.capacity) {
            section.enrolled_students.insert(student_id);
            student.enrolled_sections.push_back(section_key);
            
            // Add to enrollments with empty grade
            enrollments[student_id].emplace_back(section_key, ' ');
            
            cout << "Student enrolled successfully!" << endl;
            add_to_history("Enrolled student " + to_string(student_id) + " in " + section_key);
            
            undo_stack.push([this, student_id, section_key]() {
                sections[section_key].enrolled_students.erase(student_id);
                auto& student_sections = students[student_id].enrolled_sections;
                student_sections.erase(remove(student_sections.begin(), 
                                            student_sections.end(), section_key), 
                                      student_sections.end());
                
                auto& student_enrollments = enrollments[student_id];
                student_enrollments.erase(remove_if(student_enrollments.begin(),
                                                  student_enrollments.end(),
                                                  [&](const pair<string, char>& e) {
                                                      return e.first == section_key;
                                                  }), student_enrollments.end());
            });
        } else {
            // Add to waitlist
            int priority = 3 - static_cast<int>(student.year); // Senior gets priority
            int timestamp = chrono::duration_cast<chrono::seconds>(
                chrono::system_clock::now().time_since_epoch()).count();
            section.waitlist.push({priority, timestamp, student_id});
            
            cout << "Course full! Added to waitlist at position " << section.waitlist.size() << endl;
            add_to_history("Added student " + to_string(student_id) + " to waitlist for " + section_key);
        }
    }
    
    void drop_course(int student_id, const string& section_key) {
        if (current_user_id == -1) {
            cout << "Please login first!" << endl;
            return;
        }
        
        if (students.find(student_id) == students.end() || 
            sections.find(section_key) == sections.end()) {
            cout << "Student or section not found!" << endl;
            return;
        }
        
        SectionRecord& section = sections[section_key];
        
        if (section.enrolled_students.find(student_id) == section.enrolled_students.end()) {
            cout << "Student not enrolled in this section!" << endl;
            return;
        }
        
        // Remove from enrollment
        section.enrolled_students.erase(student_id);
        auto& student_sections = students[student_id].enrolled_sections;
        student_sections.erase(remove(student_sections.begin(), 
                                    student_sections.end(), section_key), 
                              student_sections.end());
        
        // Remove from enrollments
        auto& student_enrollments = enrollments[student_id];
        student_enrollments.erase(remove_if(student_enrollments.begin(),
                                          student_enrollments.end(),
                                          [&](const pair<string, char>& e) {
                                              return e.first == section_key;
                                          }), student_enrollments.end());
        
        cout << "Course dropped successfully!" << endl;
        add_to_history("Student " + to_string(student_id) + " dropped " + section_key);
        
        // Promote from waitlist
        if (!section.waitlist.empty()) {
            auto [priority, timestamp, waitlisted_student] = section.waitlist.top();
            section.waitlist.pop();
            
            section.enrolled_students.insert(waitlisted_student);
            students[waitlisted_student].enrolled_sections.push_back(section_key);
            enrollments[waitlisted_student].emplace_back(section_key, ' ');
            
            cout << "Promoted student " << waitlisted_student << " from waitlist!" << endl;
            add_to_history("Promoted student " + to_string(waitlisted_student) + " from waitlist");
        }
        
        undo_stack.push([this, student_id, section_key]() {
            sections[section_key].enrolled_students.insert(student_id);
            students[student_id].enrolled_sections.push_back(section_key);
            enrollments[student_id].emplace_back(section_key, ' ');
        });
    }
    
    // ==================== GRADE MANAGEMENT ====================
    void assign_grade(int student_id, const string& section_key, char grade) {
        if (current_user_id == -1 || !users[current_user_id].has_professor_access()) {
            cout << "Access denied!" << endl;
            return;
        }
        
        if (enrollments.find(student_id) == enrollments.end()) {
            cout << "Student not enrolled in any courses!" << endl;
            return;
        }
        
        auto& student_enrollments = enrollments[student_id];
        for (auto& enrollment : student_enrollments) {
            if (enrollment.first == section_key) {
                enrollment.second = grade;
                
                // Add to student's grade record
                string course_code = sections[section_key].course_code;
                students[student_id].grades.emplace_back(course_code, grade);
                
                // Mark course as completed
                students[student_id].completed_courses.push_back(stoi(course_code.substr(2)));
                
                // Update GPA
                students[student_id].update_gpa();
                
                cout << "Grade assigned successfully!" << endl;
                add_to_history("Assigned grade " + string(1, grade) + " to student " + 
                             to_string(student_id) + " for " + section_key);
                
                undo_stack.push([this, student_id, course_code]() {
                    // Remove grade from student record
                    auto& student_grades = students[student_id].grades;
                    student_grades.erase(remove_if(student_grades.begin(),
                                                 student_grades.end(),
                                                 [&](const pair<string, char>& g) {
                                                     return g.first == course_code;
                                                 }), student_grades.end());
                    
                    // Remove from completed courses
                    auto& completed = students[student_id].completed_courses;
                    int course_num = stoi(course_code.substr(2));
                    completed.erase(remove(completed.begin(), completed.end(), course_num), 
                                  completed.end());
                    
                    students[student_id].update_gpa();
                });
                return;
            }
        }
        
        cout << "Student not enrolled in this section!" << endl;
    }
    
    // ==================== SEARCH OPERATIONS ====================
    vector<string> search_courses_by_title(const string& query) {
        return course_trie.search_prefix(query);
    }
    
    vector<string> search_courses_by_keyword(const string& keyword) {
        vector<string> results;
        for (const auto& course : courses) {
            if (course.second.title.find(keyword) != string::npos ||
                course.second.description.find(keyword) != string::npos) {
                results.push_back(course.first);
            }
        }
        return results;
    }
    
    // ==================== SCHEDULE MANAGEMENT ====================
    void display_student_schedule(int student_id) {
        if (students.find(student_id) == students.end()) {
            cout << "Student not found!" << endl;
            return;
        }
        
        cout << "\n=== SCHEDULE FOR STUDENT " << student_id << " ===" << endl;
        bitset<TOTAL_SLOTS> schedule = get_student_schedule(student_id);
        
        vector<vector<string>> weekly_schedule(DAYS, vector<string>(HOURS, "Free"));
        
        for (const auto& section_key : students[student_id].enrolled_sections) {
            if (sections.find(section_key) != sections.end()) {
                const auto& section = sections[section_key];
                for (const auto& slot : section.schedule) {
                    int day = slot.first;
                    int hour = slot.second;
                    if (day >= 0 && day < DAYS && hour >= 0 && hour < HOURS) {
                        weekly_schedule[day][hour] = section.course_code + " Sec" + 
                                                    to_string(section.section_id);
                    }
                }
            }
        }
        
        vector<string> days = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
        cout << setw(8) << "Hour";
        for (int day = 0; day < DAYS; day++) {
            cout << setw(15) << days[day];
        }
        cout << endl;
        
        for (int hour = 8; hour < 18; hour++) { // Display 8 AM to 6 PM
            cout << setw(2) << hour << ":00" << setw(3);
            for (int day = 0; day < DAYS; day++) {
                cout << setw(15) << weekly_schedule[day][hour];
            }
            cout << endl;
        }
    }
    
    // ==================== ADVANCED DSA DEMONSTRATIONS ====================
    void demonstrate_all_dsa() {
        cout << "\n" << string(80, '=') << endl;
        cout << "           DEMONSTRATING ALL DATA STRUCTURES & ALGORITHMS" << endl;
        cout << string(80, '=') << endl;
        
        // 1. Arrays/Vectors
        cout << "\n1. ARRAYS/VECTORS:" << endl;
        DynamicArray arr;
        for (int i = 1; i <= 5; i++) arr.push_back(i * 10);
        cout << "   Created dynamic array with values: ";
        for (int i = 0; i < arr.get_size(); i++) {
            cout << arr.get(i) << " ";
        }
        cout << endl;
        
        // 2. Linked Lists
        cout << "\n2. LINKED LISTS:" << endl;
        SinglyLinkedList<int> sll;
        sll.insert_at_end(10);
        sll.insert_at_end(20);
        sll.insert_at_beginning(5);
        cout << "   Singly Linked List: ";
        sll.display();
        
        // 3. Stacks
        cout << "\n3. STACKS:" << endl;
        stack<int> st;
        st.push(1); st.push(2); st.push(3);
        cout << "   Stack operations: Push 1,2,3 | Top: " << st.top() 
             << " | Pop: " << st.top();
        st.pop();
        cout << " | New Top: " << st.top() << endl;
        
        // 4. Queues
        cout << "\n4. QUEUES:" << endl;
        queue<int> q;
        q.push(1); q.push(2); q.push(3);
        cout << "   Queue operations: Enqueue 1,2,3 | Front: " << q.front()
             << " | Dequeue: " << q.front();
        q.pop();
        cout << " | New Front: " << q.front() << endl;
        
        // 5. Binary Search Tree
        cout << "\n5. BINARY SEARCH TREE:" << endl;
        BinarySearchTree<int, string> bst;
        bst.insert(50, "CS101");
        bst.insert(30, "MATH101");
        bst.insert(70, "PHYS101");
        cout << "   BST created with 3 courses" << endl;
        
        // 6. AVL Tree
        cout << "\n6. AVL TREE (Self-balancing):" << endl;
        AVLTree<int, string> avl;
        for (int i = 1; i <= 10; i++) {
            avl.insert(i, "Course" + to_string(i));
        }
        cout << "   AVL Tree created with 10 courses" << endl;
        
        // 7. Segment Tree
        cout << "\n7. SEGMENT TREE:" << endl;
        vector<int> grades = {85, 90, 78, 92, 88, 76, 95};
        SegmentTree seg_tree(grades);
        cout << "   Max grade in range [2,5]: " << seg_tree.range_max_query(2, 5) << endl;
        
        // 8. Trie
        cout << "\n8. TRIE (Prefix Search):" << endl;
        Trie trie_demo;
        trie_demo.insert("Database", "CS301");
        trie_demo.insert("Data Structures", "CS201");
        trie_demo.insert("Algorithms", "CS401");
        auto trie_results = trie_demo.search_prefix("Data");
        cout << "   Courses starting with 'Data': ";
        for (const auto& course : trie_results) cout << course << " ";
        cout << endl;
        
        // 9. Graph Algorithms
        cout << "\n9. GRAPH ALGORITHMS:" << endl;
        Graph graph_demo;
        graph_demo.add_edge("CS101", "CS201", 1);
        graph_demo.add_edge("CS201", "CS301", 1);
        graph_demo.add_edge("MATH101", "CS201", 1);
        auto bfs_result = graph_demo.bfs("CS101");
        cout << "   BFS from CS101: ";
        for (const auto& node : bfs_result) cout << node << " ";
        cout << endl;
        
        // 10. Sorting Algorithms
        cout << "\n10. SORTING ALGORITHMS:" << endl;
        vector<int> nums = {64, 34, 25, 12, 22, 11, 90};
        search_sort.quick_sort(nums, 0, nums.size() - 1);
        cout << "   Quick Sort result: ";
        for (int num : nums) cout << num << " ";
        cout << endl;
        
        // 11. Dynamic Programming
        cout << "\n11. DYNAMIC PROGRAMMING:" << endl;
        vector<int> weights = {1, 3, 4, 5};
        vector<int> values = {1, 4, 5, 7};
        int capacity = 7;
        int max_value = dp.knapsack_01(weights, values, capacity);
        cout << "   0/1 Knapsack (Capacity=7): Max value = " << max_value << endl;
        
        // 12. Backtracking
        cout << "\n12. BACKTRACKING:" << endl;
        auto nqueens = backtracking.solve_n_queens(4);
        cout << "   Number of solutions for 4-Queens: " << nqueens.size() << endl;
        
        // 13. Bit Manipulation
        cout << "\n13. BIT MANIPULATION:" << endl;
        int bit_num = 29;
        cout << "   Number of set bits in " << bit_num << ": " 
             << bit_manip.count_set_bits(bit_num) << endl;
        
        // 14. String Algorithms
        cout << "\n14. STRING ALGORITHMS:" << endl;
        string text = "ABABDABACDABABCABAB";
        string pattern = "ABABCABAB";
        auto kmp_positions = string_algo.kmp_search(text, pattern);
        cout << "   KMP found pattern at positions: ";
        for (int pos : kmp_positions) cout << pos << " ";
        cout << endl;
        
        cout << "\n" << string(80, '=') << endl;
        cout << "                    DSA DEMONSTRATION COMPLETE!" << endl;
        cout << string(80, '=') << endl;
    }
    
    // ==================== ADMIN FUNCTIONS ====================
    void generate_report() {
        if (current_user_id == -1 || !users[current_user_id].has_admin_access()) {
            cout << "Access denied! Admin privileges required." << endl;
            return;
        }
        
        cout << "\n=== SYSTEM REPORT ===" << endl;
        cout << "Total Users: " << users.size() << endl;
        cout << "Total Students: " << students.size() << endl;
        cout << "Total Courses: " << courses.size() << endl;
        cout << "Total Instructors: " << instructors.size() << endl;
        cout << "Total Sections: " << sections.size() << endl;
        
        // Course statistics
        int total_capacity = 0;
        int total_enrolled = 0;
        for (const auto& section : sections) {
            total_capacity += section.second.capacity;
            total_enrolled += section.second.enrolled_students.size();
        }
        
        cout << "Total Course Capacity: " << total_capacity << endl;
        cout << "Total Enrolled Students: " << total_enrolled << endl;
        cout << "Overall Enrollment Rate: " 
             << fixed << setprecision(2) 
             << (total_capacity > 0 ? (double)total_enrolled / total_capacity * 100 : 0)
             << "%" << endl;
        
        // Student GPA statistics
        double total_gpa = 0;
        int count = 0;
        for (const auto& student : students) {
            total_gpa += student.second.gpa;
            count++;
        }
        cout << "Average Student GPA: " 
             << fixed << setprecision(2) 
             << (count > 0 ? total_gpa / count : 0) << endl;
        
        add_to_history("Generated system report");
    }
    
    void backup_data(const string& filename) {
        if (current_user_id == -1 || !users[current_user_id].has_admin_access()) {
            cout << "Access denied! Admin privileges required." << endl;
            return;
        }
        
        ofstream file(filename);
        if (!file) {
            cout << "Error creating backup file!" << endl;
            return;
        }
        
        // Backup users
        file << "USERS\n";
        for (const auto& user : users) {
            file << user.first << "," << user.second.username << "," 
                 << user.second.password << "," << user.second.name << ","
                 << user.second.email << "," << static_cast<int>(user.second.role) << "\n";
        }
        
        // Backup students
        file << "STUDENTS\n";
        for (const auto& student : students) {
            file << student.first << "," << student.second.name << ","
                 << student.second.email << "," << static_cast<int>(student.second.year) << ","
                 << student.second.gpa << "," << student.second.advisor_id << "\n";
        }
        
        // Backup courses
        file << "COURSES\n";
        for (const auto& course : courses) {
            file << course.first << "," << course.second.title << ","
                 << course.second.description << "," << course.second.credits << ","
                 << course.second.capacity << "," << static_cast<int>(course.second.status) << ","
                 << course.second.department_id;
            for (const auto& prereq : course.second.prerequisites) {
                file << ";" << prereq;
            }
            file << "\n";
        }
        
        file.close();
        cout << "Backup created successfully: " << filename << endl;
        add_to_history("Created backup: " + filename);
    }
    
    void restore_data(const string& filename) {
        if (current_user_id == -1 || !users[current_user_id].has_admin_access()) {
            cout << "Access denied! Admin privileges required." << endl;
            return;
        }
        
        ifstream file(filename);
        if (!file) {
            cout << "Error opening backup file!" << endl;
            return;
        }
        
        // Clear current data
        users.clear();
        students.clear();
        courses.clear();
        instructors.clear();
        sections.clear();
        enrollments.clear();
        
        string line;
        string current_section;
        
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            if (line == "USERS" || line == "STUDENTS" || line == "COURSES" || 
                line == "INSTRUCTORS" || line == "SECTIONS") {
                current_section = line;
                continue;
            }
            
            stringstream ss(line);
            string token;
            vector<string> tokens;
            
            while (getline(ss, token, ',')) {
                tokens.push_back(token);
            }
            
            if (current_section == "USERS" && tokens.size() >= 6) {
                int id = stoi(tokens[0]);
                UserRole role = static_cast<UserRole>(stoi(tokens[5]));
                users[id] = User(id, tokens[1], tokens[2], tokens[3], tokens[4], role);
            }
            else if (current_section == "STUDENTS" && tokens.size() >= 6) {
                int id = stoi(tokens[0]);
                Year year = static_cast<Year>(stoi(tokens[3]));
                double gpa = stod(tokens[4]);
                int advisor_id = stoi(tokens[5]);
                
                StudentRecord student{id, tokens[1], tokens[2], year, gpa, {}, {}, {}, advisor_id};
                students[id] = student;
            }
            else if (current_section == "COURSES" && tokens.size() >= 7) {
                string code = tokens[0];
                CourseStatus status = static_cast<CourseStatus>(stoi(tokens[5]));
                int dept_id = stoi(tokens[6]);
                
                vector<string> prereqs;
                if (tokens.size() > 7) {
                    stringstream prereq_ss(tokens[7]);
                    string prereq;
                    while (getline(prereq_ss, prereq, ';')) {
                        if (!prereq.empty()) prereqs.push_back(prereq);
                    }
                }
                
                CourseRecord course{code, tokens[1], tokens[2], stoi(tokens[3]), 
                                   stoi(tokens[4]), status, prereqs, dept_id};
                courses[code] = course;
            }
        }
        
        file.close();
        cout << "Data restored successfully from: " << filename << endl;
        add_to_history("Restored data from: " + filename);
    }
    
    // ==================== DISPLAY FUNCTIONS ====================
    void display_all_users() {
        if (current_user_id == -1 || !users[current_user_id].has_admin_access()) {
            cout << "Access denied!" << endl;
            return;
        }
        
        cout << "\n=== ALL USERS ===" << endl;
        for (const auto& user : users) {
            user.second.display();
        }
        cout << "Total: " << users.size() << " users" << endl;
    }
    
    void display_all_students() {
        if (current_user_id == -1) {
            cout << "Please login first!" << endl;
            return;
        }
        
        cout << "\n=== ALL STUDENTS ===" << endl;
        for (const auto& student : students) {
            student.second.display();
        }
        cout << "Total: " << students.size() << " students" << endl;
    }
    
    void display_all_courses() {
        if (current_user_id == -1) {
            cout << "Please login first!" << endl;
            return;
        }
        
        cout << "\n=== ALL COURSES ===" << endl;
        for (const auto& course : courses) {
            course.second.display();
        }
        cout << "Total: " << courses.size() << " courses" << endl;
    }
    
    void display_all_sections() {
        if (current_user_id == -1) {
            cout << "Please login first!" << endl;
            return;
        }
        
        cout << "\n=== ALL SECTIONS ===" << endl;
        for (const auto& section : sections) {
            section.second.display();
        }
        cout << "Total: " << sections.size() << " sections" << endl;
    }
    
    void display_student_details(int student_id) {
        if (current_user_id == -1) {
            cout << "Please login first!" << endl;
            return;
        }
        
        if (students.find(student_id) == students.end()) {
            cout << "Student not found!" << endl;
            return;
        }
        
        const auto& student = students[student_id];
        
        cout << "\n=== STUDENT DETAILS ===" << endl;
        student.display();
        cout << "Email: " << student.email << endl;
        cout << "Advisor ID: " << student.advisor_id << endl;
        
        cout << "\nEnrolled Sections:" << endl;
        for (const auto& section_key : student.enrolled_sections) {
            if (sections.find(section_key) != sections.end()) {
                cout << "  - " << section_key << endl;
            }
        }
        
        cout << "\nGrades:" << endl;
        for (const auto& grade : student.grades) {
            cout << "  - " << grade.first << ": " << grade.second << endl;
        }
        
        cout << "\nCompleted Courses:" << endl;
        for (int course_id : student.completed_courses) {
            cout << "  - Course " << course_id << endl;
        }
    }
    
    // ==================== UTILITY FUNCTIONS ====================
    void undo_last_operation() {
        if (undo_stack.empty()) {
            cout << "No operations to undo!" << endl;
            return;
        }
        
        undo_stack.top()();
        undo_stack.pop();
        cout << "Last operation undone successfully!" << endl;
        add_to_history("Undo operation performed");
    }
    
    void clear_system() {
        if (current_user_id == -1 || !users[current_user_id].has_admin_access()) {
            cout << "Access denied! Admin privileges required." << endl;
            return;
        }
        
        char confirm;
        cout << "WARNING: This will clear ALL data except admin account!" << endl;
        cout << "Are you sure? (y/n): ";
        cin >> confirm;
        
        if (confirm == 'y' || confirm == 'Y') {
            students.clear();
            courses.clear();
            instructors.clear();
            sections.clear();
            enrollments.clear();
            
            while (!undo_stack.empty()) undo_stack.pop();
            
            cout << "System cleared successfully!" << endl;
            add_to_history("Cleared all system data");
        } else {
            cout << "Operation cancelled." << endl;
        }
    }
    
    void load_sample_data() {
        if (current_user_id == -1 || !users[current_user_id].has_admin_access()) {
            cout << "Access denied! Admin privileges required." << endl;
            return;
        }
        
        cout << "Loading sample data..." << endl;
        
        // Add sample students
        add_student("John Doe", "john@university.edu", Year::Sophomore, 2001);
        add_student("Jane Smith", "jane@university.edu", Year::Junior, 2001);
        add_student("Bob Johnson", "bob@university.edu", Year::Freshman, 2002);
        add_student("Alice Brown", "alice@university.edu", Year::Senior, 2002);
        
        // Add sample courses
        add_course("CS101", "Introduction to Computer Science", 
                  "Basic programming concepts", 3, 50, {}, 1);
        add_course("CS201", "Data Structures and Algorithms", 
                  "Fundamental data structures", 4, 40, {"CS101"}, 1);
        add_course("CS301", "Database Systems", 
                  "Introduction to databases", 3, 30, {"CS201"}, 1);
        add_course("MATH101", "Calculus I", 
                  "Differential calculus", 4, 60, {}, 2);
        add_course("PHYS101", "Physics I", 
                  "Mechanics and thermodynamics", 4, 55, {}, 3);
        
        // Add sample instructors
        add_instructor("Dr. Smith", Department::CS, {"AI", "Machine Learning"});
        add_instructor("Dr. Johnson", Department::Math, {"Calculus", "Algebra"});
        add_instructor("Dr. Williams", Department::Physics, {"Quantum Mechanics", "Relativity"});
        
        // Add sample sections
        add_section("CS101", 1, 2001, {{0, 9}, {2, 9}}, 30, "Room 101");
        add_section("CS101", 2, 2001, {{1, 14}, {3, 14}}, 20, "Room 102");
        add_section("CS201", 1, 2001, {{1, 10}, {3, 10}}, 25, "Room 201");
        add_section("MATH101", 1, 2002, {{0, 8}, {2, 8}, {4, 8}}, 40, "Room 301");
        add_section("PHYS101", 1, 2003, {{1, 13}, {3, 13}}, 35, "Lab 101");
        
        cout << "Sample data loaded successfully!" << endl;
        add_to_history("Loaded sample data");
    }
    
    // ==================== GETTERS ====================
    bool is_logged_in() const { return current_user_id != -1; }
    bool is_admin() const { 
        return current_user_id != -1 && users.at(current_user_id).has_admin_access(); 
    }
    bool is_professor() const { 
        return current_user_id != -1 && users.at(current_user_id).has_professor_access(); 
    }
    int get_current_user_id() const { return current_user_id; }
};

// ============================================================================
//                      USER INTERFACE
// ============================================================================

void display_main_menu() {
    cout << "\n" << string(70, '=') << endl;
    cout << "              COURSE MANAGEMENT SYSTEM - MAIN MENU" << endl;
    cout << string(70, '=') << endl;
    cout << "1.  Login" << endl;
    cout << "2.  Display All Students" << endl;
    cout << "3.  Display All Courses" << endl;
    cout << "4.  Display All Sections" << endl;
    cout << "5.  Search Courses" << endl;
    cout << "6.  Display Student Schedule" << endl;
    cout << "7.  Display Student Details" << endl;
    cout << "8.  Demonstrate All DSA" << endl;
    cout << "9.  Admin Menu" << endl;
    cout << "10. Professor Menu" << endl;
    cout << "11. Student Menu" << endl;
    cout << "12. Logout" << endl;
    cout << "13. Exit" << endl;
    cout << string(70, '=') << endl;
    cout << "Enter your choice (1-13): ";
}

void display_admin_menu() {
    cout << "\n" << string(60, '=') << endl;
    cout << "                 ADMIN MENU" << endl;
    cout << string(60, '=') << endl;
    cout << "1.  Add User" << endl;
    cout << "2.  Add Student" << endl;
    cout << "3.  Add Instructor" << endl;
    cout << "4.  Add Course" << endl;
    cout << "5.  Add Section" << endl;
    cout << "6.  Display All Users" << endl;
    cout << "7.  Generate System Report" << endl;
    cout << "8.  Backup Data" << endl;
    cout << "9.  Restore Data" << endl;
    cout << "10. Load Sample Data" << endl;
    cout << "11. Clear System Data" << endl;
    cout << "12. Undo Last Operation" << endl;
    cout << "13. Return to Main Menu" << endl;
    cout << string(60, '=') << endl;
    cout << "Enter your choice (1-13): ";
}

void display_professor_menu() {
    cout << "\n" << string(60, '=') << endl;
    cout << "               PROFESSOR MENU" << endl;
    cout << string(60, '=') << endl;
    cout << "1.  Add Course" << endl;
    cout << "2.  Add Section" << endl;
    cout << "3.  Assign Grade" << endl;
    cout << "4.  View Section Enrollment" << endl;
    cout << "5.  Search Courses" << endl;
    cout << "6.  Return to Main Menu" << endl;
    cout << string(60, '=') << endl;
    cout << "Enter your choice (1-6): ";
}

void display_student_menu() {
    cout << "\n" << string(60, '=') << endl;
    cout << "                STUDENT MENU" << endl;
    cout << string(60, '=') << endl;
    cout << "1.  Enroll in Course" << endl;
    cout << "2.  Drop Course" << endl;
    cout << "3.  View My Schedule" << endl;
    cout << "4.  View My Grades" << endl;
    cout << "5.  Search Courses" << endl;
    cout << "6.  Return to Main Menu" << endl;
    cout << string(60, '=') << endl;
    cout << "Enter your choice (1-6): ";
}

int main() {
    CourseManagementSystem cms;
    int choice;
    bool running = true;
    
    cout << "\n" << string(80, '=') << endl;
    cout << "    WELCOME TO COMPLETE DSA COURSE MANAGEMENT SYSTEM" << endl;
    cout << "      Featuring 85+ Data Structures & Algorithms" << endl;
    cout << string(80, '=') << endl;
    
    // Auto-login as admin for demo
    cms.login("admin", "admin123");
    
    while (running) {
        if (!cms.is_logged_in()) {
            display_main_menu();
            cin >> choice;
            
            switch (choice) {
                case 1: {
                    string username, password;
                    cout << "Enter username: ";
                    cin >> username;
                    cout << "Enter password: ";
                    cin >> password;
                    cms.login(username, password);
                    break;
                }
                case 2:
                    cms.display_all_students();
                    break;
                case 3:
                    cms.display_all_courses();
                    break;
                case 4:
                    cms.display_all_sections();
                    break;
                case 5: {
                    string query;
                    cout << "Enter search query: ";
                    cin.ignore();
                    getline(cin, query);
                    auto results = cms.search_courses_by_title(query);
                    cout << "Found " << results.size() << " courses:" << endl;
                    for (const auto& course : results) {
                        cout << "  - " << course << endl;
                    }
                    break;
                }
                case 6: {
                    int student_id;
                    cout << "Enter student ID: ";
                    cin >> student_id;
                    cms.display_student_schedule(student_id);
                    break;
                }
                case 7: {
                    int student_id;
                    cout << "Enter student ID: ";
                    cin >> student_id;
                    cms.display_student_details(student_id);
                    break;
                }
                case 8:
                    cms.demonstrate_all_dsa();
                    break;
                case 9:
                    if (cms.is_admin()) {
                        int admin_choice;
                        do {
                            display_admin_menu();
                            cin >> admin_choice;
                            
                            switch (admin_choice) {
                                case 1: {
                                    int role;
                                    string username, password, name, email;
                                    cout << "Enter role (0=Admin, 1=Professor, 2=Student, 3=Registrar): ";
                                    cin >> role;
                                    cout << "Enter username: ";
                                    cin >> username;
                                    cout << "Enter password: ";
                                    cin >> password;
                                    cout << "Enter name: ";
                                    cin.ignore();
                                    getline(cin, name);
                                    cout << "Enter email: ";
                                    cin >> email;
                                    cms.add_user(static_cast<UserRole>(role), username, password, name, email);
                                    break;
                                }
                                case 2: {
                                    string name, email;
                                    int year, advisor_id;
                                    cout << "Enter student name: ";
                                    cin.ignore();
                                    getline(cin, name);
                                    cout << "Enter email: ";
                                    cin >> email;
                                    cout << "Enter year (0=Freshman, 1=Sophomore, 2=Junior, 3=Senior): ";
                                    cin >> year;
                                    cout << "Enter advisor ID (-1 for none): ";
                                    cin >> advisor_id;
                                    cms.add_student(name, email, static_cast<Year>(year), advisor_id);
                                    break;
                                }
                                case 3: {
                                    string name;
                                    int dept;
                                    vector<string> interests;
                                    cout << "Enter instructor name: ";
                                    cin.ignore();
                                    getline(cin, name);
                                    cout << "Enter department (0=CS, 1=Math, 2=Physics, 3=Engineering, 4=Business, 5=Biology, 6=Chemistry): ";
                                    cin >> dept;
                                    cms.add_instructor(name, static_cast<Department>(dept));
                                    break;
                                }
                                case 4: {
                                    string code, title, description;
                                    int credits, capacity, dept_id;
                                    vector<string> prerequisites;
                                    cout << "Enter course code: ";
                                    cin >> code;
                                    cout << "Enter title: ";
                                    cin.ignore();
                                    getline(cin, title);
                                    cout << "Enter description: ";
                                    getline(cin, description);
                                    cout << "Enter credits: ";
                                    cin >> credits;
                                    cout << "Enter capacity: ";
                                    cin >> capacity;
                                    cout << "Enter department ID: ";
                                    cin >> dept_id;
                                    cout << "Enter number of prerequisites: ";
                                    int num_prereqs;
                                    cin >> num_prereqs;
                                    for (int i = 0; i < num_prereqs; i++) {
                                        string prereq;
                                        cout << "Prerequisite " << i+1 << ": ";
                                        cin >> prereq;
                                        prerequisites.push_back(prereq);
                                    }
                                    cms.add_course(code, title, description, credits, capacity, prerequisites, dept_id);
                                    break;
                                }
                                case 5: {
                                    string course_code, room;
                                    int section_id, instructor_id, capacity;
                                    vector<pair<int, int>> schedule;
                                    cout << "Enter course code: ";
                                    cin >> course_code;
                                    cout << "Enter section ID: ";
                                    cin >> section_id;
                                    cout << "Enter instructor ID: ";
                                    cin >> instructor_id;
                                    cout << "Enter capacity: ";
                                    cin >> capacity;
                                    cout << "Enter room: ";
                                    cin >> room;
                                    cout << "Enter number of time slots: ";
                                    int num_slots;
                                    cin >> num_slots;
                                    for (int i = 0; i < num_slots; i++) {
                                        int day, hour;
                                        cout << "Slot " << i+1 << " - Day (0-6): ";
                                        cin >> day;
                                        cout << "Slot " << i+1 << " - Hour (0-23): ";
                                        cin >> hour;
                                        schedule.emplace_back(day, hour);
                                    }
                                    cms.add_section(course_code, section_id, instructor_id, schedule, capacity, room);
                                    break;
                                }
                                case 6:
                                    cms.display_all_users();
                                    break;
                                case 7:
                                    cms.generate_report();
                                    break;
                                case 8: {
                                    string filename;
                                    cout << "Enter backup filename: ";
                                    cin >> filename;
                                    cms.backup_data(filename);
                                    break;
                                }
                                case 9: {
                                    string filename;
                                    cout << "Enter backup filename to restore: ";
                                    cin >> filename;
                                    cms.restore_data(filename);
                                    break;
                                }
                                case 10:
                                    cms.load_sample_data();
                                    break;
                                case 11:
                                    cms.clear_system();
                                    break;
                                case 12:
                                    cms.undo_last_operation();
                                    break;
                                case 13:
                                    cout << "Returning to main menu..." << endl;
                                    break;
                                default:
                                    cout << "Invalid choice!" << endl;
                            }
                        } while (admin_choice != 13);
                    } else {
                        cout << "Access denied! Admin privileges required." << endl;
                    }
                    break;
                case 10:
                    if (cms.is_professor()) {
                        int prof_choice;
                        do {
                            display_professor_menu();
                            cin >> prof_choice;
                            
                            switch (prof_choice) {
                                case 1: {
                                    string code, title, description;
                                    int credits, capacity, dept_id;
                                    vector<string> prerequisites;
                                    cout << "Enter course code: ";
                                    cin >> code;
                                    cout << "Enter title: ";
                                    cin.ignore();
                                    getline(cin, title);
                                    cout << "Enter description: ";
                                    getline(cin, description);
                                    cout << "Enter credits: ";
                                    cin >> credits;
                                    cout << "Enter capacity: ";
                                    cin >> capacity;
                                    cout << "Enter department ID: ";
                                    cin >> dept_id;
                                    cms.add_course(code, title, description, credits, capacity, prerequisites, dept_id);
                                    break;
                                }
                                case 2: {
                                    string course_code, room;
                                    int section_id, instructor_id, capacity;
                                    vector<pair<int, int>> schedule;
                                    cout << "Enter course code: ";
                                    cin >> course_code;
                                    cout << "Enter section ID: ";
                                    cin >> section_id;
                                    cout << "Enter instructor ID: ";
                                    cin >> instructor_id;
                                    cout << "Enter capacity: ";
                                    cin >> capacity;
                                    cout << "Enter room: ";
                                    cin >> room;
                                    cout << "Enter number of time slots: ";
                                    int num_slots;
                                    cin >> num_slots;
                                    for (int i = 0; i < num_slots; i++) {
                                        int day, hour;
                                        cout << "Slot " << i+1 << " - Day (0-6): ";
                                        cin >> day;
                                        cout << "Slot " << i+1 << " - Hour (0-23): ";
                                        cin >> hour;
                                        schedule.emplace_back(day, hour);
                                    }
                                    cms.add_section(course_code, section_id, instructor_id, schedule, capacity, room);
                                    break;
                                }
                                case 3: {
                                    int student_id;
                                    string section_key;
                                    char grade;
                                    cout << "Enter student ID: ";
                                    cin >> student_id;
                                    cout << "Enter section key: ";
                                    cin >> section_key;
                                    cout << "Enter grade (A-F): ";
                                    cin >> grade;
                                    cms.assign_grade(student_id, section_key, grade);
                                    break;
                                }
                                case 4: {
                                    // View section enrollment
                                    string section_key;
                                    cout << "Enter section key: ";
                                    cin >> section_key;
                                    // Implementation needed
                                    break;
                                }
                                case 5: {
                                    string query;
                                    cout << "Enter search query: ";
                                    cin.ignore();
                                    getline(cin, query);
                                    auto results = cms.search_courses_by_title(query);
                                    cout << "Found " << results.size() << " courses:" << endl;
                                    for (const auto& course : results) {
                                        cout << "  - " << course << endl;
                                    }
                                    break;
                                }
                                case 6:
                                    cout << "Returning to main menu..." << endl;
                                    break;
                                default:
                                    cout << "Invalid choice!" << endl;
                            }
                        } while (prof_choice != 6);
                    } else {
                        cout << "Access denied! Professor privileges required." << endl;
                    }
                    break;
                case 11:
                    if (cms.is_logged_in()) {
                        int student_choice;
                        do {
                            display_student_menu();
                            cin >> student_choice;
                            
                            switch (student_choice) {
                                case 1: {
                                    int student_id;
                                    string section_key;
                                    cout << "Enter your student ID: ";
                                    cin >> student_id;
                                    cout << "Enter section key to enroll: ";
                                    cin >> section_key;
                                    cms.enroll_student(student_id, section_key);
                                    break;
                                }
                                case 2: {
                                    int student_id;
                                    string section_key;
                                    cout << "Enter your student ID: ";
                                    cin >> student_id;
                                    cout << "Enter section key to drop: ";
                                    cin >> section_key;
                                    cms.drop_course(student_id, section_key);
                                    break;
                                }
                                case 3: {
                                    int student_id;
                                    cout << "Enter your student ID: ";
                                    cin >> student_id;
                                    cms.display_student_schedule(student_id);
                                    break;
                                }
                                case 4: {
                                    int student_id;
                                    cout << "Enter your student ID: ";
                                    cin >> student_id;
                                    cms.display_student_details(student_id);
                                    break;
                                }
                                case 5: {
                                    string query;
                                    cout << "Enter search query: ";
                                    cin.ignore();
                                    getline(cin, query);
                                    auto results = cms.search_courses_by_title(query);
                                    cout << "Found " << results.size() << " courses:" << endl;
                                    for (const auto& course : results) {
                                        cout << "  - " << course << endl;
                                    }
                                    break;
                                }
                                case 6:
                                    cout << "Returning to main menu..." << endl;
                                    break;
                                default:
                                    cout << "Invalid choice!" << endl;
                            }
                        } while (student_choice != 6);
                    } else {
                        cout << "Please login first!" << endl;
                    }
                    break;
                case 12:
                    cms.logout();
                    break;
                case 13:
                    running = false;
                    cout << "Thank you for using Course Management System!" << endl;
                    break;
                default:
                    cout << "Invalid choice! Please try again." << endl;
            }
        } else {
            // User is logged in
            display_main_menu();
            cin >> choice;
            
            switch (choice) {
                case 1:
                    cout << "You are already logged in!" << endl;
                    break;
                case 2:
                    cms.display_all_students();
                    break;
                case 3:
                    cms.display_all_courses();
                    break;
                case 4:
                    cms.display_all_sections();
                    break;
                case 5: {
                    string query;
                    cout << "Enter search query: ";
                    cin.ignore();
                    getline(cin, query);
                    auto results = cms.search_courses_by_title(query);
                    cout << "Found " << results.size() << " courses:" << endl;
                    for (const auto& course : results) {
                        cout << "  - " << course << endl;
                    }
                    break;
                }
                case 6: {
                    int student_id;
                    cout << "Enter student ID: ";
                    cin >> student_id;
                    cms.display_student_schedule(student_id);
                    break;
                }
                case 7: {
                    int student_id;
                    cout << "Enter student ID: ";
                    cin >> student_id;
                    cms.display_student_details(student_id);
                    break;
                }
                case 8:
                    cms.demonstrate_all_dsa();
                    break;
                case 9:
                    if (cms.is_admin()) {
                        int admin_choice;
                        do {
                            display_admin_menu();
                            cin >> admin_choice;
                            
                            switch (admin_choice) {
                                case 1: {
                                    int role;
                                    string username, password, name, email;
                                    cout << "Enter role (0=Admin, 1=Professor, 2=Student, 3=Registrar): ";
                                    cin >> role;
                                    cout << "Enter username: ";
                                    cin >> username;
                                    cout << "Enter password: ";
                                    cin >> password;
                                    cout << "Enter name: ";
                                    cin.ignore();
                                    getline(cin, name);
                                    cout << "Enter email: ";
                                    cin >> email;
                                    cms.add_user(static_cast<UserRole>(role), username, password, name, email);
                                    break;
                                }
                                case 2: {
                                    string name, email;
                                    int year, advisor_id;
                                    cout << "Enter student name: ";
                                    cin.ignore();
                                    getline(cin, name);
                                    cout << "Enter email: ";
                                    cin >> email;
                                    cout << "Enter year (0=Freshman, 1=Sophomore, 2=Junior, 3=Senior): ";
                                    cin >> year;
                                    cout << "Enter advisor ID (-1 for none): ";
                                    cin >> advisor_id;
                                    cms.add_student(name, email, static_cast<Year>(year), advisor_id);
                                    break;
                                }
                                case 3: {
                                    string name;
                                    int dept;
                                    vector<string> interests;
                                    cout << "Enter instructor name: ";
                                    cin.ignore();
                                    getline(cin, name);
                                    cout << "Enter department (0=CS, 1=Math, 2=Physics, 3=Engineering, 4=Business, 5=Biology, 6=Chemistry): ";
                                    cin >> dept;
                                    cms.add_instructor(name, static_cast<Department>(dept));
                                    break;
                                }
                                case 4: {
                                    string code, title, description;
                                    int credits, capacity, dept_id;
                                    vector<string> prerequisites;
                                    cout << "Enter course code: ";
                                    cin >> code;
                                    cout << "Enter title: ";
                                    cin.ignore();
                                    getline(cin, title);
                                    cout << "Enter description: ";
                                    getline(cin, description);
                                    cout << "Enter credits: ";
                                    cin >> credits;
                                    cout << "Enter capacity: ";
                                    cin >> capacity;
                                    cout << "Enter department ID: ";
                                    cin >> dept_id;
                                    cout << "Enter number of prerequisites: ";
                                    int num_prereqs;
                                    cin >> num_prereqs;
                                    for (int i = 0; i < num_prereqs; i++) {
                                        string prereq;
                                        cout << "Prerequisite " << i+1 << ": ";
                                        cin >> prereq;
                                        prerequisites.push_back(prereq);
                                    }
                                    cms.add_course(code, title, description, credits, capacity, prerequisites, dept_id);
                                    break;
                                }
                                case 5: {
                                    string course_code, room;
                                    int section_id, instructor_id, capacity;
                                    vector<pair<int, int>> schedule;
                                    cout << "Enter course code: ";
                                    cin >> course_code;
                                    cout << "Enter section ID: ";
                                    cin >> section_id;
                                    cout << "Enter instructor ID: ";
                                    cin >> instructor_id;
                                    cout << "Enter capacity: ";
                                    cin >> capacity;
                                    cout << "Enter room: ";
                                    cin >> room;
                                    cout << "Enter number of time slots: ";
                                    int num_slots;
                                    cin >> num_slots;
                                    for (int i = 0; i < num_slots; i++) {
                                        int day, hour;
                                        cout << "Slot " << i+1 << " - Day (0-6): ";
                                        cin >> day;
                                        cout << "Slot " << i+1 << " - Hour (0-23): ";
                                        cin >> hour;
                                        schedule.emplace_back(day, hour);
                                    }
                                    cms.add_section(course_code, section_id, instructor_id, schedule, capacity, room);
                                    break;
                                }
                                case 6:
                                    cms.display_all_users();
                                    break;
                                case 7:
                                    cms.generate_report();
                                    break;
                                case 8: {
                                    string filename;
                                    cout << "Enter backup filename: ";
                                    cin >> filename;
                                    cms.backup_data(filename);
                                    break;
                                }
                                case 9: {
                                    string filename;
                                    cout << "Enter backup filename to restore: ";
                                    cin >> filename;
                                    cms.restore_data(filename);
                                    break;
                                }
                                case 10:
                                    cms.load_sample_data();
                                    break;
                                case 11:
                                    cms.clear_system();
                                    break;
                                case 12:
                                    cms.undo_last_operation();
                                    break;
                                case 13:
                                    cout << "Returning to main menu..." << endl;
                                    break;
                                default:
                                    cout << "Invalid choice!" << endl;
                            }
                        } while (admin_choice != 13);
                    } else {
                        cout << "Access denied! Admin privileges required." << endl;
                    }
                    break;
                case 10:
                    if (cms.is_professor()) {
                        int prof_choice;
                        do {
                            display_professor_menu();
                            cin >> prof_choice;
                            
                            switch (prof_choice) {
                                case 1: {
                                    string code, title, description;
                                    int credits, capacity, dept_id;
                                    vector<string> prerequisites;
                                    cout << "Enter course code: ";
                                    cin >> code;
                                    cout << "Enter title: ";
                                    cin.ignore();
                                    getline(cin, title);
                                    cout << "Enter description: ";
                                    getline(cin, description);
                                    cout << "Enter credits: ";
                                    cin >> credits;
                                    cout << "Enter capacity: ";
                                    cin >> capacity;
                                    cout << "Enter department ID: ";
                                    cin >> dept_id;
                                    cms.add_course(code, title, description, credits, capacity, prerequisites, dept_id);
                                    break;
                                }
                                case 2: {
                                    string course_code, room;
                                    int section_id, instructor_id, capacity;
                                    vector<pair<int, int>> schedule;
                                    cout << "Enter course code: ";
                                    cin >> course_code;
                                    cout << "Enter section ID: ";
                                    cin >> section_id;
                                    cout << "Enter instructor ID: ";
                                    cin >> instructor_id;
                                    cout << "Enter capacity: ";
                                    cin >> capacity;
                                    cout << "Enter room: ";
                                    cin >> room;
                                    cout << "Enter number of time slots: ";
                                    int num_slots;
                                    cin >> num_slots;
                                    for (int i = 0; i < num_slots; i++) {
                                        int day, hour;
                                        cout << "Slot " << i+1 << " - Day (0-6): ";
                                        cin >> day;
                                        cout << "Slot " << i+1 << " - Hour (0-23): ";
                                        cin >> hour;
                                        schedule.emplace_back(day, hour);
                                    }
                                    cms.add_section(course_code, section_id, instructor_id, schedule, capacity, room);
                                    break;
                                }
                                case 3: {
                                    int student_id;
                                    string section_key;
                                    char grade;
                                    cout << "Enter student ID: ";
                                    cin >> student_id;
                                    cout << "Enter section key: ";
                                    cin >> section_key;
                                    cout << "Enter grade (A-F): ";
                                    cin >> grade;
                                    cms.assign_grade(student_id, section_key, grade);
                                    break;
                                }
                                case 4: {
                                    // View section enrollment
                                    string section_key;
                                    cout << "Enter section key: ";
                                    cin >> section_key;
                                    // Implementation needed
                                    break;
                                }
                                case 5: {
                                    string query;
                                    cout << "Enter search query: ";
                                    cin.ignore();
                                    getline(cin, query);
                                    auto results = cms.search_courses_by_title(query);
                                    cout << "Found " << results.size() << " courses:" << endl;
                                    for (const auto& course : results) {
                                        cout << "  - " << course << endl;
                                    }
                                    break;
                                }
                                case 6:
                                    cout << "Returning to main menu..." << endl;
                                    break;
                                default:
                                    cout << "Invalid choice!" << endl;
                            }
                        } while (prof_choice != 6);
                    } else {
                        cout << "Access denied! Professor privileges required." << endl;
                    }
                    break;
                case 11:
                    if (cms.is_logged_in()) {
                        int student_choice;
                        do {
                            display_student_menu();
                            cin >> student_choice;
                            
                            switch (student_choice) {
                                case 1: {
                                    int student_id = cms.get_current_user_id();
                                    string section_key;
                                    cout << "Enter section key to enroll: ";
                                    cin >> section_key;
                                    cms.enroll_student(student_id, section_key);
                                    break;
                                }
                                case 2: {
                                    int student_id = cms.get_current_user_id();
                                    string section_key;
                                    cout << "Enter section key to drop: ";
                                    cin >> section_key;
                                    cms.drop_course(student_id, section_key);
                                    break;
                                }
                                case 3: {
                                    int student_id = cms.get_current_user_id();
                                    cms.display_student_schedule(student_id);
                                    break;
                                }
                                case 4: {
                                    int student_id = cms.get_current_user_id();
                                    cms.display_student_details(student_id);
                                    break;
                                }
                                case 5: {
                                    string query;
                                    cout << "Enter search query: ";
                                    cin.ignore();
                                    getline(cin, query);
                                    auto results = cms.search_courses_by_title(query);
                                    cout << "Found " << results.size() << " courses:" << endl;
                                    for (const auto& course : results) {
                                        cout << "  - " << course << endl;
                                    }
                                    break;
                                }
                                case 6:
                                    cout << "Returning to main menu..." << endl;
                                    break;
                                default:
                                    cout << "Invalid choice!" << endl;
                            }
                        } while (student_choice != 6);
                    } else {
                        cout << "Please login first!" << endl;
                    }
                    break;
                case 12:
                    cms.logout();
                    break;
                case 13:
                    running = false;
                    cout << "Thank you for using Course Management System!" << endl;
                    break;
                default:
                    cout << "Invalid choice! Please try again." << endl;
            }
        }
    }
    
    return 0;
}