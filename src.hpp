#ifndef PYLIST_H
#define PYLIST_H

#include <iostream>
#include <vector>
#include <memory>
#include <cstddef>

class pylist {
    enum class Type { INT, LIST };
    struct Node {
        Type type;
        int val;
        std::vector<pylist> children;

        Node() : type(Type::LIST), val(0) {}
        Node(int v) : type(Type::INT), val(v) {}
    };
    std::shared_ptr<Node> ptr;

public:
    pylist() : ptr(std::make_shared<Node>()) {}
    pylist(int v) : ptr(std::make_shared<Node>(v)) {}

    void append(const pylist &x) {
        if (ptr->type != Type::LIST) {
            ptr->type = Type::LIST;
            ptr->children.clear();
        }
        ptr->children.push_back(x);
    }

    pylist pop() {
        if (ptr->type != Type::LIST || ptr->children.empty()) {
            return pylist(); 
        }
        pylist last = ptr->children.back();
        ptr->children.pop_back();
        return last;
    }

    pylist &operator[](std::size_t i) {
        return ptr->children[i];
    }

    pylist& operator=(int v) {
        ptr = std::make_shared<Node>(v);
        return *this;
    }

    pylist& operator=(const pylist& other) = default;
    pylist(const pylist& other) = default;

    operator int() const {
        return ptr->val;
    }

    friend std::ostream &operator<<(std::ostream &os, const pylist &ls) {
        if (ls.ptr->type == Type::INT) {
            os << ls.ptr->val;
        } else {
            os << "[";
            for (std::size_t i = 0; i < ls.ptr->children.size(); ++i) {
                os << ls.ptr->children[i];
                if (i + 1 < ls.ptr->children.size()) {
                    os << ", ";
                }
            }
            os << "]";
        }
        return os;
    }
};

#endif //PYLIST_H
