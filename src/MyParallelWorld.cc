#include "MyParallelWorld.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"
#include "G4Box.hh"
#include "G4PVPlacement.hh"
#include "SensitiveDetector.hh"
#include <G4SystemOfUnits.hh>
#include<G4SDManager.hh>
#include <G4NistManager.hh>
#include <G4PVReplica.hh>
#include "G4VSolid.hh"
#include "G4Sphere.hh"
#include "G4SubtractionSolid.hh"
#include <G4Tubs.hh>
#include <G4VisAttributes.hh>
using namespace std;


MyParallelWorld::MyParallelWorld(G4String worldName):G4VUserParallelWorld(worldName)
{


}
MyParallelWorld::~MyParallelWorld()
{
    
}


void MyParallelWorld::Construct()
{
    G4VPhysicalVolume* ghostWorld = GetWorld();
    G4LogicalVolume* worldLogical = ghostWorld->GetLogicalVolume();

    // int D = 0;

    // for (G4int i = 0; i < 100; i++)
    // {
    //     for (G4int j = 0; j < 100; j++)
    //     {
    //         G4double x = i*m;
    //         G4double y = j*m;


    //         G4Tubs* solid_d = new G4Tubs("solid_det_" + std::to_string(i), 0*mm, (37.5)*mm, 200*m, 0*deg, 360*deg);
    //         log_det[i] = new G4LogicalVolume(solid_d, 0, "log_det_" + std::to_string(D));
    //         new G4PVPlacement(0, G4ThreeVector(x, y, -200*m), log_det[i],
    //                   "det_" + std::to_string(i), worldLogical, false, 0);

    //         D++;

    //     }


    // }


    int D = 0;

    for (G4int i = 0; i < 400; i++)
    {

        G4Tubs* solid_d = new G4Tubs("solid_det_" + std::to_string(i), 0*m, 100*m, 0.05*mm, 0*deg, 360*deg);
        log_det[i] = new G4LogicalVolume(solid_d, 0, "log_det_" + std::to_string(D));
        new G4PVPlacement(0, G4ThreeVector(0, 0, (-0.0001 - i)*m), log_det[i],
                  "det_" + std::to_string(i), worldLogical, false, 0);

        D++;

        


    }



    worldLogical->SetVisAttributes (G4VisAttributes::GetInvisible());



}



void MyParallelWorld::ConstructSD()
{

    G4SDManager* SDman = G4SDManager::GetSDMpointer();

    for (G4int i = 0; i < 10000; i++)
    {
        SensitiveDetector *det = new SensitiveDetector("detector_" + std::to_string(i));
        SDman->AddNewDetector(det);
        SetSensitiveDetector("log_det_" + std::to_string(i), det);
    }

}