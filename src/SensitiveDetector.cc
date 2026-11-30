#include "SensitiveDetector.hh"
#include <G4Step.hh>
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <G4SystemOfUnits.hh>
#include <thread>
#include <mutex>
#include "Randomize.hh"
#include "G4RunManager.hh"
#include <random>


using namespace std;


static G4String currentFilename;
static bool filenameInitialized = false;



SensitiveDetector::SensitiveDetector(G4String name) : G4VSensitiveDetector(name)
{

	jobid = getenv("PBS_JOBID") ? getenv("PBS_JOBID") : "local";
}

G4bool SensitiveDetector::ProcessHits(G4Step *step, G4TouchableHistory*)
{


	G4StepPoint* point1 = step->GetPreStepPoint();
	G4ThreeVector pos1 = point1->GetPosition();

	const G4AffineTransform transformation1 = point1->GetTouchable()->GetHistory()->GetTopTransform();
	G4ThreeVector localPosition1 = transformation1.TransformPoint(pos1);

	double z = localPosition1.z()/m;


	G4String p_name = step->GetTrack()->GetDynamicParticle()->GetDefinition()->GetParticleName();
	evID = G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID();


	G4StepPoint* prePoint = step->GetPreStepPoint();
	G4TouchableHandle touch1 = prePoint->GetTouchableHandle();
	G4VPhysicalVolume* volume = touch1->GetVolume();
	G4String vname = volume->GetName();


	G4Track* track = step->GetTrack(); 
	G4ThreeVector momentum = track->GetMomentumDirection(); 
	double cx = momentum.x();
	double cy = momentum.y();
	double cz = momentum.z();


	int theta = acos(-cz) * 180.0 / M_PI;

	double phi_rad = atan2(cy, cx);
	if (phi_rad < 0) 
	{
		phi_rad = phi_rad + 2.0 * M_PI;        
	}
	int phi = phi_rad * 180.0 / M_PI;


	if (p_name == "mu-" and vname.find("det_") == 0)
	{

		currentFilename = "data_angles_" + jobid + ".txt";
		ofstream file1(currentFilename, ios::app);

		file1 << theta << "\t" << phi << "\t" << 400 - (z + 200) << endl;

	}
 
    return true;

}

SensitiveDetector::~SensitiveDetector()
{
}
