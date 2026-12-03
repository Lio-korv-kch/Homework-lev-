#include <iostream>
#include <stdexcept>
using namespace std;
template <typename T>
struct Node {
    long long priority;
    T data;
    Node* next;

    Node(long long p, const T& d) : priority(p), data(d), next(nullptr) {}
};


template <typename T>
class PriorityQueue {
private:
    Node<T>* head;

public:
    PriorityQueue() : head(nullptr) {}


    ~PriorityQueue() {
        while (head != nullptr) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }

    PriorityQueue(const PriorityQueue&) = delete;
    PriorityQueue& operator=(const PriorityQueue&) = delete;

    void push(long long priority, const T& value) {
        Node<T>* newNode = new Node<T>(priority, value);

        if (head == nullptr || head->priority < priority) {
            newNode->next = head;
            head = newNode;
            return;
        }

        Node<T>* current = head;
        while (current->next != nullptr && current->next->priority >= priority) {
            current = current->next;
        }

        newNode->next = current->next;
        current->next = newNode;
    }

    pair<long long, T> top() const {
        if (head == nullptr) {
            throw out_of_range("Queue is empty");
        }
        return {head->priority, head->data};
    }

    pair<long long, T> pop() {
        if (head == nullptr) {
            throw out_of_range("Queue is empty");
        }
        Node<T>* temp = head;
        pair<long long, T> result = {temp->priority, temp->data};
        head = head->next;
        delete temp;
        return result;
    }

    void removeMax() {
        if (head == nullptr) {
            throw out_of_range("Queue is empty");
        }
        Node<T>* temp = head;
        head = head->next;
        delete temp;
    }

    void merge(PriorityQueue<T>& other) {
        if (this == &other) return;

        Node<T> dummy(0, T());
        Node<T>* tail = &dummy;
        Node<T>* a = head;
        Node<T>* b = other.head;


        while (a != nullptr && b != nullptr) {
            if (a->priority >= b->priority) {
                tail->next = a;
                a = a->next;
            } else {
                tail->next = b;
                b = b->next;
            }
            tail = tail->next;
        }


        if (a != nullptr) tail->next = a;
        if (b != nullptr) tail->next = b;

        head = dummy.next;
        other.head = nullptr;
    }

    bool empty() const {
        return head == nullptr;
    }
};
