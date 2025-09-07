#ifndef TODO_CPP
#define TODO_CPP
#include "todo.h"


template <class T>
Todo<T>::Todo() :List<T>(){
    tail=NULL;
    this->head=NULL;
}

template <class T>
Todo<T>::~Todo(){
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
Task<T>* Todo<T>::getTail(){
    return tail;
}

template <class T> 
bool Todo<T>::addTask(const Task<T>* toAdd){
    if (!toAdd) return false;

    Task<T>* newNode= new Task<T>(*toAdd);
    if (!this->getHead()){
        this->head=tail=newNode;
    }
    else {
        tail->setNext(newNode);
        newNode->setPrev(tail);
        tail=newNode; 
    }
    return true;
}

template <class T>
bool Todo<T>::removeTask(Task<T>* toRemove){
    if (!toRemove || !this->head) return false;

    Task<T>* nodePtr= this->head;
    while (nodePtr && !(*nodePtr == *toRemove)){
        nodePtr= nodePtr->getNext();
    }
    if (!nodePtr) return false;

    if (nodePtr->getNext()){
        nodePtr->getNext()->setPrev(nodePtr->getPrev());
    }else 
        tail = nodePtr->getPrev();

    if (nodePtr->getPrev())
        nodePtr->getPrev()->setNext(nodePtr->getNext());
    else 
        this->head = nodePtr->getNext();

    delete nodePtr;
    return true;
    
}

template <class T>
Task<T>* Todo<T>::findTask(int priority){
    if (!this->head) return NULL;
    Task<T>* nodePtr=this->head;
    while (nodePtr){
        if (nodePtr->getPriority()==priority) return nodePtr;
        nodePtr= nodePtr->getNext();
    }
        
    return NULL;
}

template <class T>
Task<T>* Todo<T>::findTask(std::string description){
    if (!this->head) return NULL;
    Task<T>* nodePtr=this->head;
    while (nodePtr){
        if (nodePtr->getDescription()==description) return nodePtr;
        nodePtr= nodePtr->getNext();
    }
        
    return NULL;
}

template <class T>
std::string Todo<T>::doTasks(){
    std::string out="";
    Task<T>* nodePtr=this->head;
    while (nodePtr){
        out+= nodePtr->getDescription()+ '\n';
        nodePtr=nodePtr->getNext();
    }
    return out;
        
}

#endif