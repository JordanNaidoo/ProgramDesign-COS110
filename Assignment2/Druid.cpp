#include "Druid.h"
#include <iostream>

Druid::Druid(std::string name, int health, int power, int speed, int mana)
:Support(name, health, power, speed, mana){
    numTreeants=0;
    treeants=NULL;
}

Druid::Druid(const Druid& other)
:Support(other){
    numTreeants=other.numTreeants;
    treeants=new int[numTreeants];
    for (int i=0; i<numTreeants; i++) treeants[i]=other.treeants[i];
}

Druid& Druid::operator=(const Druid& other){
    if (this==&other) return *this;

    Support::operator=(other);
    delete [] treeants;

    numTreeants=other.numTreeants;
    treeants= new int[numTreeants];
    for (int i=0; i<numTreeants; i++) treeants[i]= other.treeants[i];
    return *this;

}
Player* Druid::clone() const{
    return new Druid(*this);
}
Druid::~Druid(){
    if (treeants)
        delete [] treeants;
}

Druid::operator std::string() const{
    std::stringstream out;
    out<<"Druid:"<< Support::operator std::string() << ",treeants=[";
    for (int k=0; k<numTreeants; k++){
        out<<treeants[k];
        if (k!=numTreeants-1)
            out<<",";
    }
    out<<"]";
    return out.str();
}

void Druid::operator>>(const Party& otherParty) const{
    int roll=0, track=0, dead=0;
    Druid temp(*this);
    if (otherParty.getNumMembers()==0) return;
    for (int w=0; w<temp.speed; w++){
        roll= dice->nextInt();
        int a= roll/8 +1;
        std::cout<<name<<" rolled a "<<roll<<" and summons "<<a<<" treeants with a lifetime of "<<temp.mana<<std::endl;
        int *tempc= new int[temp.numTreeants+a];
        for (int i=0; i<temp.numTreeants; i++) tempc[i]=temp.treeants[i];
        for (int i=0; i<a; i++) tempc[i+temp.numTreeants]=temp.mana;
        temp.numTreeants+=a;
        delete [] temp.treeants;
        temp.treeants=tempc;
    }

    for (int i=0; i<temp.numTreeants; i++){
        std::cout<<name<<": treeant "<<i<<" does "<<temp.power*temp.treeants[i]<<" damage to "<<otherParty[track]->getName()<<std::endl;
        --temp.treeants[i];
        if (++track>=otherParty.getNumMembers()) track=0;
    }
}

void Druid::operator>>=(Party& otherParty){
    int roll=0, track=0, dead=0;
    if (otherParty.getNumMembers()==0) return;
    for (int w=0; w<speed; w++){
        roll= dice->nextInt();
        int a= roll/8 +1;
        std::cout<<name<<" rolled a "<<roll<<" and summons "<<a<<" treeants with a lifetime of "<<mana<<std::endl;
        int *temp= new int[numTreeants+a];
        for (int i=0; i<numTreeants; i++) temp[i]=treeants[i];
        for (int i=0; i<a; i++) temp[i+numTreeants]=mana;
        numTreeants+=a;
        delete [] treeants;
        treeants=temp;
    }

    for (int i=0; i<numTreeants; i++){
        otherParty[track]->changeHealth(-power*treeants[i]);
        std::cout<<name<<": treeant "<<i<<" does "<<power*treeants[i]<<" damage to "<<otherParty[track]->getName()<<std::endl;
        --treeants[i];
        if (treeants[i]==0)++dead;
        if (++track>=otherParty.getNumMembers()) track=0;
    }

    for (int i=0; i<otherParty.getNumMembers(); i++){
        if (otherParty[i]->getHealth()<=0){
            otherParty-=i;
            i--;
        }  
    }
 
    int* temp2= new int[numTreeants-dead]; 
    for (int i=0,j=0; i<numTreeants; i++){
        if (treeants[i]!=0)
            temp2[j++]=treeants[i];
    }
    delete [] treeants;
    treeants=temp2;
    numTreeants-=dead;
}

void Druid::operator<<(const Party& otherParty) const{
    int roll,a, track=0, dead=0;
    Druid temp(*this);
    if (otherParty.getNumMembers()==0) return;
    for (int w=0; w<temp.speed; w++){
        roll= dice->nextInt();
        int a= roll/8 +1;
        std::cout<<name<<" rolled a "<<roll<<" and summons "<<a<<" treeants with a lifetime of "<<temp.mana<<std::endl;

        int *tempc= new int[temp.numTreeants+a];
        for (int i=0; i<temp.numTreeants; i++) tempc[i]=temp.treeants[i];
        for (int i=0; i<a; i++) tempc[i+temp.numTreeants]=temp.mana;
        temp.numTreeants+=a;
        delete [] temp.treeants;
        temp.treeants=tempc;
    }
    
    for (int i=0; i<temp.numTreeants; i++){
        std::cout<<name<<": treeant "<<i<<" heals "<<otherParty[track]->getName()<<" by "<<power*temp.treeants[i]<<std::endl;
        if (++track>=otherParty.getNumMembers()) track=0;
    }
}

void Druid::operator<<=(Party& otherParty){
    int roll,a, track=0, dead=0;
    if (otherParty.getNumMembers()==0) return;
    for (int w=0; w<speed; w++){
        roll= dice->nextInt();
        int a= roll/8 +1;
        std::cout<<name<<" rolled a "<<roll<<" and summons "<<a<<" treeants with a lifetime of "<<mana<<std::endl;
        int *temp= new int[numTreeants+a];
        for (int i=0; i<numTreeants; i++) temp[i]=treeants[i];
        for (int i=0; i<a; i++) temp[i+numTreeants]=mana;
        numTreeants+=a;
        delete [] treeants;
        treeants=temp;
    }
    
    for (int i=0; i<numTreeants; i++){
        otherParty[track]->changeHealth(power*treeants[i]);
        std::cout<<name<<": treeant "<<i<<" heals "<<otherParty[track]->getName()<<" by "<<power*treeants[i]<<std::endl;
        --treeants[i];
        if (treeants[i]==0)++dead;
        if (++track>=otherParty.getNumMembers()) track=0;
    } 
    
    int* temp2= new int[numTreeants-dead]; 
    for (int i=0,j=0; i<numTreeants; i++){
        if (treeants[i]!=0)
        temp2[j++]=treeants[i];
    }
    delete [] treeants;
    treeants=temp2;
    numTreeants-=dead;

    
}