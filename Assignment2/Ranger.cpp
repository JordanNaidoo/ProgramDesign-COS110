#include "Ranger.h"

Ranger::Ranger(std::string name, int health, int power, int speed, int numShots)
:Player(name,health,power,speed){
    this->numShots=numShots;
}

Ranger::Ranger(const Ranger& other)
:Player(other){
    numShots=other.numShots;
}

Ranger& Ranger::operator=(const Ranger& other){
    if (this==&other) return *this;
    Player::operator=(other);
    numShots=other.numShots;
    return *this;
}

Player* Ranger::clone() const{
    return new Ranger(*this);
}

Ranger::~Ranger(){}

Ranger::operator std::string() const{
    std::stringstream out;
    out<<"Ranger:"<< Player::operator std::string() << ",numShots=" <<numShots;
    return out.str();
}

void Ranger::operator>>(const Party& otherParty) const{
    int diceRoll, damage, track=0;
    Ranger temp(*this);
    for (int i=0; i<temp.numShots*temp.speed; i++){
        if (otherParty.getNumMembers()==0) return;
        diceRoll= dice->nextInt();

        if (diceRoll==20)
            damage=3*temp.power;
        else if(diceRoll>=13 && diceRoll<=19)
            damage=2*temp.power;
        else if (diceRoll>=6 && diceRoll<=12)
            damage= temp.power;
        else 
            damage=0;

        std::cout << name<< " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[track]->getName() << std::endl;
        if (++track>=otherParty.getNumMembers()) track=0;
    }

}

void Ranger::operator>>=(Party& otherParty){
    int track=0;
    int diceRoll, damage;
    for (int i=0; i<numShots*speed; i++){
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

void Ranger::operator<<(const Party& otherParty) const{
    int track=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        int roll= dice->nextInt();
        if (roll==20)
            std::cout<< name<<" rolled a "<<roll<<" and sped up "<<otherParty[track]->getName()<<std::endl;
        else
            std::cout<< name<<" rolled a "<<roll<<" and failed to speed up "<<otherParty[track]->getName()<<std::endl;
        
        if (++track>=otherParty.getNumMembers()) track=0;

    }

}

void Ranger::operator<<=(Party &otherParty) {
    int track=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        int roll= dice->nextInt();

        if (roll==20){
            std::cout<< name<<" rolled a "<<roll<<" and sped up "<<otherParty[track]->getName()<<std::endl;
            otherParty[track]->changeSpeed(1);
        }else
            std::cout<< name<<" rolled a "<<roll<<" and failed to speed up "<<otherParty[track]->getName()<<std::endl;
        
        if (++track>=otherParty.getNumMembers()) track=0;

    }

}
