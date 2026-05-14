#include <bits/stdc++.h>
using namespace std;

struct userNode {
    int id;
    userNode* next;
    userNode(int i) : id(i), next(nullptr) {}
};

struct User {
    int id;
    string name;
    userNode* dummyFriend;
    userNode* tail;
    int friendCount;

    User(int i, string n) : id(i), name(n), friendCount(0) {
        // This helps us stay away from the edge case of adding a node when there's no head node in the linked list.
        dummyFriend = new userNode(-1); 
        tail = dummyFriend;
    }

    ~User() {
        userNode* cursor = dummyFriend;
        userNode* prev = cursor;
        while (prev) {
            cursor = cursor->next;
            delete prev;
            prev = cursor;
        }
    }

    void addFriend(const User& fr) {
        tail->next = new userNode(fr.id);
        tail = tail->next;
        friendCount++;
    }

    void printFriends() {
        userNode* cursor = dummyFriend->next;
        while (cursor) {
            cout << cursor->id << endl;
            cursor = cursor->next;
        }
    }

};


int main () { 
    User x(0, "Ali");
    User y(1, "mahmod");
    User z(2, "lol");

    x.addFriend(y);
    x.addFriend(z);

    x.printFriends();
    return 0;
}