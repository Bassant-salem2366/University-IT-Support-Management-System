#ifndef UNIVERSITY_IT_FIFO_QUEUES_H
#define UNIVERSITY_IT_FIFO_QUEUES_H

#include <iostream>
#include "Models.h"

template <class T>
class LinkedQueue
{
protected:

    struct Node
    {
        T data;
        Node* next;
    };

    Node* front;
    Node* rear;
    int count;

public:

    LinkedQueue()
    {
        front = NULL;
        rear = NULL;
        count = 0;
    }

    ~LinkedQueue()
    {
        clear();
    }

    LinkedQueue(const LinkedQueue<T>& other) = delete;

    LinkedQueue<T>& operator=(
        const LinkedQueue<T>& other
    ) = delete;

    bool isEmpty() const
    {
        return front == NULL;
    }

    int size() const
    {
        return count;
    }

    void enqueue(T value)
    {
        Node* newNode = new Node;

        newNode->data = value;
        newNode->next = NULL;

        if (isEmpty())
            front = newNode;
        else
            rear->next = newNode;

        rear = newNode;
        count++;
    }

    bool dequeue(T& value)
    {
        if (isEmpty())
            return false;

        Node* temp = front;

        value = front->data;
        front = front->next;

        delete temp;
        count--;

        if (front == NULL)
            rear = NULL;

        return true;
    }

    bool peek(T& value) const
    {
        if (isEmpty())
            return false;

        value = front->data;

        return true;
    }

    void print() const
    {
        Node* temp = front;

        while (temp != NULL)
        {
            std::cout << temp->data << " ";
            temp = temp->next;
        }

        std::cout << std::endl;
    }

    void copyToArray(T* values) const
    {
        Node* temp = front;
        int i = 0;

        while (temp != NULL)
        {
            values[i] = temp->data;
            i++;
            temp = temp->next;
        }
    }

    void clear()
    {
        while (front != NULL)
        {
            Node* temp = front;

            front = front->next;

            delete temp;
        }

        rear = NULL;
        count = 0;
    }
};

class WaitingNRQueue : public LinkedQueue<Ticket*>
{
public:

    void enqueue(Ticket* ticket)
    {
        if (ticket != NULL && ticket->type == "NR")
            LinkedQueue<Ticket*>::enqueue(ticket);
    }

    void print() const
    {
        Node* temp = front;

        while (temp != NULL)
        {
            std::cout << temp->data->RID << " ";
            temp = temp->next;
        }

        std::cout << std::endl;
    }

    bool removeByID(int rid, Ticket*& removedTicket)
    {
        Node* current = front;
        Node* previous = NULL;

        removedTicket = NULL;

        while (current != NULL &&
               current->data->RID != rid)
        {
            previous = current;
            current = current->next;
        }

        if (current == NULL)
            return false;

        removedTicket = current->data;

        if (previous == NULL)
            front = current->next;
        else
            previous->next = current->next;

        if (current == rear)
            rear = previous;

        delete current;
        count--;

        return true;
    }
};

#endif