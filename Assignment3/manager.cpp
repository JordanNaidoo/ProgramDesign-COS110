#ifndef MANAGER_CPP
#define MANAGER_CPP
#include "manager.h"
#include <iostream>

template <class T>
TaskManager<T>::TaskManager(std::string fileName){
    todo=new Todo<T>();
    priority=NULL;
    history=NULL;
    weekly=NULL;

    std::ifstream filePath(fileName.c_str());
    std::string line, d;
    T data;
    int p;
    bool r;

    while (std::getline(filePath, line)){
        std::stringstream in(line.substr(0,line.find('#')));
        in >> p;
        line.erase(0, line.find('#')+1);
        d= line.substr(0,line.find('#'));
        line.erase(0, line.find('#')+1);
        (line.substr(0,line.find('#'))=="True")? r=true:r=false;
        line.erase(0, line.find('#')+1);
        std::stringstream inn(line.substr(0,line.length()));
        inn >> data;

        Task<T> newTask(p,d,r,data); 
        todo->addTask(&newTask);
    }
    filePath.close();
}

template <class T>
TaskManager<T>::~TaskManager(){
    delete todo;
    delete weekly;
    delete priority;
    delete history;
}

template <class T>
Todo<T>* TaskManager<T>::getTodo(){
    return todo;
}

template <class T>
WeeklyTasks<T>* TaskManager<T>::getWeekly(){
    return weekly;
}

template <class T>
PriorityList<T>* TaskManager<T>::getPriority(){
    return priority;
}

template <class T>
History<T>* TaskManager<T>::getHistory(){
    return history;
}

template <class T>
bool TaskManager<T>::newTask(const Task<T>* newTask){
    return (todo->addTask(newTask));
}

template <class T>
void TaskManager<T>::setWeeklyTasks(){
    weekly = new WeeklyTasks<T>();
    Task<T>* nodePtr= todo->getHead();
    while (nodePtr){
        if (nodePtr->getRepeat()){
            Task<T>* temp= nodePtr;
            nodePtr= nodePtr->getNext();
            weekly->addTask(temp);
            todo->removeTask(temp);
        }else
            nodePtr= nodePtr->getNext();
    }
}

template <class T>
void TaskManager<T>::setPriority(){
    priority = new PriorityList<T>();

    Task<T>* nodePtr= todo->getHead();
    int count=0;
    while (nodePtr){
        if (nodePtr->getRepeat()==false) ++count;
        nodePtr= nodePtr->getNext();
    }

    for (int i=0; i<count; i++){
        nodePtr= todo->getHead();
        Task<T>* low=NULL;
        while (nodePtr){
            if (!low && nodePtr->getRepeat()==false) low=nodePtr;

            if (low && nodePtr->getPriority()< low->getPriority() && nodePtr->getRepeat()==false)
                low=nodePtr;

            nodePtr= nodePtr->getNext();
        }
        priority->addTask(low);
        todo->removeTask(low);
    }
   
}

template <class T>
std::string TaskManager<T>::doWeekly(int cycles){
    return weekly->doTasks(cycles);
}

template <class T>
std::string TaskManager<T>::doPriority(int numTasks){
    if (!priority) return "Priority Queue Empty";
    history = new History<T>();
    
    Task<T>* nodePtr= priority->getTail();
    int i=0;
    while (i<numTasks && i<priority->getNumTasks()){
        history->addTask(nodePtr);
        nodePtr= nodePtr->getPrev();
        i++;
    }

    return priority->doNTasks(numTasks);

}   

template <class T>
std::string TaskManager<T>::undoTasks(bool all){
    if (!history) return "Nothing to Undo";
    if (!priority) priority = new PriorityList<T>();
    std::string out="";

    Task<T>* nodePtr= history->getHead();
    if (all){
        while (nodePtr){
            priority->addTask(nodePtr);
            out+=history->undoLatest();
            nodePtr= history->getHead();
        }

    }else{
        priority->addTask(nodePtr);
        out+=history->undoLatest();
    }
    return out;
}

#endif