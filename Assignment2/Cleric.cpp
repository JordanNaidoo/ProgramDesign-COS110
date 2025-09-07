#include "Cleric.h"

Cleric::Cleric(std::string name, int health, int power, int speed, int mana, int faith)
:Support(name,health, power, speed, mana){
    this->faith=faith;
}

Cleric::Cleric(const Cleric& other)
:Support(other){
    faith=other.faith;
}

Cleric& Cleric::operator=(const Cleric& other){
    if (this==&other) return *this;
    Support::operator=(other);
    faith=other.faith;
    return *this;
}

Player* Cleric::clone() const{
    return new Cleric(*this);
}

Cleric::~Cleric(){}

Cleric::operator std::string() const{
    std::stringstream out;
    out<<"Cleric:"<< Support::operator std::string() << ",faith="<<faith;
    return out.str();
}
void Cleric:: operator>>(const Party& otherParty) const{
    int roll=0, damage=0,track=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        roll = dice->nextInt();
        if (roll==20)
            damage=4*power;
        else if (roll<=19 && roll>=13)
            damage=3*power;
        else if (roll <=12 && roll>= 6)
            damage= 2*power;
        else 
            damage= power;
            
        std::cout << name<< " rolled a " << roll << " and does " << damage << " damage to " << otherParty[track]->getName() << std::endl;
        if (++track>=otherParty.getNumMembers()) track=0;
    }
}
void Cleric::operator>>=(Party& otherParty){
    int roll=0, damage=0,track=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        roll = dice->nextInt();
        if (roll==20)
            damage=4*power;
        else if (roll<=19 && roll>=13)
            damage=3*power;
        else if (roll <=12 && roll>= 6)
            damage= 2*power;
        else 
            damage= power;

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
void Cleric::operator<<(const Party& otherParty) const{
    int roll, track=0, healing;
    Cleric temp(*this);
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        roll = dice->nextInt();

        if (temp.mana>0){
            if (roll==20)
                healing=4*temp.power*temp.faith;
            else if(roll<=19 && roll>=11)
                healing=3*temp.power*temp.faith;
            else if(roll<=10 && roll>=2)
                healing=2*temp.power*temp.faith;
            else 
                healing=temp.faith;

            std::cout<< name<<" rolled a "<<roll<<" and heals "<<otherParty[track]->getName()<<" by "<<healing<<std::endl;
            --temp.mana;
        }else{
            temp.mana+= roll/4 +1;
            std::cout<<name<<" rolled a "<<roll<< " and restored "<<(roll/4) +1<<" mana"<<std::endl;
        }
        if (++track>=otherParty.getNumMembers()) track=0;
    }
}
void Cleric::operator<<=(Party& otherParty){
    int roll, track=0, healing;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        roll = dice->nextInt();

        if (mana>0){
            if (roll==20)
                healing=4*power*faith;
            else if(roll<=19 && roll>=11)
                healing=3*power*faith;
            else if(roll<=10 && roll>=2)
                healing=2*power*faith;
            else 
                healing=faith;

            otherParty[track]->changeHealth(healing);
            std::cout<< name<<" rolled a "<<roll<<" and heals "<<otherParty[track]->getName()<<" by "<<healing<<std::endl;
            --mana;
        }else{
            mana+= roll/4 +1;
            std::cout<<name<<" rolled a "<<roll<< " and restored "<<(roll/4) +1<<" mana"<<std::endl;
        }
        if (++track>=otherParty.getNumMembers()) track=0;
    }
}