#include "Barbarian.h"

Barbarian::Barbarian(std::string name, int health, int power, int speed, int armor)
:MeleeWarrior(name,health, power, speed, armor){
    rageMeters= new int[speed];
    for (int i=0; i<speed; i++) rageMeters[i]=0;
}

Barbarian::Barbarian(const Barbarian& other)
:MeleeWarrior(other){
    rageMeters= new int[speed];
    for (int i=0; i<speed; i++) rageMeters[i]=other.rageMeters[i];

}

Barbarian& Barbarian::operator=(const Barbarian& other){
    if (this==&other) return *this;
    if (rageMeters!=NULL)
        delete [] rageMeters;

    MeleeWarrior::operator=(other);
    rageMeters= new int[speed];
    for (int i=0; i<speed; i++) rageMeters[i]=other.rageMeters[i];
    return *this;
}

Player* Barbarian::clone() const{
    return new Barbarian(*this);
}

Barbarian::~Barbarian(){
    if (rageMeters!=NULL) delete [] rageMeters;
}

Barbarian::operator std::string() const{
    std::stringstream out;
    out<<"Barbarian:"<< MeleeWarrior::operator std::string() << ",rageMeters=[";
    for (int i=0; i<speed; i++){
        out<<rageMeters[i];
        if (i!=speed-1)
            out<<",";
    }
    out<<"]";
    return out.str();
}

void Barbarian::operator>>(const Party& otherParty) const{
    int roll=0, damage=0, innerRoll, rageValue, track=0;
    Barbarian temp(*this);
    for (int i=0; i<temp.speed; i++){
        if (otherParty.getNumMembers()==0) return;
        roll= temp.dice->nextInt();

        rageValue=0;
        for (int j=0; j<temp.speed; j++) 
            if (temp.rageMeters[j]>0) rageValue+=temp.rageMeters[j];
        
        if (roll==20)
            damage=4*temp.power*rageValue;
        else if(roll>=13 && roll<=19)
            damage= 3*temp.power*rageValue;
        else if(roll>=6 && roll <=12)
            damage= 2* temp.power*rageValue;
        else 
            damage= temp.power*rageValue;

        std::cout << name<< " rolled a " << roll << " and does " << damage << " damage to " << otherParty[track]->getName() << std::endl;
        if (++track>=otherParty.getNumMembers()) track=0;

        for (int j=0; j<temp.speed; j++){
            innerRoll= temp.dice->nextInt();
            temp.rageMeters[j]+= (innerRoll/4 -2);
        }

    }
}

void Barbarian::operator>>=(Party& otherParty){
    int roll=0, damage=0, innerRoll, rageValue, track=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        roll= dice->nextInt();

        rageValue=0;
        for (int j=0; j<speed; j++) 
            if (rageMeters[j]>0) rageValue+=rageMeters[j];
        
        if (roll==20)
            damage=4*power*rageValue;
        else if(roll>=13 && roll<=19)
            damage= 3*power*rageValue;
        else if(roll>=6 && roll <=12)
            damage= 2* power*rageValue;
        else 
            damage= power*rageValue;

        otherParty[track]->changeHealth(-damage);
        std::cout << name<< " rolled a " << roll << " and does " << damage << " damage to " << otherParty[track]->getName() << std::endl;
        if (++track>=otherParty.getNumMembers()) track=0;

        for (int j=0; j<speed; j++){
            innerRoll= dice->nextInt();
            rageMeters[j]+= (innerRoll/4 -2);
        }

    }
    for (int i=0; i<otherParty.getNumMembers(); i++){
        if (otherParty[i]->getHealth()<=0){
            otherParty-=i;
            i--;
        }  
    }
}

void Barbarian::operator<<(const Party& otherParty) const{
    int roll,track=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        roll= dice->nextInt();
        if (roll>=15){
            std::cout<< name<<" rolled a "<<roll<<" and powered up "<<otherParty[track]->getName()<<std::endl;
        }else
            std::cout<< name<<" rolled a "<<roll<<" and failed to power up "<<otherParty[track]->getName()<<std::endl;

        if (++track>=otherParty.getNumMembers()) track=0;

    }
}

void Barbarian::operator<<=(Party& otherParty){
    int roll,track=0;
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;
        roll= dice->nextInt();
        if (roll>=15){
            otherParty[track]->changePower(1);
            std::cout<< name<<" rolled a "<<roll<<" and powered up "<<otherParty[track]->getName()<<std::endl;
        }else
            std::cout<< name<<" rolled a "<<roll<<" and failed to power up "<<otherParty[track]->getName()<<std::endl;

        if (++track>=otherParty.getNumMembers()) track=0;

    }
}
