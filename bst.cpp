#include <iostream>
#include <sstream>
using namespace std;

struct Nod {
    int key;
    Nod *stanga, *dreapta, *parent;
    Nod(int k) : key(k), stanga(nullptr), dreapta(nullptr), parent(nullptr) {}
};

struct BST {
    Nod *root;

    BST() : root(nullptr) {}

    ~BST() { deleteTree(root); }

    void deleteTree(Nod *n) {
        if (n == nullptr) return;
        deleteTree(n->stanga);
        deleteTree(n->dreapta);
        delete n;
    }

    Nod *search(Nod *n, int k) {
        if (n == nullptr || n->key == k) return n;
        return search(k < n->key ? n->stanga : n->dreapta, k);
    }

    Nod *minimum(Nod *n) {
        while (n->stanga != nullptr) n = n->stanga;
        return n;
    }

    Nod *maximum(Nod *n) {
        while (n->dreapta != nullptr) n = n->dreapta;
        return n;
    }

    void insert(int k) {
        Nod *y = nullptr, *x = root, *z = new Nod(k);
        while (x != nullptr) { y = x; x = k < x->key ? x->stanga : x->dreapta; }
        z->parent = y;
        if (y == nullptr) root = z;
        else if (k < y->key) y->stanga = z;
        else y->dreapta = z;
    }

    void transplant(Nod *u, Nod *v) {
        if (u->parent == nullptr) root = v;
        else if (u == u->parent->stanga) u->parent->stanga = v;
        else u->parent->dreapta = v;
        if (v != nullptr) v->parent = u->parent;
    }

    void del(Nod *z) {
        if (z->stanga == nullptr) transplant(z, z->dreapta);
        else if (z->dreapta == nullptr) transplant(z, z->stanga);
        else {
            Nod *y = minimum(z->dreapta);
            if (y->parent != z) {
                transplant(y, y->dreapta);
                y->dreapta = z->dreapta;
                y->dreapta->parent = y;
            }
            transplant(z, y);
            y->stanga = z->stanga;
            y->stanga->parent = y;
        }
        delete z;
    }
};

void showMenu() {
    cout << " 1. Add nodes" << endl
         << " 2. Delete node" << endl
         << " 3. Search for a value" << endl
         << " 4. Minimum" << endl
         << " 5. Maximum" << endl
         << " 6. Exit" << endl
         << "Enter your choice (1-6): ";
}

int getOption() {
    int opt = 0;
    while (true) {
        showMenu();
        if (!(cin >> opt)) {
            cout << "Unknown option. Try again." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        } else if (opt < 1 || opt > 6) {
            cout << "Unknown option. Try again." << endl;
        } else {
            cin.ignore(10000, '\n');
            break;
        }
    }
    return opt;
}

int main() {
    BST *tree = new BST();
    while (true) {
        int opt = getOption();
        if (opt == 1) {
            cout << "Type in the keys of the nodes: ";
            string line;
            if (getline(cin, line)) {
                istringstream iss(line);
                int k;
                while (iss >> k) tree->insert(k);
            }
        } else if (opt == 2) {
            cout << "Type in the key of the node: ";
            int k; cin >> k; cin.ignore(10000, '\n');
            Nod *n = tree->search(tree->root, k);
            if (n != nullptr) tree->del(n);
            else cout << "BST: Node not found." << endl;
        } else if (opt == 3) {
            cout << "Type in the key to search: ";
            int k; cin >> k; cin.ignore(10000, '\n');
            Nod *n = tree->search(tree->root, k);
            if (n != nullptr) cout << "BST: Found: " << n->key << endl;
            else cout << "BST: Node not found." << endl;
        } else if (opt == 4) {
            if (tree->root == nullptr) cout << "BST: Tree is empty." << endl;
            else cout << "BST: Minimum is: " << tree->minimum(tree->root)->key << endl;
        } else if (opt == 5) {
            if (tree->root == nullptr) cout << "BST: Tree is empty." << endl;
            else cout << "BST: Maximum is: " << tree->maximum(tree->root)->key << endl;
        } else if (opt == 6) {
            delete tree;
            cout << "Bye!" << endl;
            return 0;
        }
    }
}
