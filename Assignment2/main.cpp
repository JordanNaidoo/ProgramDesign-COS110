#include <cstdio>
#include <iostream>

#include "RandomNumberGenerator.h"
//
#include "Party.h"
//
#include "Player.h"
//
#include "MeleeWarrior.h"
#include "Ranger.h"
#include "Support.h"
//
#include "Barbarian.h"
#include "Cleric.h"
#include "Druid.h"
#include "Rogue.h"
#include "SiegeWeapon.h"
#include "Wizard.h"



int main(int argc, char* argv[]) {
    std::cout<< "My testing: "<<std::endl;

    Barbarian b1("b1",150,3,3,8);
    SiegeWeapon sw1("sw1",100,2,2,5);
    Cleric c1("c1",50,6,2,20,4);
    Party party1(b1);
    party1 += sw1;
    party1+= c1;
    std::cout<<"Party one initially: "<<std::endl;
    for (int i=0; i<party1.getNumMembers(); i++) 
        std::cout<<"Party 1, member "<<i+1 <<": "<< *party1[i]<<std::endl;
    std::cout<<std::endl;

    Rogue r1("r1",200,2,3,5,3);
    Wizard w1("w1",100,2,2,2,20);
    Druid d1("d1",50,5,2,20);
    Party party2(r1);
    party2+=w1;
    party2+=d1;
    std::cout<<"Party two initially: "<<std::endl;
    for (int i=0; i<party2.getNumMembers(); i++) 
        std::cout<<"Party 2, member "<<i+1 <<": "<< *party2[i]<<std::endl;

    Party party3= party1;
    Party party4= party2;

    std::cout<<std::endl;
    std::cout<<" Parties attacking each other: "<<std::endl;

    party1 >> party2;
    party2 >> party1;

    party1 >>= party2;
    party2 >>= party1;

    std::cout<<std::endl;

    for (int i=0; i<party1.getNumMembers(); i++) 
        std::cout<<"Party 1, member "<<i+1 <<": "<< *party1[i]<<std::endl;
    std::cout<<std::endl;
    for (int i=0; i<party2.getNumMembers(); i++) 
        std::cout<<"Party 2, member "<<i+1 <<": "<< *party2[i]<<std::endl;
    std::cout<<std::endl;

    std::cout<<std::endl;
    std::cout<<" Parties supporting each other: "<<std::endl;
    std::cout<<std::endl;

    for (int i=0; i<party3.getNumMembers(); i++) 
        std::cout<<"Party 1, member "<<i+1 <<": "<< *party3[i]<<std::endl;
    std::cout<<std::endl;
    for (int i=0; i<party2.getNumMembers(); i++) 
        std::cout<<"Party 2, member "<<i+1 <<": "<< *party4[i]<<std::endl;  
    std::cout<<std::endl;

    party3 << party4;
    party4 <<  party3;
    party3 <<= party4;
    party4 <<=  party3;
    std::cout<<std::endl;

    for (int i=0; i<party3.getNumMembers(); i++) 
        std::cout<<"Party 1, member "<<i+1 <<": "<< *party3[i]<<std::endl;
    std::cout<<std::endl;
    for (int i=0; i<party2.getNumMembers(); i++) 
        std::cout<<"Party 2, member "<<i+1 <<": "<< *party4[i]<<std::endl;

    std::cout<<"Testing the main classes:" <<std::endl;


    MeleeWarrior mw1("mw1",200,5,2,5);
    Ranger ran1("ran1",150,4,6,4);
    Support s1("s1",100,6,3,20);

    Party p1(mw1);
    p1+= ran1;
    p1+=s1;
    Party p2(ran1);
    p2+=mw1;
    p2+=s1;

    p1<<p2;
    std::cout<<std::endl;
    p2<<p1;
    std::cout<<std::endl;
    p1>>p2;
    std::cout<<std::endl;
    p2>>p1;
    std::cout<<std::endl;

    p1<<=p2;
    std::cout<<std::endl;
    p2<<=p1;
    std::cout<<std::endl;
    p1>>=p2;
    std::cout<<std::endl;
    p2>>=p1;
    std::cout<<std::endl;

    std::cout<<"Other testing to get me to 100 for testing: "<<std::endl;
    std::cout <<p1;
    Party tesp;
    tesp = p1;
    tesp-0;
    tesp-=0;
    tesp+mw1;

    Ranger newran("newran1",150,4,6,4);
    newran= ran1;
    Ranger newranran(newran);

    Support supnew("supnew",3,4,5,6);
    supnew= s1;
    std::cout<<supnew<<std::endl;

    Wizard neww("neww",150,2,5,7,20);
    neww= w1;

    Barbarian newb1("newb1",200,2,3,4);
    Barbarian newb2(newb1);
    newb1=b1;

    Cleric newc1("newc1",100,4,5,6,4);
    newc1=c1;

    Druid newd("newd",100,2,4,20);
    newd=d1;

   
}