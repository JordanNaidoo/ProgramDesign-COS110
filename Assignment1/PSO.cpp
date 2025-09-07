#include "PSO.h"

PSO::PSO(std::string fileName){
    std::ifstream filePath(fileName.c_str());
    std::string line;
    numParticles=0;
    while (std::getline(filePath, line)){
        ++numParticles;
    }
    filePath.close();
    filePath.open(fileName.c_str());

    particles= new Particle*[numParticles];
    int i=0;
    while (std::getline(filePath, line)){
        particles[i++]= new Particle(line);
    }
    filePath.close();
}

PSO::~PSO(){
    if (particles){
        for (int i=0; i<numParticles; i++){
            delete particles[i];
        }
        delete [] particles;
        particles=NULL;
    }
}

const Particle& PSO::run(const Function& func){
    Particle* gBest(getBestParticle(func));
    for (int i=0; i<numParticles; i++){
        particles[i]->updateParticle(*gBest);
    }
    return *gBest;
}

Particle* PSO::getBestParticle(const Function& func) const{
    int i=0;
    for (int j=1; j<numParticles; j++){
        if (particles[j]->evaluate(func)<particles[i]->evaluate(func)) i=j;
    }
    return particles[i];
}

Particle** PSO::getParticles() const{
    return particles;
}

int PSO::getNumberOfParticles() const{
    return numParticles;
}

Particle* PSO::getParticle(int pos) const{
    if (pos<0||pos>=numParticles) return NULL;
    return particles[pos];
}

Particle** PSO::run(int numIterations, const Function& func){
    if (numIterations<0) return NULL;

    Particle** newparticles = new Particle*[numIterations]; 
    for (int i=0; i<numIterations; i++){
        newparticles[i]= new Particle(run(func));
    }
    return newparticles;
}

Particle* PSO::getParticle(const Vector& position) const{
    for (int i=0; i<numParticles; i++){
        if (particles[i]->getPosition().equal(position)==true) return particles[i];
    }
    return NULL;
}

int PSO::addParticle(const Particle& nParticle){
    ++numParticles;
    Particle** newarray= new Particle*[numParticles];
    for (int i=0; i<numParticles-1; i++){
        newarray[i] = new Particle(*particles[i]);
    }
    newarray[numParticles-1]= new Particle(nParticle);
    
    for (int i=0; i<numParticles-1; i++) delete particles[i];
    delete [] particles;
    particles= new Particle*[numParticles];

    for (int i=0; i<numParticles; i++){
        particles[i]= new Particle(*newarray[i]);
        delete newarray[i];
    }
    delete [] newarray;
    return numParticles-1;
}   

bool PSO::removeParticle(const Particle& particle){
    bool found=false;
    int count= 0;

    for (int i=0; i<numParticles; i++){
        if (particles[i]->equal(particle)==true){
            ++count;
            found=true;  
        } 
    }
    if (found==false) return false;
    numParticles=numParticles-count;
   
    Particle** newarray= new Particle*[numParticles];
    for (int i=0, j=0; i<(numParticles+count); i++){
        if (particles[i]->equal(particle)!=true){
            newarray[j++]= new Particle(*particles[i]);
        }
    }

    for (int i=0; i<numParticles+count; i++) delete particles[i];
    delete [] particles;

    particles=new Particle*[numParticles];
    for (int i=0; i<numParticles; i++){
        particles[i] =new Particle(*newarray[i]);
        delete newarray[i];
    } 
    delete [] newarray;
    return true;
    
}

bool PSO::removeParticle(const Vector& position){
    bool found=false;
    int count= 0;

    for (int i=0; i<numParticles; i++){
        if (particles[i]->getPosition().equal(position)==true){
            ++count;
            found=true;  
        } 
    }
    if (found==false) return false;
   
    numParticles= numParticles-count;
    Particle** newarray= new Particle*[numParticles];
    for (int i=0, j=0; i<(numParticles+count); i++){
        if (particles[i]->getPosition().equal(position)!=true){
            newarray[j++]= new Particle(*particles[i]);
        }
    }

    for (int i=0; i<numParticles+count; i++) delete particles[i];
    delete [] particles;

    particles=new Particle*[numParticles];
    for (int i=0; i<numParticles; i++){
        particles[i] =new Particle(*newarray[i]);
        delete newarray[i];
    } 
    delete [] newarray;
    return true;
}

bool PSO::removeParticle(int pos){
    if (pos<0 || pos>=numParticles) return false;

    Particle** newarray= new Particle*[--numParticles];
    for (int i=0,j=0; i<=numParticles; i++){
        if (i!=pos){
            newarray[j++]= new Particle(*particles[i]);
        }
    }

    for (int i=0; i<=numParticles; i++) delete particles[i];
    delete [] particles;

    particles= new Particle*[numParticles];
    for (int i=0; i<numParticles; i++){
        particles[i]= new Particle(*newarray[i]);
        delete newarray[i];
    }
    delete [] newarray;
    return true;
}

//////////Needs to be constant- fix
void PSO::setMaxV(const double v){
    for (int i=0; i<numParticles; i++){
        particles[i]->setVMax(v);
    }
}

