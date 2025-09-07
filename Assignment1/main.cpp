#include <iostream>
#include <string>
#include <fstream>

#include "Function.h"
#include "Vector.h"
#include "Particle.h"
#include "PSO.h"
#include "SwarmGenerator.h"

using namespace std;

void studentExample(){
    SwarmGenerationProperties sgp;
    defaultSettings(sgp);
    toFile("studentExample.txt", generateSwarm(sgp, 110));
    PSO* pso1 = new PSO("studentExample.txt");
    pso1->setMaxV(10);
    cout << "Population" << endl;
    for(int i=0; i < 10; i++){
        cout << "Particle " << i << ": "<< pso1->getParticle(i)->toString() << endl;
    }
    cout << "Manual Loop" << endl;
    for(int i=0; i < 20; i++){
        cout << "Generation " << i << endl;
        Particle best = pso1->run(Function());
        for(int j=0; j < 10; j++){
            cout << "\tParticle " << j << ": " << pso1->getParticles()[j]->toString() << endl;
        }
        cout << "Best particle: " << best.toString() << endl;
        cout << endl;
    }
    delete pso1;
    pso1 = new PSO("studentExample.txt");
    pso1->setMaxV(10);
    Particle** results = pso1->run(20, Function());
    for(int i=0; i < 20; i++){
        cout << "Generation " << i << " best particle: " << results[i]->toString() << endl;
        delete results[i];
    }
    delete [] results;
    delete pso1;
}

int main(int argc, char const *argv[])
{
    studentExample();
    cout<<"Vector testing/////////////////////////////////////"<<endl;
    std::string input="[0.1,33.4,4.132]";
    Vector vec(input);
    std::cout<<vec.toString()<<endl;
    double array[3];
    array[0]=4;
    array[1]=5;
    array[2]=6;
    Vector vec2(array,3);
    std::cout<<vec2.toString()<<std::endl;
    Vector vec3(vec);
    cout<<vec3.toString()<<endl;
    cout<<vec3.getSize();
    cout<<vec3.getArray();
    cout<<vec3.get(2)<<endl;
    cout<<vec.equal(vec3)<<endl;
    cout<<"////////////////////////////////////// \nPSO testing:"<<endl;


    Particle par("|[9,75.0096]|[0.89573,0.449232]|0.413716|0.251389|0.381295|");
    Particle par2("|[7,-83.8978]|[0.93823,0.963298]|0.122525|0.340108|69420|");
    
    
    PSO particles("studentExample.txt");
    std::cout<<particles.getNumberOfParticles()<<std::endl;
    particles.addParticle(par2);
    particles.addParticle(par);
    std::cout<<particles.getNumberOfParticles()<<std::endl;
    std::cout<<particles.removeParticle(par)<<endl;
    cout<<particles.removeParticle(3)<<endl;
    cout<<particles.removeParticle(par2.getPosition())<<endl;
    std::cout<<particles.getNumberOfParticles()<<std::endl;
    particles.setMaxV(5);
    for (int i=0; i<particles.getNumberOfParticles(); i++){
        std::cout<< particles.getParticles()[i]->toString()<<"VMax: "<<particles.getParticles()[i]->getVMax()<<std::endl;
    }

   
}
