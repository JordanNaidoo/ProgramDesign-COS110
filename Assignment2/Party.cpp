#include "Party.h"
#include "Player.h"

Party::Party(){
    numMembers=0;
    members=NULL;
}

Party::Party(const Player& player){
    numMembers=1;
    members= new Player*[1];
    members[0]= player.clone();
}

Party::Party(const Party& other){
    numMembers=other.numMembers;
    members= new Player*[numMembers];
    for (int i=0; i<numMembers; i++) 
        members[i]= other.members[i]->clone();
}

Party& Party::operator=(const Party& other){
    if (this==&other) return *this;

    for (int i=0; i<numMembers; i++) delete members[i];
    delete [] members;

    numMembers=other.numMembers;
    members= new Player*[numMembers];
    for (int i=0; i<numMembers; i++)
        members[i]= other.members[i]->clone();

    return *this;
}
// 
Party::~Party(){
    for (int i=0; i<numMembers; i++) delete members[i];
    delete [] members;
}

std::ostream& operator<<(std::ostream& os, const Party& party){
    for (int i=0; i<party.numMembers;i++){
        os << *party.members[i];
        if (i<party.numMembers-1) os<<'\n';
    }
    return os;
}

int Party::getNumMembers() const{
    return numMembers;
}

Player* Party::operator[](int index) const{
    if (index<0 || index>=numMembers) return NULL;
    return members[index];
}

Player* Party::operator[](int index) {
    if (index<0 || index>=numMembers) return NULL;
    return members[index];
}

Party Party::operator+(Player& player) const{
    Party newp(*this); 
    Player** temp = new Player*[newp.numMembers+1]; 
    for (int i=0; i<newp.numMembers; i++)
        temp[i]= newp.members[i];
    temp[newp.numMembers] = player.clone();

    ++newp.numMembers;
    delete [] newp.members;
    newp.members=temp;
    return newp;
}

Party& Party::operator+=(Player& player){
    Player** temp = new Player*[numMembers+1]; 
    for (int i=0; i<numMembers; i++)
        temp[i]= members[i];
    temp[numMembers] = player.clone();

    ++numMembers;
    delete [] members;
    members=temp;
    return *this;
}

/////////////need to
Party Party::operator-(int index) const{
    Party temp(*this);
   if (index>=0 && index<temp.numMembers){
        Player** newmembers= new Player*[temp.numMembers-1];
        for (int i=0,j=0; i<temp.getNumMembers(); i++){
            if (i!=index)
                newmembers[j++]=temp.members[i];
        }
        delete temp.members[index];
        delete [] temp.members;
        temp.members=newmembers;
        --temp.numMembers;
    }

    return temp;
}

Party& Party::operator-=(int index){
    if (index>=0 && index<numMembers){
        Player** newmembers= new Player*[numMembers-1];
        for (int i=0,j=0; i<getNumMembers(); i++){
            if (i!=index)
                newmembers[j++]=members[i];
        }
        delete members[index];
        delete [] members;
        members=newmembers;
        --numMembers;
    }

    return *this;
}

Party Party::operator>>(const Party& otherParty) const{
    Party temp(*this);
    for (int i=0; i<numMembers; i++) *temp.members[i] >> otherParty;
    return temp;
}

Party& Party::operator>>=(Party& otherParty){
    for (int i=0; i<numMembers; i++) *members[i] >>= otherParty;
    return *this;
}

Party Party::operator<<(const Party& otherParty) const{
    Party temp(*this);
    for (int i=0; i<numMembers; i++) *temp.members[i] << otherParty;
    return temp;
}

Party& Party::operator<<=(Party& otherParty){
    for (int i=0; i<numMembers; i++) members[i]->operator<<=(otherParty);
    return *this;
}