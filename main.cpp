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

template<int N>
class hashTable {
    private:
        vector<userNode*> table = vector<userNode*>(N, nullptr);

        int hash (const User& key) {
            return (key.id % N);
        }
    
    public:
        hashTable() {}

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

        void remove(const User& user) {
            int h = hash(user);
            if (!table.at(h)) {
                cout << "User not in registry" << endl;
                return;
            }
            userNode* current = table[h];
            if (current->user.id == user.id) {
                table[h] = current->next;
                delete current;
                return;
            }
            userNode* prev;
            while (current) {
                prev = current;
                current = current->next;
                if (current->user.id == user.id) {
                    prev->next = current->next;
                    delete current;
                    return;
                }
            }
        }

        bool lookup(const User& user) {
            int h = hash(user);
            if (!table.at(h)) {
                cout << "User not in registry" << endl;
                return false;
            }
            userNode* current = table[h];
            while (current) {
                if (current->user.id == user.id) return true;
                current = current->next;
            }
            return false;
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

    User x(1, "Ali");
    User y(x);
    
    x.addFriend(y);

    User z(4, "Ba");
    z.addFriend(x);

    x.printFriends();
    cout << endl << endl;
    y.printFriends();
    return 0;
}