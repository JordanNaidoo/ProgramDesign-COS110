#ifndef PRIORITY_CPP
#define PRIORITY_CPP
#include "priority.h"

template <class T>
PriorityList<T>::PriorityList(): List<T>(){
    tail=NULL;
    numTasks=0;
}

template <class T>
PriorityList<T>::~PriorityList(){
    Task<T>* nodePtr=this->head;
    Task<T>* temp=NULL;
    while (nodePtr){
        temp=nodePtr;
        nodePtr=nodePtr->getNext();
        delete temp;
    }
    this->head=tail=NULL;
}

template <class T>
Task<T>* PriorityList<T>:: getTail(){
    return tail;
}

template <class T>
int PriorityList<T>::getNumTasks(){
    return numTasks;
}

template <class T>
bool PriorityList<T>::addTask(const Task<T>* toAdd){
    if (!toAdd) return false;

    Task<T>* newNode= new Task<T>(*toAdd);
    if (!this->tail){
        this->head=tail=newNode;
        newNode->setNext(NULL);
        newNode->setPrev(NULL);
    }else{
        Task<T>* nodeptr=this->head;
        newNode->setNext(nodeptr);
        nodeptr->setPrev(newNode);
        this->head= newNode; 
    }
    ++numTasks;
    return true;

}

template <class T>
bool PriorityList<T>::removeTask(){
    if (!this->head) return false;

    Task<T>* nodePtr= tail;
    if (this->head==nodePtr)
        this->head=tail=NULL;
    else{
        tail= tail->getPrev();
        nodePtr->setPrev(NULL);
        tail->setNext(NULL);
    }
    delete nodePtr;
    --numTasks;
    return true;
}

template <class T>
std::string PriorityList<T>::doNTasks(int numTasks){
    std::stringstream out;
    for (int i=0; i<numTasks; i++){
        if (!tail) break;
        out<<"Task: "<< tail->getDescription()<<" Priority: "<<tail->getPriority()<<" Data: "<<tail->getData()<<" COMPLETED"<<'\n';
        removeTask();
    }
    return out.str();
}

template <class T>
std::string PriorityList<T>::doTasks(){
    return doNTasks(numTasks);
}

#endif