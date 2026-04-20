#pragma once

#include <iostream>

class LinkedList {
private:
    struct Node {
        Node* next;
        int value;

        Node(int value) : next(nullptr), value(value) {}

    };

    Node* head_;
    Node* tail_;

public:
    LinkedList() : head_(nullptr), tail_(nullptr) {}
    ~LinkedList();

    void push_back(int value);
    void print_list(std::ostream& os);
};

LinkedList::~LinkedList()
{
    Node* curr = head_;

    while (curr)
    {
        auto temp = curr;
        curr = curr->next;
        delete temp;
    }
}

void LinkedList::push_back(int val)
{
    Node* node = new Node(val);

    if(!head_)
    {
        head_ = node;
        tail_ = node;
        return;
    }

    tail_->next = node;
    tail_ = node;
}

void LinkedList::print_list(std::ostream& os)
{
    Node* temp = head_;
    while (temp != nullptr)
    {
        os << temp->value << " -> ";
        temp = temp->next;
    }

    os << "nullptr" << "\n";
}
