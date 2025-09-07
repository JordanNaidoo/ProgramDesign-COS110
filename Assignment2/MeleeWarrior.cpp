#include "MeleeWarrior.h"

MeleeWarrior::MeleeWarrior(std::string name, int health, int power, int speed, int armor)
:Player(name,health, power, speed){
    this->armor=armor;
}

MeleeWarrior::MeleeWarrior(const MeleeWarrior& other)
:Player(other){
    this->armor=other.armor;
}
MeleeWarrior& MeleeWarrior::operator=(const MeleeWarrior& other){
    if (this==&other) return *this;

    Player::operator=(other);
    armor=other.armor;
    return *this;
}

Player* MeleeWarrior::clone() const{
    return new MeleeWarrior(*this);
}

MeleeWarrior::~MeleeWarrior(){}

MeleeWarrior::operator std::string() const{
    std::stringstream out;
    out<<"MeleeWarrior:"<< Player::operator std::string() << ",armor=" <<armor;
    return out.str();
}

void MeleeWarrior::changeHealth(int change){
    if (change>=0)
        health+=change;
    else if(change<0 && change<-armor)
        health+= (change+armor);

}

void MeleeWarrior::operator>>(const Party& otherParty) const{
    int track=0;
    int diceRoll, damage;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        diceRoll= dice->nextInt();

        if (diceRoll==20)
            damage=3*power;
        else if(diceRoll>=13 && diceRoll<=19)
            damage=2*power;
        else if (diceRoll>=6 && diceRoll<=12)
            damage= power;
        else 
            damage=0;

        std::cout << name <<" rolled a "<< diceRoll<<" and does "<<damage<<" damage to "<<otherParty[track]->getName()<< std::endl;
        if (++track>=otherParty.getNumMembers()) track=0;
    }

}
void MeleeWarrior::operator>>=(Party& otherParty){
    int track=0;
    int diceRoll, damage;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        diceRoll= dice->nextInt();

        if (diceRoll==20)
            damage=3*power;
        else if(diceRoll>=13 && diceRoll<=19)
            damage=2*power;
        else if (diceRoll>=6 && diceRoll<=12)
            damage= power;
        else 
            damage=0;

        otherParty[track]->changeHealth(-damage);
        std::cout << name<< " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[track]->getName() << std::endl;
        if (++track>=otherParty.getNumMembers()) track=0;
    }

    for (int i=0; i<otherParty.getNumMembers(); i++){
        if (otherParty[i]->getHealth()<=0){
            otherParty-=i;
            i--;
        }  
    }

}

void MeleeWarrior::operator<<(const Party& otherParty) const{
    int track=0, add=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        int roll= dice->nextInt();
        if (roll==20)
            std::cout<< name<<" rolled a "<<roll<<" and powered up "<<otherParty[track]->getName()<<std::endl;
        else
            std::cout<< name<<" rolled a "<<roll<<" and failed to power up "<<otherParty[track]->getName()<<std::endl;
        
        if (++track>=otherParty.getNumMembers()) track=0;

    }
}
void MeleeWarrior::operator<<=(Party& otherParty){
    int track=0, add=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        int roll= dice->nextInt();

        if (roll==20){
            std::cout<< name<<" rolled a "<<roll<<" and powered up "<<otherParty[track]->getName()<<std::endl;
            otherParty[track]->changePower(1);
        }else
            std::cout<< name<<" rolled a "<<roll<<" and failed to power up "<<otherParty[track]->getName()<<std::endl;
        
        if (++track>=otherParty.getNumMembers()) track=0;

    }
}
