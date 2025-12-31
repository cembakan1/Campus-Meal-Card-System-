/*3.1 Hangi Ağaç Yapısı Seçilmeli?

Bazı İpuçları:
*Hot Users: Öğrencilerin %20'si işlemlerin çoğunu yapıyor.Yani belirli verilere tekrar tekrar erişiliyor.
*Increasing IDs:ADD işlemleri bazen sıralı geliyor (Örneğin:1001,1002,1003 etc.).

Splay Tree: Son erişilen elemanı "Splay" işlemi ile köke taşır.
Avantaj 1:"Hot User"lara erişim çok hızlıdır (neredeyse O(1) ).
Avantaj 2:Sıralı ekleme yapılsa bile splay işlemi ağacı dengeli hale getirme eğilimindedir.

Sonuç olarak bu senaryoda Splay Tree en uygun seçimdir.
*/


/*
3.2 Tasarım Soruları

1.Hangi yapıda saklanacak?
Splay Tree Node.Node yapısında şunlar olmalı:ID(key),Balance,AccessCount(FREQ için),Left,Right.
2.RANGE a b için ne lazım?
Ekstra bir bilgi saklamaya gerek yok. Standart bir "In-Order Traversal" veya aralık sorgusu ile ID => a ve ID =< b olanları gezerek balanceları toplayabiliriz.
3.Hangi ağaç "hot users" için avantajlı?
Splay Tree. Sık kullanılan kayıtları ağacın tepesinde tutar.
4.Sıralı ID eklemek Unbalanced BST'yi nasıl etkiler?
"Right-skewed" (sağa yatık) bir yapı oluşturur. Ağaç bir bağlı listeye (Linked List) dönüşür ve arama süresi en kötü duruma O(N) düşer :(.
*/


#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int id;
    double balance;
    int accessCount;
    Node* left, * right;

    Node(int _id) : id(_id), balance(0.0), accessCount(0), left(nullptr), right(nullptr) {}
};

class MealCardSystem {
private:
    Node* root;
    Node* rightRotate(Node* x) {
        Node* y = x->left;
        x->left = y->right;
        y->right = x;
        return y;
    }
    Node* leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        return y;
    }

    Node* splay(Node* root, int id) {
        if (!root || root->id == id) return root;

        if (id < root->id) {
            if (!root->left) return root;
            if (id < root->left->id) {
                root->left->left = splay(root->left->left, id);
                root = rightRotate(root);
            }
            else if (id > root->left->id) {
                root->left->right = splay(root->left->right, id);
                if (root->left->right)
                    root->left = leftRotate(root->left);
            }

            if (root->left) return rightRotate(root);
            else return root;
        }
        else {
            if (!root->right) return root;
            if (id > root->right->id) {
                root->right->right = splay(root->right->right, id);
                root = leftRotate(root);
            }
            else if (id < root->right->id) {
                root->right->left = splay(root->right->left, id);
                if (root->right->left)
                    root->right = rightRotate(root->right);
            }

            if (root->right) return leftRotate(root);
            else return root;
        }
    }
    void rangeHelper(Node* node, int a, int b, double& sum) {
        if (!node) return;
        if (node->id >= a && node->id <= b) {
            sum += node->balance;
            rangeHelper(node->left, a, b, sum);
            rangeHelper(node->right, a, b, sum);
        }
        else if (node->id < a) {
            rangeHelper(node->right, a, b, sum);
        }
        else if (node->id > b) {
            rangeHelper(node->left, a, b, sum);
        }
    }

    void destroyTree(Node* node) {
        if (node) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

public:
    MealCardSystem() : root(nullptr) {}
    ~MealCardSystem() { destroyTree(root); }

    void add(int id) {
        root = splay(root, id);

        if (root && root->id == id) {
            root->accessCount++;
            return;
        }

        Node* newNode = new Node(id);
        newNode->accessCount = 1;

        if (!root) {
            root = newNode;
            return;
        }

        if (id < root->id) {
            newNode->right = root;
            newNode->left = root->left;
            root->left = nullptr;
        }
        else {
            newNode->left = root;
            newNode->right = root->right;
            root->right = nullptr;
        }
        root = newNode;
        cout << "Added ID: " << id << endl;
    }

    void del(int id) {
        if (!root) return;

        root = splay(root, id);

        if (id != root->id) return;

        Node* temp = root;
        if (!root->left) {
            root = root->right;
        }
        else {
            root = splay(root->left, id);
            root->right = temp->right;
        }
        delete temp;
        cout << "Deleted ID: " << id << endl;
    }

    void top(int id, double amount) {
        if (!root) return;
        root = splay(root, id);
        if (root->id == id) {
            root->balance += amount;
            root->accessCount++;
            cout << "Top-up ID: " << id << " New Balance: " << root->balance << endl;
        }
    }

    void pay(int id, double amount) {
        if (!root) return;
        root = splay(root, id);
        if (root->id == id) {
            root->accessCount++;
            if (root->balance >= amount) {
                root->balance -= amount;
                cout << "Pay ID: " << id << " Success. Remaining: " << root->balance << endl;
            }
            else {
                cout << "Pay ID: " << id << " Failed (Insufficient funds)." << endl;
            }
        }
    }

    void bal(int id) {
        if (!root) {
            cout << "-1 (Not Found)" << endl;
            return;
        }
        root = splay(root, id);
        if (root->id == id) {
            root->accessCount++;
            cout << "Balance ID: " << id << " is " << root->balance << endl;
        }
        else {
            cout << "-1 (Not Found)" << endl;
        }
    }

    void range(int a, int b) {
        double total = 0;
        rangeHelper(root, a, b, total);
        cout << "Range Sum [" << a << ", " << b << "]: " << total << endl;
    }

    void freq(int id) {
        if (!root) {
            cout << "Freq ID: " << id << " is 0" << endl;
            return;
        }
        root = splay(root, id);
        if (root->id == id) {
            cout << "Freq ID: " << id << " is " << root->accessCount << endl;
            root->accessCount++;
        }
        else {
            cout << "Freq ID: "<< id <<" is 0" << endl;
        }
    }
};

int main() {
    MealCardSystem sys;

    cout << "   Meal Card System(Using Splay Tree)\n";

    sys.add(1001);
    sys.add(1002);
    sys.add(1003);

    sys.top(1001, 50.0);
    sys.top(1002, 100.0);
    sys.pay(1001, 20.0);
    sys.bal(1001);
    sys.range(1000, 1005);
    sys.freq(1001);
    sys.del(1002);
    sys.bal(1002);

    return 0;
}