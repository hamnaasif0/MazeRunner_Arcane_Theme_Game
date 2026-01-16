
#ifndef QUEUE_H
#define QUEUE_H


struct NodeQ
{
    int vertex;
    NodeQ* next;
};

typedef NodeQ* NodePtr;

class Queue
{
    public:
        Queue();
        Queue(Queue& queue);
        virtual ~Queue();

        void enqueue(int x);
        int dequeue();

        int peekFirst();

        bool isEmpty();

        void display();

    protected:

    private:
        NodeQ* front;
        NodeQ* rear;
        int counter;
};

#endif // QUEUE_H
