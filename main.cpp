#include <bits/stdc++.h>
using namespace std;

// Used in the linked list of friends in the User struct.
// We cannot make a linked list with each node storing data of type "User" as we have to define one struct before another.
// If we used the  "User" struct in the friendNode, then each user would have a linked list of users, causing some infinite loop :)
struct friendNode {
    int id;
    friendNode* next;
    friendNode(int i) : id(i), next(nullptr) {}
};

struct User {
    int id;
    string name;
    friendNode* dummyFriend;
    friendNode* tail;
    int friendCount;

    User(int i, string n) : id(i), name(n), friendCount(0) {
        // This helps us stay away from the edge case of adding a node when there's no head node in the linked list.
        dummyFriend = new friendNode(-1); 
        tail = dummyFriend;
    }

    // We don't want shallow copies of the friend linked lists, so we have to create the copy constructor.
    // This is mainly called in the main program when we are initialising our hash table.
    User(const User& user) : id(user.id), name(user.name), dummyFriend(new friendNode(-1)), friendCount(user.friendCount) {
        this->tail = dummyFriend;
        friendNode* cursor = user.dummyFriend->next;

        // Copying the linked list, creating a deep copy of it.
        while (cursor) {
            tail->next = new friendNode(cursor->id);
            tail = tail->next;
            cursor = cursor->next;
        }
    }

    ~User() {
        friendNode* cursor = dummyFriend;
        friendNode* prev = cursor;
        while (prev) {
            cursor = cursor->next;
            delete prev;
            prev = cursor;
        }
    }

    // Appends a friend node to the linked list.
    void addFriend(User& fr) {
        tail->next = new friendNode(fr.id);
        tail = tail->next;
        friendCount++;

        fr.tail->next = new friendNode(this->id);
        fr.tail = fr.tail->next;
        fr.friendCount++;
    }

    // Used for debugging purposes
    void printFriends() {
        friendNode* cursor = dummyFriend->next;
        while (cursor) {
            cout << cursor->id << endl;
            cursor = cursor->next;
        }
    }

};

struct userNode {
    User user;
    userNode* next;
    userNode(const User& u) : user(u), next(nullptr) {}
};

// The hash table storing the userNodes.
template<int N>
class userDatabase {
    private:
        vector<userNode*> table;

        int hash (const User& key) {
            return (key.id % N);
        }

        int hash (int id) {
            return (id % N);
        }
    
    public:
        userDatabase() {
            table = vector<userNode*>(N, nullptr);
        }

        ~userDatabase() {
            userNode* cursor;
            userNode* prev;
            for (int i = 0; i < N; i++) {
                cursor = table.at(i);
                while (cursor) {
                    prev = cursor;
                    cursor = cursor->next;
                    delete prev;
                }
            }
        }

        void insert(const User& user) {
            int h = hash(user);
            if (!table.at(h)) {
                table[h] = new userNode(user);
                return;
            }
            userNode* cursor = table[h];
            while (cursor->next) cursor = cursor->next;
            cursor->next = new userNode(user);
        }

        void remove(int id) {
            int h = hash(id);
            if (!table.at(h)) {
                cout << "User not in registry" << endl;
                return;
            }
            userNode* current = table[h];
            if (current->user.id == id) {
                table[h] = current->next;
                delete current;
                return;
            }
            userNode* prev;
            while (current) {
                prev = current;
                current = current->next;
                if (current->user.id == id) {
                    prev->next = current->next;
                    delete current;
                    return;
                }
            }
        }

        User* lookup(int id) {
            int h = hash(id);
            if (!table.at(h)) {
                cout << "User not in registry" << endl;
                return nullptr;
            }
            userNode* current = table[h];
            while (current) {
                if (current->user.id == id) return &(current->user);
                current = current->next;
            }
            return nullptr;
        }

        void printTable() {
            userNode* cursor;
            for (auto iter = table.begin(); iter != table.end(); iter++) {
                if (*iter) {
                    cursor = *iter;
                    while (cursor) {
                        cout << cursor->user.name << " ";
                        cursor = cursor->next;
                    }
                }
                cout << endl;
            }
        }

};


// The flaw of AVL trees is that we cannot store users with the same friend count.
class AVLTreeUsers {
    private:
        struct treeNode {
            User user;
            int height;
            treeNode* left;
            treeNode* right;

            treeNode(const User& u) : user(u), height(1), left(nullptr), right(nullptr) {}
        };
        
        treeNode* root;

        treeNode* insert(treeNode* root, const User& user) {
            int userFriendCount = user.friendCount;
            int rootFriendCount = root->user.friendCount;

            if (!root) return new treeNode(user);

            if (userFriendCount < rootFriendCount) root->left = insert(root->left, user);
            else if (userFriendCount > rootFriendCount) root->right = insert(root->right, user);

            // Duplicate values are not allowed.
            else return root;

            // Updating the height
            root->height = 1 + std::max(root->right->height, root->left->height);

            // If balance factor is > +1, then there's a violation in the left side of the node, since we are doing left - right in balanceFactor()
            int balance = balanceFactor(root);

            // left-left case
            if (balance > 1 && root->left->left) return rightRotation(root->left);

            // right-right case
            if (balance < -1 && root->right->right) return leftRotation(root->right);

            // left-right case
            if (balance > 1 && root->left->right) {
                root->left = leftRotation(root->left);
                return rightRotation(root);
            }

            // right-left case
            if (balance < -1 && root->right->left) {
                root->right = rightRotation(root->right);
                return leftRotation(root);
            }

            return root;
        }

        // Left - right.
        int balanceFactor(treeNode* node) {
            return (node->left->height - node->right->height);
        }

        treeNode* rightRotation(treeNode* grandparent) {
            treeNode* temp = grandparent->left;
            grandparent->left = temp->right;
            temp->right = grandparent;
            return temp;
        }

        treeNode* leftRotation(treeNode* grandparent) {
            treeNode* temp = grandparent->right;
            grandparent->right = temp->left;
            temp->left = grandparent;
            return temp;
        }

        void printPreOrder(treeNode* root) {
            if (!root) return;
            cout << root->user.id;
            printPreOrder(root->left);
            printPreOrder(root->right);
        }

    public:
        AVLTreeUsers(const User& user) {
            root = new treeNode(user);
        }

        void insert(const User& user) {
            insert(root, user);
        }

        void printPreOrder() {
            printPreOrder(root);
        }
};


int main () { 
    const int number_of_users = 30;
    vector<string> names = {
        "Alice", "Bob", "Charlie", "Diana", "Ethan",
        "Fiona", "George", "Hannah", "Ivan", "Julia",
        "Kevin", "Laura", "Michael", "Nina", "Oscar",
        "Priya", "Quinn", "Rachel", "Samuel", "Tina",
        "Umar", "Vanessa", "William", "Xena", "Yusuf",
        "Zara", "Aaron", "Bella", "Carlos", "Dina"
    };
    // We made the size to be less than number_of_users to demonstrate the chaining of the hash table
    userDatabase<number_of_users - 10> users;
    
    for (int i = 0; i < number_of_users; i++) {
        users.insert(User(i, names.at(i)));
    }
    User* user;
    user = users.lookup(2);
    user->addFriend(*(users.lookup(3)));

    return 0;
}