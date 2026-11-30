#include<G4VSensitiveDetector.hh>
#include <G4SystemOfUnits.hh>
#include <stdio.h>
#include <string>
#include <G4NistManager.hh>
#include <G4Material.hh>

using namespace std;

class SensitiveDetector : public G4VSensitiveDetector{

    public:

        SensitiveDetector(G4String);
        ~SensitiveDetector();

	   string volume_name;
       double num_mu = 0;

       G4int evID = 0;

       double x1 = 0;
       double y1 = 0;
       double z1 = 0;

       double x2 = 0;
       double y2 = 0;
       double z2 = 0;

       int flag = 0;
       double kinEnergyS;

       string jobid;


        G4bool ProcessHits(G4Step *step, G4TouchableHistory*);

};
