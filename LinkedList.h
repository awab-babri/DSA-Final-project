#ifndef CLL_H
#define CLL_H

template<class T>
class Node
{
public:
    T data;
    Node<T>* next;

    Node(T val)
    {
        data = val;
        next = NULL;
    }
};

template<class T>
class LinkedList
{
private:
    Node<T>* head;

public:

    LinkedList()
    {
        head = NULL;
    }

    void insertFront(T val)
    {
        Node<T>* temp = new Node<T>(val);

        temp->next = head;
        head = temp;
    }

    T removeFront()
    {
        if (head == NULL)
            return T();

        Node<T>* temp = head;

        T value = head->data;

        head = head->next;

        delete temp;

        return value;
    }

    T getHead()
    {
        if (head == NULL)
            return T();

        return head->data;
    }
};

#endif
