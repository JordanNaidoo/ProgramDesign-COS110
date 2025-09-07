#ifndef HISTORY_CPP
#define HISTORY_CPP
#include "history.h"

template <class T>
History<T>::History(): List<T>(){
    numTasks=0;
}

template <class T>
History<T>::~History(){
    Task<T>* nodePtr=this->head;
    Task<T>* temp=NULL;
    while (nodePtr){
        temp=nodePtr;
        nodePtr=nodePtr->getNext();
        delete temp;
    }
    this->head=NULL;
}

template <class T>
int History<T>::getNumTasks(){
    return numTasks;
}

template <class T>
bool History<T>::addTask(const Task<T>* newTask){
    if (!newTask) return false;

    Task<T>* newNode= new Task<T>(*newTask);
    if (!this->head)
        this->head=newNode;
    else{
        newNode->setNext(this->head);
        this->head= newNode;
    }
    ++numTasks;
    return true;
}

template <class T>
Task<T>* History<T>::removeTask(){
    if (!this->head) return NULL;

    Task<T>* nodePtr= this->head;
    Task<T>* returnT= new Task<T>(*nodePtr);

    if (!nodePtr->getNext())
        this->head=NULL;
    else
        this->head= this->head->getNext();

    delete nodePtr;
    --numTasks;
    return returnT;
}

template <class T>
std::string History<T>::undoLatest(){
    std::stringstream out;
    Task<T>* nodePtr=this->head;
    out<<"Task: "<< nodePtr->getDescription()<<" Priority: "<<nodePtr->getPriority()<<" Data: "<<nodePtr->getData()<<" UNDID"<<'\n';
    if (!nodePtr->getNext())
        this->head=NULL;
    else
        this->head= this->head->getNext();

    --numTasks;
    delete nodePtr;
    return out.str();
}

template <class T>
std::string History<T>::doTasks(){
    std::stringstream out;
    while (this->head) out<<this->undoLatest();
    return out.str();
}

#endif