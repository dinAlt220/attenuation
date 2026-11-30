#include "DetectorConstruction.hh"
#include "SensitiveDetector.hh"
#include <G4SystemOfUnits.hh>
#include <G4PVReplica.hh>
#include <G4VisAttributes.hh>
#include <G4Colour.hh>
#include<G4Tubs.hh>
#include<G4SDManager.hh>
#include<G4VisAttributes.hh>
#include <G4Cons.hh>
#include <G4Orb.hh>
#include <G4EllipticalTube.hh>
#include <G4Transform3D.hh>
#include <G4Trd.hh>
#include <G4UnionSolid.hh>
#include <G4PropagatorInField.hh>
#include <G4UniformMagField.hh>
#include <G4Mag_UsualEqRhs.hh>
#include <G4HelixHeum.hh>
#include <G4MagIntegratorDriver.hh>
#include <G4ChordFinder.hh>
#include <G4FieldManager.hh>
#include <G4QuadrupoleMagField.hh>
#include <G4RotationMatrix.hh>
#include <G4GlobalMagFieldMessenger.hh>
#include <G4MagIntegratorStepper.hh>
#include <G4ClassicalRK4.hh>
#include <globals.hh>
#include <G4SubtractionSolid.hh>
#include <G4OpticalSurface.hh>
#include <G4LogicalBorderSurface.hh>
#include <G4LogicalSkinSurface.hh>
#include <G4SubtractionSolid.hh>
#include <G4UniformElectricField.hh>
#include <G4EqMagElectricField.hh>
#include <G4TransportationManager.hh>
#include "G4Sphere.hh"
#include <G4VSolid.hh>
#include "CADMesh.hh"
#include <iostream>
#include <vector>
#include <string>
#include "G4AutoDelete.hh"



using namespace std;

DetectorConstruction::DetectorConstruction() : G4VUserDetectorConstruction()
{

    G4double size = 5000*m;

    nist = G4NistManager::Instance();
    world_mat = nist->FindOrBuildMaterial("G4_Galactic");

    world = new G4Box("world", size/2, size/2, size/2);
    log_world = new G4LogicalVolume(world, world_mat, "world_log");
    phys_world = new G4PVPlacement(0, G4ThreeVector(), log_world, "1001", 0, false, 0);

}

DetectorConstruction::~DetectorConstruction()
{
    
    delete world;
    delete log_world;
    delete phys_world;

}


G4VPhysicalVolume* DetectorConstruction::Construct()
{


    G4String name, symbol;             //a=mass of a mole;
    G4double a, z, density;            //z=mean number of protons;  
    G4int ncomponents, natoms;



    density = 2.7 * g/cm3; 

    G4Material* EarthCrust = new G4Material("EarthCrust", density, 8);
    EarthCrust->AddElement(nist->FindOrBuildElement("O"),  0.4797);
    EarthCrust->AddElement(nist->FindOrBuildElement("Si"), 0.295);
    EarthCrust->AddElement(nist->FindOrBuildElement("Al"), 0.0805);
    EarthCrust->AddElement(nist->FindOrBuildElement("Fe"), 0.0465);
    EarthCrust->AddElement(nist->FindOrBuildElement("Ca"), 0.0296);
    EarthCrust->AddElement(nist->FindOrBuildElement("Na"), 0.0250);
    EarthCrust->AddElement(nist->FindOrBuildElement("K"),  0.0250);
    EarthCrust->AddElement(nist->FindOrBuildElement("Mg"), 0.0187);


    //печь

    G4Material *mat = nist->FindOrBuildMaterial("G4_Galactic");

    G4Box *solid = new G4Box("solid", 2500*m, 2500*m, 200*m);
    G4LogicalVolume *log_solid = new G4LogicalVolume(solid, EarthCrust, "log_solid");
    new G4PVPlacement(0, G4ThreeVector(0.0*m, 0.0*m, -200*m), log_solid,
                                                "solid", log_world, true, 0);



    log_world->SetVisAttributes (G4VisAttributes::GetInvisible());

    return phys_world;

}


void DetectorConstruction::ConstructSDandField()
{

}



