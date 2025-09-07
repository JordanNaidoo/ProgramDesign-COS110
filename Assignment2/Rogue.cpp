#include "Rogue.h"

Rogue::Rogue(std::string name, int health, int power, int speed, int armor, int stealthTimer)
:MeleeWarrior(name, health, power, speed, armor){
    this->stealthTimer=stealthTimer;
}

Rogue::Rogue(const Rogue& other)
:MeleeWarrior(other){
    stealthTimer=other.stealthTimer;
}

Rogue& Rogue::operator=(const Rogue& other){
    if (this==&other) return *this;
    MeleeWarrior::operator=(other);
    stealthTimer=other.stealthTimer;
    return *this;
}

Player* Rogue::clone() const{
    return new Rogue(*this);
}

Rogue::~Rogue(){}

Rogue::operator std::string() const{
    std::stringstream out;
    out<<"Rogue:"<< MeleeWarrior::operator std::string() << ",stealthTimer="<<stealthTimer;
    return out.str();
}

void Rogue::changeHealth(int change){
    ++stealthTimer;
    stealthTimer%=(2*speed);
    if (change>=0)
        health+=change;
    else{
        if (stealthTimer<=speed)
            MeleeWarrior::changeHealth(change/2);
        else 
            MeleeWarrior::changeHealth(change);

    }
}

void Rogue::operator>>(const Party& otherParty) const{
    int roll=0, damage=0,track=0;
    Rogue temp(*this);
    for (int i=0; i<temp.speed; i++){

        if (otherParty.getNumMembers()==0) return;
        ++temp.stealthTimer;
        temp.stealthTimer%= 2*temp.speed;
        roll = dice->nextInt();
        if (roll==20)
            damage=4*temp.power;
        else if (roll<=19 && roll>=13)
            damage=3*temp.power;
        else if (roll <=12 && roll>= 6)
            damage= 2*temp.power;
        else 
            damage= temp.power;

        if (temp.stealthTimer<=temp.speed)
            damage*=2;

        std::cout << name<< " rolled a " << roll << " and does " << damage << " damage to " << otherParty[track]->getName() << std::endl;
        if (++track>=otherParty.getNumMembers()) track=0;
    }
}

void Rogue::operator>>=(Party& otherParty){
    int roll=0, damage=0,track=0;
    for (int i=0; i<speed; i++){

        if (otherParty.getNumMembers()==0) return;
        ++stealthTimer;
        stealthTimer%= 2*speed;
        roll = dice->nextInt();
        if (roll==20)
            damage=4*power;
        else if (roll<=19 && roll>=13)
            damage=3*power;
        else if (roll <=12 && roll>= 6)
            damage= 2*power;
        else 
            damage= power;

        if (stealthTimer<=speed)
            damage*=2;

        otherParty[track]->changeHealth(-damage);
        std::cout << name<< " rolled a " << roll << " and does " << damage << " damage to " << otherParty[track]->getName() << std::endl;
        if (++track>=otherParty.getNumMembers()) track=0;
    }

    for (int i=0; i<otherParty.getNumMembers(); i++){
        if (otherParty[i]->getHealth()<=0){
            otherParty-=i;
            i--;
        }  
    }
}

void Rogue::operator<<(const Party& otherParty) const{
    int roll, track=0;
    Rogue temp(*this);
    for (int i=0; i<temp.speed; i++){
        if (otherParty.getNumMembers()==0) return;
        roll=dice->nextInt();
        ++temp.stealthTimer;
        temp.stealthTimer%= 2*temp.speed;
        if (temp.stealthTimer<=temp.speed){
            if (roll>=10){
                std::cout<< name<<" rolled a "<<roll<<" and powered up "<<otherParty[track]->getName()<<std::endl;
            }else
                std::cout<< name<<" rolled a "<<roll<<" and failed to power up "<<otherParty[track]->getName()<<std::endl;
        }else{
            if (roll>=15){
                std::cout<< name<<" rolled a "<<roll<<" and powered up "<<otherParty[track]->getName()<<std::endl;
            }else
                std::cout<< name<<" rolled a "<<roll<<" and failed to power up "<<otherParty[track]->getName()<<std::endl;
        }
        if (++track>=otherParty.getNumMembers()) track=0;
    }
}

void Rogue::operator<<=(Party& otherParty){
    int roll, track=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        roll=dice->nextInt();
        ++stealthTimer;
        stealthTimer%= 2*speed;
        if (stealthTimer<=speed){
            if (roll>=10){
                otherParty[track]->changePower(1);
                std::cout<< name<<" rolled a "<<roll<<" and powered up "<<otherParty[track]->getName()<<std::endl;
            }else
                std::cout<< name<<" rolled a "<<roll<<" and failed to power up "<<otherParty[track]->getName()<<std::endl;
        }else{
            if (roll>=15){
                otherParty[track]->changePower(1);
                std::cout<< name<<" rolled a "<<roll<<" and powered up "<<otherParty[track]->getName()<<std::endl;
            }else
                std::cout<< name<<" rolled a "<<roll<<" and failed to power up "<<otherParty[track]->getName()<<std::endl;
        }
        if (++track>=otherParty.getNumMembers()) track=0;
    }
}