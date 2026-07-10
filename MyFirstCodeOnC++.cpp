#include <iostream>
#include <vector>
#include <string>

using namespace std;


struct Node {
    string name;
    bool visited;
    vector<Node*> neighbors;

    Node(string nodeName) {
        name = nodeName;
        visited = false;
    }
};


class Graph {
private:
    vector<Node*> allNodes;

    Node* findNode(string to_find_name) {
        for (int i = 0; i < allNodes.size(); i++) {
            if (allNodes[i]->name == to_find_name) {
                return allNodes[i];
            }
        }
        return 0;
    }

    void dfsHelper(Node* current) {
        current->visited = true;
        cout << current->name << endl;
        for (int i = 0; i < current->neighbors.size(); i++) {
            if (current->neighbors[i]->visited == false) {
                dfsHelper(current->neighbors[i]);
            }
        }
    }

    void clearVisited() {
        for (int i = 0; i < allNodes.size(); i++) {
            allNodes[i]->visited = false;
        }
    }


public:
    Graph() {}

    ~Graph() {
        for (int i = 0; i < allNodes.size(); i++) {
            delete allNodes[i];
        }
    }

    void addUser(string name) {
        Node* obj = new Node(name);
        allNodes.push_back(obj);
    }

    void addFriendship(string name1, string name2) {
        Node* user1 = findNode(name1);
        Node* user2 = findNode(name2);
        if (user1 != nullptr && user2 != nullptr) {
            user1->neighbors.push_back(user2);
            user2->neighbors.push_back(user1);
        }
    }

    void runDFS(string startName) {
        Node* to_dfsHelper;
        to_dfsHelper = findNode(startName);
        if (to_dfsHelper != nullptr) {
            clearVisited();
            dfsHelper(to_dfsHelper);
        }
    }

};

int main() {
    Graph network;

    network.addUser("Martyn");
    network.addUser("Dima");
    network.addUser("Yana");

    network.addFriendship("Dima", "Yana");
    //martyn is solo
    network.runDFS("Dima");

    return 0;
}