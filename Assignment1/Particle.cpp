#include "Particle.h"

Particle::Particle(std::string line)
         :pBest(NULL), vMax(1)
{
    line.erase(0,1);
    position= new Vector(line.substr(0, line.find(']')+1));

    line.erase(0,line.find('|')+1);
    velocity= new Vector(line.substr(0,line.find(']')+1));

    line.erase(0, line.find('|')+1); 
    w= position->fromStringToDouble(line.substr(0,line.find('|')));

    line.erase(0, line.find('|')+1);
    c1=position->fromStringToDouble(line.substr(0,line.find('|')));

    line.erase(0,line.find('|')+1);
    c2=position->fromStringToDouble(line.substr(0,line.find('|')));
}

Particle::Particle(const Particle &other){
    velocity=new Vector(*other.velocity);
    position= new Vector(*other.position);
    
    w= other.w;
    c1= other.c1;
    c2 = other.c2;
    vMax=other.vMax;
    if (other.pBest!=NULL)
        pBest=new Vector(*other.pBest);
    else 
        pBest=NULL;
}

Particle::~Particle(){
    if (position != NULL) delete position;
    if (velocity != NULL) delete velocity;
    if (pBest != NULL)  delete pBest;

}

void Particle::updateParticle(const Particle &gBest){

    for (int i=0; i<position->getSize(); i++){
        if (pBest!=NULL){
            velocity->getArray()[i]=w*(velocity->getArray()[i]) +c1*(pBest->getArray()[i]-position->getArray()[i])+c2*(gBest.getPosition().getArray()[i]-position->getArray()[i]);
        }else 
            velocity->getArray()[i]= w*(velocity->getArray()[i])+c2*(gBest.getPosition().getArray()[i]-position->getArray()[i]);

        if (velocity->getArray()[i]>vMax)
            velocity->getArray()[i]= vMax;
        else if(velocity->get(i)<(-1*vMax))
            velocity->getArray()[i]= -1*vMax;

        position->getArray()[i]= velocity->getArray()[i]+position->getArray()[i];
        
    }
}

const Vector& Particle::getPosition() const{
    return *this->position;
}

const Vector& Particle::getVelocity() const{
    return *this->velocity;
}

//need to do this one
const Vector* Particle::getPBest() const{
    return pBest;
}

void Particle::setVMax(double vMax){
    this->vMax=abs(vMax);
}

///////////Double check this one
double Particle::evaluate(const Function& function){
    double currentValue=function.evaluate(*position);
    double newval=0; 

    if (pBest!=NULL){
        currentValue=function.evaluate(*position);
        newval= function.evaluate(*pBest);
        if (currentValue<newval){
            delete pBest;
            pBest= new Vector(*position);
        }
    }else{
        pBest= new Vector(*position);
    }
    return (function.evaluate(*position));
}

bool Particle::equal(const Particle& other) const{
    return (other.position->equal(*position) && other.velocity->equal(*velocity));
}

double Particle::getW() const{
    return w;
}

double Particle::getC1() const{
    return c1;
}

double Particle::getC2() const{
    return c2;
}

double Particle::getVMax() const{
    return vMax;
}

