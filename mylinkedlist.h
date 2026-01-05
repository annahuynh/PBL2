#ifndef MYLINKEDLIST_H
#define MYLINKEDLIST_H

#include <QWidget>

template <typename I>
struct Node {
    I data;
    Node *next;

    Node() : next(nullptr) {}
    Node(const I& data) : data(data), next(nullptr) {}

    Node& operator= (const Node& node) {
        if (this != &node) {
            data = node.data;
            // Xóa list cũ
            Node* curr = next;
            while (curr != nullptr) {
                Node* temp = curr;
                curr = curr->next;
                delete temp;
            }
            next = nullptr;
            // Copy list mới
            if (node.next) {
                next = new Node(node.next->data);
                Node* src = node.next->next;
                Node* dst = next;
                while (src) {
                    dst->next = new Node(src->data);
                    dst = dst->next;
                    src = src->next;
                }
            }
        }
        return *this;
    }
};

template <typename T>
class MyLinkedList {
private:
    int number;

public:
    Node<T>* head;

    MyLinkedList() : head(nullptr), number(0) {}

    MyLinkedList(const MyLinkedList& L) : head(nullptr), number(L.number) {
        if (L.head) {
            head = new Node<T>(L.head->data);
            Node<T>* src = L.head->next;
            Node<T>* dst = head;
            while (src) {
                dst->next = new Node<T>(src->data);
                dst = dst->next;
                src = src->next;
            }
        }
    }

    MyLinkedList(const T& t) : head(new Node<T>(t)), number(1) {}

    ~MyLinkedList() {
        clear();
    }

    void clear() {
        Node<T>* current = head;
        while (current) {
            Node<T>* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
        number = 0;
    }

    MyLinkedList& operator=(const MyLinkedList& L) {
        if (this != &L) {
            clear();
            number = L.number;
            if (L.head) {
                head = new Node<T>(L.head->data);
                Node<T>* src = L.head->next;
                Node<T>* dst = head;
                while (src) {
                    dst->next = new Node<T>(src->data);
                    dst = dst->next;
                    src = src->next;
                }
            }
        }
        return *this;
    }

    bool isEmpty() const {
        return number == 0; // hoặc return head == nullptr;
    }

    int size() const {
        return number;
    }

    void push_front(const T& t) {
        Node<T>* newNode = new Node<T>(t);
        newNode->next = head;
        head = newNode;
        number++;
    }

    void push_back(const T& t) {
        Node<T>* newNode = new Node<T>(t);
        if (!head) {
            head = newNode;
        } else {
            Node<T>* current = head;
            while (current->next) current = current->next;
            current->next = newNode;
        }
        number++;
    }

    T pop_front() {
        if (!head) return T();
        Node<T>* oldHead = head;
        T result = oldHead->data;
        head = head->next;
        delete oldHead;
        number--;
        return result;
    }

    T pop_back() {
        if (!head) return T();
        if (!head->next) {
            T result = head->data;
            delete head;
            head = nullptr;
            number = 0;
            return result;
        }
        Node<T>* current = head;
        while (current->next->next) current = current->next;
        T result = current->next->data;
        delete current->next;
        current->next = nullptr;
        number--;
        return result;
    }

    void myDelete(const T& t) {
        if (!head) return;
        if (head->data == t) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
            number--;
            return;
        }
        Node<T>* current = head;
        while (current->next) {
            if (current->next->data == t) {
                Node<T>* temp = current->next;
                current->next = temp->next;
                delete temp;
                number--;
                return;
            }
            current = current->next;
        }
    }
};

#endif // MYLINKEDLIST_H
