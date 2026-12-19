#ifndef WAITING_QUEUES_H
#define WAITING_QUEUES_H
#include <iostream>
#include <string>
#include "Technician.h"
#include "Models.h"

template <class T>
class LinkedPriorityQueue {
protected:
    struct Node {
        T* item;
        int priority;
        int tie1;
        int tie2;
        Node* next;
        Node(T* v, int p, int t1=0, int t2=0)
            : item(v),priority(p),tie1(t1),tie2(t2),next(nullptr) {
        }
    };
    Node* front;
    Node* rear;
    int count;
    bool higherFirst;
    virtual bool comesBefore(const Node* a, const Node* b) const {
        if (a->priority != b->priority) {
            return higherFirst ? (a->priority > b->priority) : (a->priority < b->priority);
        }
        if (a->tie1 != b->tie1) {
            return a->tie1 < b->tie1;
        }
        return a->tie2 < b->tie2;
    }
    virtual int getItemID(const T* item) const=0;

public:
    LinkedPriorityQueue(bool h=true)
        : front(nullptr),rear(nullptr),count(0),higherFirst(h) {
    }
    virtual ~LinkedPriorityQueue() {
        clear();
    }
    void clear() {
        while (front != nullptr) {
            Node* temp=front;
            front=front->next;
            delete temp;
        }
        rear=nullptr;
        count=0;
    }

    void Enqueue(T* item, int p, int t1=0, int t2=0) {
        Node* n=new Node(item, p, t1, t2);
        if (front==nullptr) {
            front=n;
            rear=n;
        }
        else {
            rear->next=n;
            rear=n;
        }
        count++;
    }
    T* Dequeue() {
        if (front==nullptr) {
            return nullptr;
        }
        Node* best = front;
        Node* bestPrev = nullptr;
        Node* prev = front;
        Node* curr = front->next;
        while (curr != nullptr) {
            if (comesBefore(curr, best)) {
                best = curr;
                bestPrev = prev;
            }
            prev=curr;
            curr=curr->next;
        }
        T* res=best->item;
        if (best==front) {
            front=front->next;
        }
        else {
            bestPrev->next=best->next;
        }
        if (best==rear) {
            rear=bestPrev;
        }
        delete best;
        count--;
        if (front==nullptr) {
            rear=nullptr;
        }
        return res;
    }
    T* Peek() const {
        if (front==nullptr) {
            return nullptr;
        }
        Node* best=front;
        Node* curr=front->next;
        while (curr != nullptr) {
            if (comesBefore(curr, best)) {
                best=curr;
            }
            curr=curr->next;
        }
        return best->item;
    }
    bool removeByID(int targetID, T*& removedItem) {
        Node* prev=nullptr;
        Node* curr=front;
        while (curr != nullptr) {
            if (getItemID(curr->item)==targetID) {
                removedItem=curr->item;
                if (curr==front) {
                    front=front->next;
                }
                else {
                    prev->next=curr->next;
                }
                if (curr==rear) {
                    rear=prev;
                }
                delete curr;
                count--;
                if (front==nullptr) {
                    rear=nullptr;
                }
                return true;
            }
            prev=curr;
            curr=curr->next;
        }
        return false;
    }

    bool isEmpty() const {
        return front==nullptr;
    }
    int size() const {
        return count;
    }
    void Print() const {
        if (front==nullptr) {
            std::cout<<"Empty";
            return;
        }
        Node** ordered=new Node*[count];
        Node* curr=front;
        int idx=0;
        while (curr != nullptr) {
            ordered[idx++] = curr;
            curr=curr->next;
        }
        for (int i=0; i<count-1; i++) {
            int bestIdx=i;
            for (int j=i+1; j<count; j++) {
                if (comesBefore(ordered[j],ordered[bestIdx])) {
                    bestIdx=j;
                }
            }
            if (bestIdx != i) {
                Node* temp=ordered[i];
                ordered[i]=ordered[bestIdx];
                ordered[bestIdx]=temp;
            }
        }

        for (int i=0; i<count; i++) {
            if (i>0) std::cout << " ";
            std::cout << getItemID(ordered[i]->item)<< "(" << ordered[i]->priority<< ")";
        }
        delete[] ordered;
    }
};
class WaitingURQueue : public LinkedPriorityQueue<Ticket> {
protected:
    int getItemID(const Ticket* item) const override {
        return item->getID();
    }
public:
    WaitingURQueue() : LinkedPriorityQueue<Ticket>(true) {}
    void Enqueue(Ticket* t) {
        if (t==nullptr) return;
        LinkedPriorityQueue<Ticket>::Enqueue(t,t->getPriority(),t->QT,t->getID());
    }
};
class WaitingFIFOQueue : public LinkedPriorityQueue<Ticket> {
protected:
    int getItemID(const Ticket* item) const override {
        return item->getID();
    }
public:
    WaitingFIFOQueue() : LinkedPriorityQueue<Ticket>(false) {}
    void Enqueue(Ticket* t) {
        if (t==nullptr) return;
        LinkedPriorityQueue<Ticket>::Enqueue(t,t->QT,t->getID(),0);
    }
};
class FreeSTQueue : public LinkedPriorityQueue<Technician> {
protected:
    int getItemID(const Technician* item) const override {
        return item->TechnID;
    }
public:
    FreeSTQueue() : LinkedPriorityQueue<Technician>(false) {}
    void Enqueue(Technician* t) {
        if (t==nullptr) return;
        LinkedPriorityQueue<Technician>::Enqueue(t, t->TechnID, 0, t->TechnID);
    }
};
class FreeGTQueue : public LinkedPriorityQueue<Technician> {
protected:
    int getItemID(const Technician* item) const override {
        return item->TechnID;
    }
public:
    FreeGTQueue() : LinkedPriorityQueue<Technician>(false) {}
    void Enqueue(Technician* t) {
        if (t==nullptr) return;
        LinkedPriorityQueue<Technician>::Enqueue(t, t->TechnID, 0, t->TechnID);
    }
};
#endif