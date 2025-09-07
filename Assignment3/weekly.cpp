#ifndef WEEKLY_CPP
#define WEEKLY_CPP
#include "weekly.h"

template <class T>
WeeklyTasks<T>::WeeklyTasks():List<T>(){
    tail=NULL;
    numTasks=0;
}

template <class T>
WeeklyTasks<T>::~WeeklyTasks(){
    if (!tail) return;
    Task<T>* nodePtr= tail->getNext();
    Task<T>* temp=NULL;

    while(nodePtr!=tail){
        temp=nodePtr;
        nodePtr= nodePtr->getNext();
        delete temp;
    }
    delete nodePtr;
    tail=NULL;
}

template <class T>
Task<T>* WeeklyTasks<T>::getTail(){
    return tail;
}

template <class T>
int WeeklyTasks<T>::getNumTasks(){
    return numTasks;
}

template <class T>
bool WeeklyTasks<T>::addTask(const Task<T>* toAdd){
    if (!toAdd) return false;
    
    Task<T>* newNode= new Task<T>(*toAdd);

    if (!tail){
        tail= newNode;
        tail->setNext(newNode);
    }else{
        Task<T>* nodePtr= tail->getNext();
        Task<T>* prev= NULL;
        while (nodePtr!=tail && (nodePtr->getDescription() < newNode->getDescription())){
            prev= nodePtr;
            nodePtr= nodePtr->getNext();
        }
        
        if (nodePtr==tail->getNext() && nodePtr==tail){
            nodePtr->setNext(newNode);
            newNode->setNext(nodePtr);
            if (tail->getDescription() < newNode->getDescription())
                tail= newNode;
                
        }else if (nodePtr== tail->getNext() || (nodePtr==tail && newNode->getDescription() > tail->getDescription())){
            newNode->setNext(tail->getNext()); 
            tail->setNext(newNode);
            if (nodePtr==tail) tail= newNode;
        }else{
            newNode->setNext(nodePtr);
            prev->setNext(newNode);
        }
    }
    numTasks++;
    return true;

}

template <class T>
bool WeeklyTasks<T>::removeTask(Task<T>* toRemove){
    if (!toRemove || !tail) return false;

    Task<T>* nodePtr= tail->getNext();
    Task<T>* prev=NULL;

    while (!(*nodePtr == *toRemove) && nodePtr!=tail){
        prev=nodePtr;
        nodePtr= nodePtr->getNext();
    }
    if (!(*nodePtr == *toRemove)) return false;

    if (nodePtr == tail->getNext()){
        if (nodePtr == tail)
            tail=NULL;
        else
            tail->setNext(nodePtr->getNext());
        
    }else if (nodePtr==tail){
        if (tail->getNext()!=tail){
            if (prev) prev->setNext(nodePtr->getNext());
            tail= prev;
        }else
            tail=NULL;
        
    }else
        if (prev) prev->setNext(nodePtr->getNext());
    
    --numTasks;
    delete nodePtr;
    return true;
}

template <class T>
std::string WeeklyTasks<T>::doTasks(){
    std::stringstream out;
    if (!tail) return out.str();
    Task<T>* nodePtr= tail->getNext();
    do{
        out<<"Task: "<< nodePtr->getDescription()<<" Data: "<<nodePtr->getData()<<" COMPLETED"<<'\n';
        nodePtr= nodePtr->getNext();
    }while(nodePtr!=this->tail->getNext());
    return out.str();
}

template <class T>
std::string WeeklyTasks<T>::doTasks(int repetitions){
    std::stringstream out;
    for (int i=0; i<repetitions; i++)
        out<< doTasks();
    return out.str();
}

#endif