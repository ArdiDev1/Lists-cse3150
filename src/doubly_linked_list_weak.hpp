#pragma once

#include <iostream>
#include <memory>

class DoublyLinkedList {
private:
    struct Node {
        int value;
        std::shared_ptr<Node> next;
        std::weak_ptr<Node> prev;

        Node(int value) : 
            value(value),
            next(nullptr),
            prev()
            {}

        ~Node() {
            std::cout << "Destructing" << std::endl;
        }
    };

    std::shared_ptr<Node> head_;
    std::shared_ptr<Node> tail_;

public:
    DoublyLinkedList() = default;

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    void push_back(int value);
    void print_forward(std::ostream& os) const;
    void print_backward(std::ostream& os) const;
};



void DoublyLinkedList::push_back(int value)
{
    auto node = std::make_shared<Node>(value);

    if(head_ == nullptr) {
        head_ = node;
        tail_ = node;
        return;
    }

    tail_->next = node;
    node->prev = tail_;
    tail_ = node;
}

void DoublyLinkedList::print_forward(std::ostream& os)const
{
    auto temp = head_;
    while (temp != nullptr)
    {
        os << temp->value << " -> ";
        temp = temp->next;
    }

    os << "nullptr" << "\n";
}

void DoublyLinkedList::print_backward(std::ostream& os) const
{
    auto temp = tail_;
    while (temp != nullptr)
    {
        os << temp->value << " -> ";
        temp = temp->prev.lock();
    }
    
    os << "nullptr" << "\n";
}
