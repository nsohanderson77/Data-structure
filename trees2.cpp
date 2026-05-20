#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* lchild;
    TreeNode* rchild;
    TreeNode(int x) : val(x), lchild(nullptr), rchild(nullptr) {}
};

void inorderWalk(TreeNode* curr) {
    if (!curr) return;
    inorderWalk(curr->lchild);
    cout << curr->val << " ";
    inorderWalk(curr->rchild);
}

void preorderWalk(TreeNode* curr) {
    if (!curr) return;
    cout << curr->val << " ";
    preorderWalk(curr->lchild);
    preorderWalk(curr->rchild);
}

void postorderWalk(TreeNode* curr) {
    if (!curr) return;
    postorderWalk(curr->lchild);
    postorderWalk(curr->rchild);
    cout << curr->val << " ";
}

TreeNode* addNode(TreeNode* root, int num) {
    if (!root) return new TreeNode(num);
    if (num < root->val)
        root->lchild = addNode(root->lchild, num);
    else if (num > root->val)
        root->rchild = addNode(root->rchild, num);
    return root;
}

bool findKey(TreeNode* root, int target) {
    if (!root) return false;
    if (root->val == target) return true;
    if (target < root->val) return findKey(root->lchild, target);
    return findKey(root->rchild, target);
}

int getMax(TreeNode* root) {
    if (!root) return -1;
    while (root->rchild) root = root->rchild;
    return root->val;
}

int getMin(TreeNode* root) {
    if (!root) return -1;
    while (root->lchild) root = root->lchild;
    return root->val;
}

TreeNode* removeNode(TreeNode* root, int target) {
    if (!root) return nullptr;
    if (target < root->val) {
        root->lchild = removeNode(root->lchild, target);
    } else if (target > root->val) {
        root->rchild = removeNode(root->rchild, target);
    } else {
        if (!root->lchild) {
            TreeNode* successor = root->rchild;
            delete root;
            return successor;
        } else if (!root->rchild) {
            TreeNode* successor = root->lchild;
            delete root;
            return successor;
        }
        int replacement = getMin(root->rchild);
        root->val = replacement;
        root->rchild = removeNode(root->rchild, replacement);
    }
    return root;
}


struct BHeapNode {
    int key;
    int deg;
    BHeapNode* par;
    BHeapNode* firstChild;
    BHeapNode* nextSibling;
    BHeapNode(int k) : key(k), deg(0), par(nullptr), firstChild(nullptr), nextSibling(nullptr) {}
};

BHeapNode* joinTrees(BHeapNode* p, BHeapNode* q) {
    if (p->key > q->key) swap(p, q);
    q->par = p;
    q->nextSibling = p->firstChild;
    p->firstChild = q;
    p->deg++;
    return p;
}

vector<BHeapNode*> combineHeaps(vector<BHeapNode*>& ha, vector<BHeapNode*>& hb) {
    vector<BHeapNode*> combined;
    int a = 0, b = 0;
    while (a < (int)ha.size() && b < (int)hb.size()) {
        if (ha[a]->deg <= hb[b]->deg)
            combined.push_back(ha[a++]);
        else
            combined.push_back(hb[b++]);
    }
    while (a < (int)ha.size()) combined.push_back(ha[a++]);
    while (b < (int)hb.size()) combined.push_back(hb[b++]);

    vector<BHeapNode*> output;
    BHeapNode* overflow = nullptr;

    for (int idx = 0; idx < (int)combined.size(); idx++) {
        BHeapNode* cur = combined[idx];
        if (!overflow) {
            if (!output.empty() && output.back()->deg == cur->deg) {
                overflow = joinTrees(output.back(), cur);
                output.pop_back();
            } else {
                output.push_back(cur);
            }
        } else {
            if (overflow->deg == cur->deg) {
                output.push_back(overflow);
                overflow = nullptr;
                output.push_back(cur);
            } else {
                overflow = joinTrees(overflow, cur);
            }
        }
    }
    if (overflow) output.push_back(overflow);
    return output;
}

void showHeap(vector<BHeapNode*>& heap) {
    cout << "Binomial Heap roots (key, degree): ";
    for (auto nd : heap)
        cout << "(" << nd->key << ", d=" << nd->deg << ") ";
    cout << endl;
}

int main() {
    TreeNode* bst = nullptr;
    int nums[] = {50, 30, 70, 20, 40, 60, 80};
    for (int n : nums) bst = addNode(bst, n);

    cout << "=== Binary Search Tree ===" << endl;

    cout << "Inorder:   "; inorderWalk(bst);   cout << endl;
    cout << "Preorder:  "; preorderWalk(bst);  cout << endl;
    cout << "Postorder: "; postorderWalk(bst); cout << endl;

    cout << "Min key: " << getMin(bst) << endl;
    cout << "Max key: " << getMax(bst) << endl;

    int target = 40;
    cout << "Search " << target << ": " << (findKey(bst, target) ? "Found" : "Not Found") << endl;

    cout << "Delete 30, then inorder: ";
    bst = removeNode(bst, 30);
    inorderWalk(bst);
    cout << endl;

    cout << "\n=== Binomial Heap Merge ===" << endl;

    BHeapNode* t1 = new BHeapNode(10);
    BHeapNode* t2 = new BHeapNode(20);
    BHeapNode* t3 = new BHeapNode(25);
    BHeapNode* t4 = new BHeapNode(30);
    BHeapNode* t5 = new BHeapNode(40);

    vector<BHeapNode*> heapA = {t1, joinTrees(t2, t3)};
    vector<BHeapNode*> heapB = {t4, t5};

    cout << "Heap A: "; showHeap(heapA);
    cout << "Heap B: "; showHeap(heapB);

    vector<BHeapNode*> merged = combineHeaps(heapA, heapB);
    cout << "Merged: "; showHeap(merged);

    return 0;
}
