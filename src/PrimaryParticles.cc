#include "PrimaryParticles.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"
#include "Randomize.hh"
#include "time.h"
#include "G4Geantino.hh"
#include "G4IonTable.hh"
#include "G4ChargedGeantino.hh"
#include "G4NuclideTable.hh"
#include "G4VIsotopeTable.hh"
#include "G4Ions.hh"
#include "vector"
#include "string"
#include <fstream>
#include <iostream>
#include <vector>
#include "Randomize.hh"

using namespace std;




PrimaryParticles::PrimaryParticles(){

    G4int nofParticles = 1;
    fParticleGun = new G4ParticleGun(nofParticles);

    auto particleDefinition
    = G4ParticleTable::GetParticleTable()->FindParticle("mu-");
    fParticleGun->SetParticleDefinition(particleDefinition);


    double R = 250000;
    double cut_E = 0.0;
    gen = new Generator(R, cut_E);

    jobid_p = getenv("PBS_JOBID") ? getenv("PBS_JOBID") : "local";


}


void PrimaryParticles::GeneratePrimaries(G4Event* event){


    G4int seed = clock(  );
    G4double a = -(1000000)+2*1000000*G4UniformRand();
    int par = G4Threading::G4GetThreadId() + a;
    G4Random::setTheSeed( seed, par);

    ac = ac + 1;

    if (ac == 10000*n){
        n++;
        ofstream file("time_" + jobid_p + ".txt", ios::app);
        file << "time " << time << endl;
        file << "ac" << ac << endl;

    }


    
    // if (ac % 100 == 0) {
    //     G4cout << ac << G4endl;
    // }

    

    vec_dir = gen->get_dir();
    double E = gen->get_E();
    time = gen->get_time();

//	cout << E << endl;  

    vec_pos = gen->get_pos();

    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(vec_dir[0], vec_dir[1], vec_dir[2]));
    fParticleGun->SetParticleEnergy(E*GeV);
    fParticleGun->SetParticlePosition(G4ThreeVector(vec_pos[0]*cm, vec_pos[1]*cm, 0*m));
    fParticleGun->GeneratePrimaryVertex(event); 


}



PrimaryParticles::~PrimaryParticles(){

    delete fParticleGun;

}
