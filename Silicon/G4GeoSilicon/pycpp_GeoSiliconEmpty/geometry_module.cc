//After you have modified this file as needed for your project you can remove this line and commit <NOCOMMIT>

/////////////////////////////////////////
// Declaration of our geometry module: //
/////////////////////////////////////////

#include "G4Interfaces/GeoConstructPyExport.hh"

class GeoSiliconEmpty : public G4Interfaces::GeoConstructBase
{
public:
  GeoSiliconEmpty();
  virtual ~GeoSiliconEmpty(){}
  virtual G4VPhysicalVolume* Construct();
  //(add more member functions and data here if needed)
};

PYTHON_MODULE( mod ) { GeoConstructPyExport::exportGeo<GeoSiliconEmpty>(mod,"GeoSiliconEmpty"); }

////////////////////////////////////////////
// Implementation of our geometry module: //
////////////////////////////////////////////

#include "G4Box.hh"
#include "G4Orb.hh"

//As an example, we put a spherical sample in front of a box representing a
//detector tube (using the Griff analysis to look for positions where neutrons
//enter the detector).

GeoSiliconEmpty::GeoSiliconEmpty()
  : GeoConstructBase("G4GeoSiliconEmpty/GeoSiliconEmpty")
{
  //Note: It is possible and easy (but done done here to keep the example
  //      simple) to impose constraints on parameter ranges, etc., making sure
  //      the geometry will only be build with sensible parameters. For
  //      instance, one should not put the sample radius larger than the
  //      detector-sample distance.
}

G4VPhysicalVolume* GeoSiliconEmpty::Construct()
{
  auto mat_vacuum = getMaterial("Vacuum");

  //Notice that materials are created above via the NamedMaterialProvider. Avoid
  //the temptation to instead create your own G4Material instances in the code,
  //since it invites bugs and reduces flexibility, reusability and readability!
  //
  //Find more info at: https://confluence.esss.lu.se/display/DG/NamedMaterials

  //World volume (must be big enough for the sample and detector to fit inside):
  // const double dz_world = 1.001 * (std::abs<double>(_posz)+sample_radius+det_depth+det_sample_dist);
  // const double dxy_world = 1.001 * std::max<double>(0.5*det_size,sample_radius);
  auto worldvols = place(new G4Box("World", 0.001*Units::m, 0.001*Units::m, 0.001*Units::m),mat_vacuum,0);
  

  //Sample:

  //Detector:
  // place(new G4Box("Detector",0.5*det_size,0.5*det_size,0.5*det_depth),mat_det,
        // 0,0,sample_posz+det_sample_dist+0.5*det_depth,lvWorld,RED);

  //Note that we added visualisation colours for volumes above. Other colours
  //include BLUE, GREEN, ORANGE, CYAN, PURPLE, SILVER, GOLD, WHITE, BROWN, ...

  return worldvols.physvol;
}
