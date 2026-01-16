#include "Queue.h"
#include <iostream>

using namespace std;

//default constructor
Queue::Queue()
{
    front=rear=NULL;
    counter=0;
}

//copy constructor
Queue::Queue(Queue& other)
{
    front = rear = NULL;
    counter = 0;
    NodePtr current = other.front;
    while(current != NULL)
    {
        enqueue(current->vertex);
        current=current->next;
    }
}

//destructor
Queue::~Queue()
{
    while (!isEmpty())
    {
    dequeue();
    }
}

void Queue::enqueue(int x)
{
    NodePtr newNode = new NodeQ;
    newNode->vertex = x;
    newNode->next = NULL;
    if (isEmpty())
    {
        front = newNode;
    }
    else
    {
        rear->next = newNode;
    }
    rear = newNode;
    counter++;
}

int Queue::dequeue()
{
    double x;
    if (isEmpty())
    {
        cout << "Error: the queue is empty." << endl;
        exit(1); // returns false;
    }
    else
    {
        NodePtr nextNode = front->next;
        delete front;
        front = nextNode;
        counter--;
    }
    return x;
}

int Queue::peekFirst()
{
    if(isEmpty())
    {
        cout<<"Queue is empty"<<endl;
        return -1;
    }
    return front->vertex;
}

bool Queue::isEmpty()
{
    return counter==0;
}

