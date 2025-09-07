#include "SiegeWeapon.h"

SiegeWeapon::SiegeWeapon(std::string name, int health, int power, int speed, int numShots)
:Ranger(name,health, power, speed, numShots){
    this->ammo=new int*[numShots];
    for (int i=0; i<numShots; i++) this->ammo[i]= NULL;

}

SiegeWeapon::SiegeWeapon(const SiegeWeapon& other)
:Ranger(other){
    this->ammo=new int*[numShots];
    for (int i=0; i<numShots; i++){
        if (other.ammo[i]!=NULL)
            ammo[i]= new int(*other.ammo[i]);
        else 
            ammo[i]=NULL;
    }
        
}

SiegeWeapon& SiegeWeapon::operator=(const SiegeWeapon& other){
    if (this==&other) return *this;

    if (ammo){
        for (int i=0; i<numShots; i++) 
            if (ammo[i]!=NULL)
                delete ammo[i];
        delete [] ammo;
    }
        

    Ranger::operator=(other);
    
    ammo= new int*[other.numShots];
    for (int i=0; i<numShots; i++){
        if (other.ammo[i]!=NULL)
            ammo[i]= new int(*other.ammo[i]);
        else 
            ammo[i]=NULL;
    }
    return *this;
}
Player* SiegeWeapon::clone() const{
    return new SiegeWeapon(*this);
}
SiegeWeapon::~SiegeWeapon(){
    for (int i=0; i<numShots; i++) 
        if (ammo[i]!=NULL)
            delete ammo[i];
    delete [] ammo;
}

SiegeWeapon::operator std::string() const{
    std::stringstream out;
    out<<"SiegeWeapon:"<< Ranger::operator std::string() << ",ammo=[";
    for (int i=0; i<numShots; i++){
        if (ammo[i]==NULL)
            out<<"-";
        else
            out<<*ammo[i];
        if (i!=numShots-1)
            out<<",";
    }
    out<<"]";
    return out.str();
}
void SiegeWeapon::operator>>(const Party& otherParty) const{
    SiegeWeapon temp(*this);
    for (int i=0; i<temp.speed; i++){
        if (otherParty.getNumMembers()==0) return;

        bool found=false;
        int track=0;
        while (found==false && track<temp.numShots){
            if (temp.ammo[track]!=NULL) 
                found=true;
            else 
                ++track;
        }

        if (found==false){
            int roll= dice->nextInt();
            int a=roll/4 +1;
            int b= (21-roll)/8 +1;
            int loop, count=0;
            (a<temp.numShots)? loop=a: loop=temp.numShots;
            while (count<loop){
                temp.ammo[count]=new int(b);
                ++count;
            }
            std::cout<< name<<" rolled a "<<roll<<" and refilled "<<count<<" ammo"<<std::endl; 
        }else{
            int roll= dice->nextInt();
            int damage=0;
            if (roll==20)
                damage= 3*temp.power*(*temp.ammo[track]);
            else if (roll>=17 && roll<=19)
                damage= 2*temp.power*(*temp.ammo[track]);
            else if(roll>=6 && roll<=16)
                damage=1*temp.power*(*temp.ammo[track]);
            else 
                damage=0;

            for (int k=0; k<otherParty.getNumMembers(); k++){
                std::cout << name<< " rolled a "<<roll<<" and does "<<damage<<" damage to "<<otherParty[k]->getName()<<std::endl; 
            }
            
            delete temp.ammo[track];
            temp.ammo[track]=NULL;
        }

    }

}
void SiegeWeapon::operator>>=(Party& otherParty){
    for (int i=0; i<speed; i++){
        if (otherParty.getNumMembers()==0) return;

        bool found=false;
        int track=0;
        while (found==false && track<numShots){
            if (ammo[track]!=NULL) 
                found=true;
            else 
                ++track;
        }

        if (found==false){
            int roll= dice->nextInt();
            int a=roll/4 +1;
            int b= (21-roll)/8 +1;
            int loop, count=0;
            (a<numShots)? loop=a: loop=numShots;
            while (count<loop){
                if (ammo[count]==NULL)
                    ammo[count]=new int(b);
                ++count;
            }
            std::cout<< name<<" rolled a "<<roll<<" and refilled "<<a<<" ammo"<<std::endl; 
        }else{
            int roll= dice->nextInt();
            int damage=0;
            if (roll==20)
                damage= 3*power*(*ammo[track]);
            else if (roll>=17 && roll<=19)
                damage= 2*power*(*ammo[track]);
            else if(roll>=6 && roll<=16)
                damage=1*power*(*ammo[track]);
            else 
                damage=0;

            for (int k=0; k<otherParty.getNumMembers(); k++){
                otherParty[k]->changeHealth(-damage);
                std::cout << name<< " rolled a "<<roll<<" and does "<<damage<<" damage to "<<otherParty[k]->getName()<<std::endl; 
            }

            delete ammo[track];
            ammo[track]=NULL;
        }

    }
   
    for (int i=0; i<otherParty.getNumMembers(); i++){
        if (otherParty[i]->getHealth()<=0){
            otherParty-=i;
            i--;
        }  
    }
}

void SiegeWeapon::operator<<(const Party& otherParty) const{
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
void SiegeWeapon::operator<<=(Party& otherParty){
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
