#include "Wizard.h"

Wizard::Wizard(std::string name, int health, int power, int speed, int numShots, int mana)
:Ranger(name,health, power,speed,numShots){
    this->mana=mana;
}
Wizard::Wizard(const Wizard& other)
:Ranger(other){
    mana=other.mana;
}
Wizard& Wizard::operator=(const Wizard& other){
    if (this==&other) return *this;
    Ranger::operator=(other);
    mana=other.mana;
    return *this;
}
Player* Wizard::clone() const{
    return new Wizard(*this);
}
Wizard::~Wizard(){}

Wizard::operator std::string() const{
    std::stringstream out;
    out<<"Wizard:"<< Ranger::operator std::string() << ",mana=" <<mana;
    return out.str();
}
void Wizard::operator>>(const Party& otherParty) const{
    int diceRoll, damage, track=0;
    Wizard temp(*this);
    for (int i=0; i<temp.numShots*temp.speed; i++){
        if (otherParty.getNumMembers()==0) return;
        diceRoll= dice->nextInt();

        if (temp.mana>0){
            if (diceRoll==20)
                damage=4*temp.power;
            else if(diceRoll>=13)
                damage=3*temp.power;
            else if (diceRoll>=6)
                damage= 2*temp.power;
            else 
                damage=temp.power;

            std::cout<<name<<" rolled a "<<diceRoll<<" and does "<<damage<<" damage to "<<otherParty[track]->getName()<<std::endl;
            --temp.mana;
            if (++track>=otherParty.getNumMembers()) track=0;
        }else if (temp.mana==0){

            temp.mana+= diceRoll/4 +1;
            std::cout<<name<<" rolled a "<< diceRoll<<" and restored "<< diceRoll/4 + 1<<" mana" <<std::endl;
            if (++track>=otherParty.getNumMembers()) track=0;
        }
        
    }
}
void Wizard::operator>>=(Party& otherParty){
    int diceRoll, damage, track=0;
    if (otherParty.getNumMembers()==0) return;
    for (int i=0; i<numShots*speed; i++){
        diceRoll= dice->nextInt();

        if (mana>0){
            if (diceRoll==20)
                damage=4*power;
            else if(diceRoll>=13)
                damage=3*power;
            else if (diceRoll>=6)
                damage= 2*power;
            else 
                damage=power;

            otherParty[track]->changeHealth(-damage);
            std::cout<<name<<" rolled a "<<diceRoll<<" and does "<<damage<<" damage to "<<otherParty[track]->getName()<<std::endl;
            --mana;
            if (++track>=otherParty.getNumMembers()) track=0;
        }else if (mana==0){
            mana+= diceRoll/4 +1;
            std::cout<<name<<" rolled a "<< diceRoll<<" and restored "<< diceRoll/4 + 1<<" mana" <<std::endl;
            if (++track>=otherParty.getNumMembers()) track=0;
        }
        
    }

    for (int i=0; i<otherParty.getNumMembers(); i++){
        if (otherParty[i]->getHealth()<=0){
            otherParty-=i;
            i--;
        }  
    }
}

void Wizard::operator<<(const Party& otherParty) const{
    int track=0, add=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        int roll= dice->nextInt();
        if (roll>=13)
            std::cout<< name<<" rolled a "<<roll<<" and sped up "<<otherParty[track]->getName()<<std::endl;
        else
            std::cout<< name<<" rolled a "<<roll<<" and failed to speed up "<<otherParty[track]->getName()<<std::endl;
        
        if (++track>=otherParty.getNumMembers()) track=0;

    }
}
void Wizard::operator<<=(Party& otherParty){
    int track=0, add=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        int roll= dice->nextInt();
        if (roll>=13){
            std::cout<< name<<" rolled a "<<roll<<" and sped up "<<otherParty[track]->getName()<<std::endl;
            otherParty[track]->changeSpeed(1);  
        }else
            std::cout<< name<<" rolled a "<<roll<<" and failed to speed up "<<otherParty[track]->getName()<<std::endl;
        
        if (++track>=otherParty.getNumMembers()) track=0;

    }
}