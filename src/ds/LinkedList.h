#pragma once
template <class T>
class LinkedList
{
    struct Node
    {
        T value;
        Node *next;
        explicit Node(const T &v) : value(v), next(nullptr) {}
    };
    Node *first = nullptr;
    Node *last = nullptr;
    int length = 0;

public:
    LinkedList() = default;
    LinkedList(const LinkedList &) = delete;
    LinkedList &operator=(const LinkedList &) = delete;
    LinkedList(LinkedList &&other) noexcept : first(other.first), last(other.last), length(other.length)
    {
        other.first = other.last = nullptr;
        other.length = 0;
    }
    LinkedList &operator=(LinkedList &&other) noexcept
    {
        if (this != &other)
        {
            clear();
            first = other.first;
            last = other.last;
            length = other.length;
            other.first = other.last = nullptr;
            other.length = 0;
        }
        return *this;
    }
    ~LinkedList() { clear(); }
    void clear()
    {
        while (first)
        {
            Node *p = first;
            first = first->next;
            delete p;
        }
        last = nullptr;
        length = 0;
    }
    void append(const T &value)
    {
        Node *p = new Node(value);
        if (last)
            last->next = p;
        else
            first = p;
        last = p;
        ++length;
    }
    int size() const { return length; }
    T &at(int i)
    {
        Node *p = first;
        while (i-- && p)
            p = p->next;
        return p->value;
    }
    const T &at(int i) const
    {
        Node *p = first;
        while (i-- && p)
            p = p->next;
        return p->value;
    }
};
