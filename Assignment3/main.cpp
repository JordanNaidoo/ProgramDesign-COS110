#include "list.h"
#include "todo.h"
#include "weekly.h"
#include "priority.h"
#include "history.h"
#include "task.h"
#include "manager.h"

#include <iostream>
#include <string>

int main(){
    Task<int>* t1= new Task<int>(1,"A1",false,55);
    Task<int>* t2=new Task<int>(2,"A2",true,60);
    Task<int>* t3=new Task<int>(6,"A3",false,65);
    Task<int>* t4=new Task<int>(4,"A4",true,70);
    Task<int>* t5=new Task<int>(9,"A5",true,75);

    
    t1->setNext(t2);
    t2->setPrev(t1);
    std::cout<< "testing prev and next for tasks : "<<std::endl;
    std::cout<<"Task 1 next information:"<<std::endl;   
    std::cout<<t1->getNext()->getDescription()<<std::endl;
    std::cout<<t1->getNext()->getPriority()<<std::endl;
    std::cout<<t1->getNext()->getData()<<std::endl;
    std::cout<<t1->getNext()->getRepeat()<<std::endl;

    std::cout<<"Task 2 prev information: "<<std::endl;
    std::cout<<t2->getPrev()->getDescription()<<std::endl;
    std::cout<<t2->getPrev()->getPriority()<<std::endl;
    std::cout<<t2->getPrev()->getData()<<std::endl;
    std::cout<<t2->getPrev()->getRepeat()<<std::endl;

    std::cout<<"Testing copy constructor: "<<std::endl;
    Task<int> copyT(*t5);
    std::cout<<copyT.getDescription()<<std::endl;
    std::cout<<copyT.getPriority()<<std::endl;
    std::cout<<copyT.getData()<<std::endl;
    std::cout<<copyT.getRepeat()<<std::endl;
    std::cout<<std::endl;


    std::cout<<"Testing Todo: "<<std::endl;
    std::cout<<"Testing detials: "<<std::endl;
    Todo<int>* todo1= new Todo<int>();
    todo1->addTask(t1);
    todo1->addTask(t2);
    todo1->addTask(t3);
    todo1->addTask(t4);
    todo1->addTask(t5);

    std::cout<<todo1->doTasks()<<std::endl;
    std::cout<<"Testing removing tasks: "<<std::endl;
    todo1->removeTask(t1);
    todo1->removeTask(todo1->getTail());
    todo1->removeTask(todo1->getTail()->getPrev());
    std::cout<<todo1->doTasks()<<std::endl;

    todo1->addTask(t1);
    todo1->addTask(t5);
    todo1->addTask(t3);

    std::cout<<"Testing find Task: "<<std::endl;
    std::cout<<todo1->findTask("A3")->getDescription()<<std::endl;
    std::cout<<todo1->findTask(6)->getDescription()<<std::endl;
    std::cout<<std::endl;

    delete todo1;


    std::cout<<"Testing Weekly: "<<std::endl;

    WeeklyTasks<int>* w1= new WeeklyTasks<int>();
    w1->addTask(t5);
    w1->addTask(t1);
    w1->addTask(t2);
    w1->addTask(t3);
    w1->addTask(t4);
    std::cout<<w1->doTasks()<<std::endl;
    std::cout<<"Testing remove:" <<std::endl;

    

    w1->removeTask(w1->getTail());
    w1->removeTask(w1->getTail()->getNext());
    w1->removeTask(w1->getTail()->getNext()->getNext());
    Task<int>* tailt=w1->getTail();
    std::cout<<"New tail: "<<tailt->getDescription()<<std::endl;
    std::cout<<"new head: "<<tailt->getNext()->getDescription()<<std::endl;
    std::cout<<"number of tasks: "<<w1->getNumTasks()<<std::endl;
    std::cout<<w1->doTasks()<<std::endl;
    std::cout<<"Testing doTasks multiple times:"<<std::endl;
    std::cout<<w1->doTasks(3)<<std::endl;
    std::cout<<std::endl;
    delete w1;


    std::cout<<"Testing priorityList:"<<std::endl;
    PriorityList<int> p1;
    p1.addTask(t1);
    p1.addTask(t2);
    p1.addTask(t3);
    p1.addTask(t4);
    p1.addTask(t5);

    p1.removeTask();
    std::cout<<p1.doNTasks(1)<<std::endl;
    std::cout<<p1.doTasks()<<std::endl;
    

    std::cout<<"Testing history Class: "<<std::endl;
    History<int> h1;
    h1.addTask(t1);
    h1.addTask(t2);
    h1.addTask(t3);
    h1.addTask(t4);
    h1.addTask(t5);

    Task<int>* deleteT=h1.removeTask();
    delete deleteT;
    std::cout<<h1.doTasks()<<std::endl;


    std::cout<<"Testing manager: "<<std::endl;
    TaskManager<int> tm1("tasks.txt");
    std::cout<<"Testing newTask: "<<std::endl;
    tm1.newTask(t1);
    std::cout<<tm1.getTodo()->doTasks()<<std::endl;


    std::cout<< "set weekly: "<<std::endl;
    tm1.setWeeklyTasks();  
    std::cout<<tm1.getWeekly()->doTasks()<<std::endl;
    std::cout<<"What is left in todo:"<<std::endl;
    std::cout<<tm1.getTodo()->doTasks()<<std::endl;

    std::cout<<"set Priority: "<<std::endl;
    tm1.setPriority();
    // std::cout<<tm1.getPriority()->doTasks()<<std::endl;
    //Needs to be commented out for doPriority as doPriority uses it
    std::cout<<"What is left in todo:"<<std::endl;
    std::cout<<tm1.getTodo()->doTasks()<<std::endl;


    std::cout<<"Testing doWeekly: "<<std::endl;
    std::cout<<tm1.doWeekly(2)<<std::endl;

    std::cout<<"Testing doPriority: "<<std::endl;
    std::cout<<tm1.doPriority(3)<<std::endl;

    // std::cout<<tm1.getHistory()->doTasks()<<std::endl;

    std::cout<< tm1.undoTasks(false)<<std::endl;
    std::cout<< tm1.undoTasks(true)<<std::endl;


    delete t1;
    delete t2;
    delete t3;
    delete t4;
    delete t5;

    return 0;
}


