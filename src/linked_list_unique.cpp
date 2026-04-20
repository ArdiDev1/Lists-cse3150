#pragma once

#include <iostream>
#include <memory>

class UniqList {
private:
    struct Node
    {
        int value;
        std::unique_ptr<Node> next;
        Node(int value) : value(value), next(nullptr) {}
    };
    
    std::unique_ptr<Node> head_;
    Node* tail_;

public:
    UniqList() = default;
    ~UniqList() = default;

    UniqList(const UniqList&) = delete;
    UniqList& operator=(const UniqList&) = delete;

    void push_back(int value);
    void print(std::ostream& os) const;
};

void UniqList::push_back(int value)
{
    auto new_node = std::make_unique<Node>(value);
    Node* new_tail = new_node.get();

    if(head_ == nullptr) {
        head_ = std::move(new_node);
        tail_ = new_tail;
        return;
    }

    tail_->next = std::move(new_node);
    tail_ = new_tail;
}

void UniqList::print(std::ostream& os)const
{
    Node* temp = head_.get();
    while (temp != nullptr)
    {
        os << temp->value << "-> ";
        temp = (temp->next).get();
    }

    os << "nullptr \n";   
}

int main() 
{
    UniqList list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    list.print(std::cout);
}