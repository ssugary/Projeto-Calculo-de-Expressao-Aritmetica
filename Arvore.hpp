#ifndef NODE
#define NODE

#include <string>


namespace nd {

    struct Node {

        std::string arg;

        Node* left;
        Node* right;

        Node();
        Node(std::string arg);
        ~Node();
        int operation();

    };
};

#endif