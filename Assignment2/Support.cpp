#include "Support.h"

Support::Support(std::string name, int health, int power, int speed, int mana)
:Player(name,health, power, speed){
    this->mana=mana;
}

Support::Support(const Support& other)
:Player(other){
    mana=other.mana;
}

Support& Support::operator=(const Support& other){
    if (this==&other) return *this;
    Player::operator=(other);
    mana=other.mana;
    return *this;
}

Player* Support::clone() const{
    return new Support(*this);
}

Support::~Support(){}

Support::operator std::string() const{
    std::stringstream out;
    out<<"Support:"<< Player::operator std::string() << ",mana=" <<mana;
    return out.str();
}

void Support::operator>>(const Party& otherParty) const{  
    int track=0;
    int diceRoll, damage;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        diceRoll= dice->nextInt();

        if (diceRoll==20)
            damage=2*power;
        else if(diceRoll>=6 && diceRoll<=19)
            damage=power;
        else 
            damage=0;

        std::cout << name<< " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[track]->getName() << std::endl;
        if (++track>=otherParty.getNumMembers()) track=0;
    }
}
void Support::operator>>=(Party& otherParty){
    int track=0;
    int diceRoll, damage;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        diceRoll= dice->nextInt();

        if (diceRoll==20)
            damage=2*power;
        else if(diceRoll>=6 && diceRoll<=19)
            damage=power;
        else 
            damage=0;

        otherParty[track]->changeHealth(-damage);

        std::cout << name<< " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[track]->getName() << std::endl;
        if (++track>=otherParty.getNumMembers()) track=0;
    }


    /////////////////Potential issue as may go out of bounds as otherparty size changes
    for (int i=0; i<otherParty.getNumMembers(); i++){
        if (otherParty[i]->getHealth()<=0){
            otherParty-=i;
            i--;
        }  
    }
}

void Support::operator<<(const Party& otherParty) const{
    int track=0, heal=0;
    Support temp(*this);
    for (int i=0; i<temp.speed; i++){
        if (otherParty.getNumMembers()==0) return;
        int roll= dice->nextInt();
        if (temp.mana>0){
            if (roll==20)
                heal = 3*temp.power;
            else if (roll>=11 && roll<=19)
                heal=2*temp.power;
            else if (roll<=10 && roll>=2)
                heal=temp.power;
            --temp.mana;
            std::cout<< name<<" rolled a "<<roll<<" and heals "<<otherParty[track]->getName()<<" by "<<heal<<std::endl;
        }else{
            temp.mana+= roll/4 +1;
            std::cout<< name<<" rolled a "<<roll<<" and restored "<<roll/4 +1<<" mana"<<std::endl;
        }
        
        if (++track>=otherParty.getNumMembers()) track=0;

    }
}
void Support::operator<<=(Party& otherParty){
    int track=0, heal=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        int roll= dice->nextInt();
        if (mana>0){
            if (roll==20)
                heal = 3*power;
            else if (roll>=11 && roll<=19)
                heal=2*power;
            else if (roll<=10 && roll>=2)
                heal=power;
            otherParty[track]->changeHealth(heal);
            --mana;
            std::cout<< name<<" rolled a "<<roll<<" and heals "<<otherParty[track]->getName()<<" by "<<heal<<std::endl;
        }else{
            mana+= roll/4 +1;
            std::cout<< name<<" rolled a "<<roll<<" and restored "<<roll/4 +1<<" mana"<<std::endl;
        }
        
        if (++track>=otherParty.getNumMembers()) track=0;

    }

}

