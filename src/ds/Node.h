#pragma once
template <class T>
struct Node
{
    T value;
    Node<T> *next;
    explicit Node(const T &v) : value(v), next(nullptr) {}
};
