#include "GriffAnaUtils/All.hh"
#include "Units/Units.hh"
#include "Utils/ArrayMath.hh"
#include "SimpleHists/HistCollection.hh"
#include <iostream>
#include <cstdlib>
#include <math.h>
//Griff analysis. See https://confluence.esss.lu.se/display/DG/Griff for more info.
int main(int argc,char**argv) {
  GriffDataReader dr(argc,argv);
  GriffAnaUtils::SegmentIterator diode(&dr);
  diode.addFilter(new GriffAnaUtils::SegmentFilter_Volume("Diode"));
  dr.setup()->dump();

  if (dr.setup()->geo().getName()!="G4GeoSilicon/GeoSilicon")
    return 1;
  ///////////////////Printing info//////////////////////
  // auto energy_init = 200;
  auto energy_init= dr.setup()->gen().getParameterDouble("energy_MeV");
  // auto energy_init= 5;
  const std::string particle_type= dr.setup()->gen().getParameterString("particle_type");
  // const std::string particle_type= "Neutron_reactor";
  std::cout<< "The generator shooted " << particle_type <<" of the energy "<< energy_init << "MeV ."<<std::endl;
  // GriffAnaUtils::TrackIterator neutrons(&dr); 
  // neutrons.addFilter(new GriffAnaUtils::TrackFilter_PDGCode(2112)); //PDGCode for neutrons
  auto descendantFilter = new GriffAnaUtils::TrackFilter_Descendant();
   // descendantFilter->setNegated();
  GriffAnaUtils::TrackIterator descendant(&dr);
  descendant.addFilter(descendantFilter);
  //////////////////////Filter primary particles////////////////////////////////////
  GriffAnaUtils::TrackIterator primary_particles(&dr);
  primary_particles.addFilter(new GriffAnaUtils::TrackFilter_Primary());
  //Book histograms (see https://confluence.esss.lu.se/display/DG/SimpleHists for more info):
  SimpleHists::HistCollection hc;
  auto nbins = 1048;
  //hadElastic, protonInelastic, CoulombScat
  ////////////////Atomic number/////////////////////
  // auto h_e_dep_NIEL = hc.book1D("Edep_NIEL_"+particle_type ,nbins, 0, 2*energy_init*1000000, "Primary_"+particle_type);
  auto h_NIEL = hc.book1D("Primary_NIEL", nbins, 0, 2*energy_init*1000000, "Primary_NIEL");
  auto h_primary = hc.book1D("Primary_"+particle_type , nbins, 0, 2*energy_init*1000000, "Primary_"+particle_type);
  h_primary ->setXLabel("Energy [MeV]");
  h_primary ->setYLabel("Number of incident " + particle_type + "s");
  // energy_init=pow(10,9)*72;
  auto h_PKA_atomic_number = hc.book1D("Atomic_number_PKA",32, 0, 32, "Atomic_number__PKA");
  h_PKA_atomic_number ->setXLabel("Proton number Z");
  h_PKA_atomic_number ->setYLabel("Number of particles created");
  auto h_PKA_atomic_number_Coulomb = hc.book1D("Atomic_number_PKA_Coulomb",32, 0, 32, "Atomic_number_PKA_Coulomb");
  h_PKA_atomic_number_Coulomb ->setXLabel("Proton number Z");
  h_PKA_atomic_number_Coulomb ->setYLabel("Number of particles created");
  auto h_PKA_atomic_number_Elastic = hc.book1D("Atomic_number_PKA_Elastic",32, 0, 32, "Atomic_number_PKA_Elastic");
  h_PKA_atomic_number_Elastic ->setXLabel("Proton number Z");
  h_PKA_atomic_number_Elastic ->setYLabel("Number of particles created");
  auto h_PKA_atomic_number_Inelastic = hc.book1D("Atomic_number_PKA_Inelastic",32, 0, 32, "Atomic_number_PKA_Inelastic");
  h_PKA_atomic_number_Inelastic ->setXLabel("Proton number Z");
  h_PKA_atomic_number_Inelastic ->setYLabel("Number of particles created");
  ////////////////Recoils/////////////////////
 auto h_primary_recoil = hc.book1D("Recoil_spectra_PKA", nbins, 0, 2*energy_init*1000000, "Recoil_spectra_PKA");
 h_primary_recoil -> setXLabel("Energy [meV]");
 h_primary_recoil -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_recoil_Coulomb_first_gen = hc.book1D("Recoil_spectra_Coulomb_first_gen", nbins, 0,200000, "Recoil_spectra_Coulomb_first_gen");
  h_recoil_Coulomb_first_gen -> setXLabel("Energy [eV]");
  h_recoil_Coulomb_first_gen -> setYLabel("Frequency [PKA-1 eV-1]");
auto h_recoil_Coulomb_second_gen = hc.book1D("Recoil_spectra_Coulomb_second_gen", nbins, 0,200000, "Recoil_spectra_Coulomb_second_gen");
  h_recoil_Coulomb_second_gen -> setXLabel("Energy [meV]");
  h_recoil_Coulomb_second_gen -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_primary_recoil_Coulomb_part = hc.book1D("Recoil_spectra_PKA_Coulomb_part", nbins, 0,2*energy_init*1000000, "Recoil_spectra_Coulomb_part");
 h_primary_recoil_Coulomb_part -> setXLabel("Energy [meV]");
 h_primary_recoil_Coulomb_part -> setYLabel("Frequency [PKA-1 meV-1]");

 auto h_primary_recoil_Coulomb_NIEL = hc.book1D("Recoil_spectra_PKA_Coulomb_NIEL", nbins, 0,2*energy_init*1000000, "Recoil_spectra_Coulomb_NIEL");
 h_primary_recoil_Coulomb_NIEL -> setXLabel("Energy [meV]");
 h_primary_recoil_Coulomb_NIEL -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_primary_recoil_Elastic = hc.book1D("Recoil_spectra_PKA_Elastic", nbins, 0, 2*energy_init*1000000, "Recoil_spectra_PKA_Elastic");
 h_primary_recoil_Elastic -> setXLabel("Energy [meV]");
 h_primary_recoil_Elastic -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_primary_recoil_Elastic_NIEL = hc.book1D("Recoil_spectra_PKA_Elastic_NIEL", nbins, 0, 2*energy_init*1000000, "Recoil_spectra_PKA_Elastic_NIEL");
 h_primary_recoil_Elastic_NIEL -> setXLabel("Energy [meV]");
 h_primary_recoil_Elastic_NIEL -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_primary_recoil_Inelastic = hc.book1D("Recoil_spectra_PKA_Inelastic", nbins, 0, 2*energy_init*1000000, "Recoil_spectra_PKA_Inelastic");
 h_primary_recoil_Inelastic -> setXLabel("Energy [meV]");
 h_primary_recoil_Inelastic -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_primary_recoil_Inelastic_NIEL = hc.book1D("Recoil_spectra_PKA_Inelastic_NIEL", nbins, 0, 2*energy_init*1000000, "Recoil_spectra_PKA_Inelastic_NIEL");
 h_primary_recoil_Inelastic_NIEL -> setXLabel("Energy [meV]");
 h_primary_recoil_Inelastic_NIEL -> setYLabel("Frequency [PKA-1 meV-1]");
auto h_IN_neutron = hc.book1D("Inelastic_neutron", nbins, 0, 1.1*energy_init*1000000, "Inelastic_neutron");
auto h_IN_electron = hc.book1D("Inelastic_electron", nbins, 0, 1.1*energy_init*1000000, "Inelastic_electron");
auto h_IN_proton = hc.book1D("Inelastic_proton", nbins, 0, 1.1*energy_init*1000000, "Inelastic_proton");
 auto h_IN_hydrogen = hc.book1D("Inelastic_hydrogen", nbins, 0, 1.1*energy_init*1000000, "Inelastic_hydrogen");
 auto h_IN_hydrogen_high = hc.book1D("Inelastic_hydrogen_high", nbins, 0, 1.1*energy_init*1000000, "Inelastic_hydrogen_high");
  auto h_IN_hydrogen_low = hc.book1D("Inelastic_hydrogen_low", nbins, 0, 1.1*energy_init*1000000, "Inelastic_hydrogen_low");
 auto h_IN_helium = hc.book1D("Inelastic_helium", nbins, 0, 1.1*energy_init*1000000, "Inelastic_helium");
 auto h_IN_lithium = hc.book1D("Inelastic_lithium", nbins, 0, 1.1*energy_init*1000000, "Inelastic_lithium");
 auto h_IN_beryllium = hc.book1D("Inelastic_beryllium", nbins, 0, 1.1*energy_init*1000000, "Inelastic_beryllium");
 auto h_IN_boron = hc.book1D("Inelastic_boron", nbins, 0, 1.1*energy_init*1000000, "Inelastic_boron");
 auto h_IN_carbon = hc.book1D("Inelastic_carbon", nbins, 0, 1.1*energy_init*1000000, "Inelastic_carbon");
 auto h_IN_nitrogen = hc.book1D("Inelastic_nitrogen", nbins, 0, 1.1*energy_init*1000000, "Inelastic_nitrogen");
 auto h_IN_oxygen = hc.book1D("Inelastic_oxygen", nbins, 0, 1.1*energy_init*1000000, "Inelastic_oxygen");
 auto h_IN_fluor = hc.book1D("Inelastic_fluor", nbins, 0, 1.1*energy_init*1000000, "Inelastic_fluor");
 auto h_IN_neon = hc.book1D("Inelastic_neon", nbins, 0, 1.1*energy_init*1000000, "Inelastic_neon");
 auto h_IN_sodium = hc.book1D("Inelastic_sodium", nbins, 0, 1.1*energy_init*1000000, "Inelastic_sodium");
 auto h_IN_magnesium = hc.book1D("Inelastic_magnesium", nbins, 0, 1.1*energy_init*1000000, "Inelastic_magnesium");
 auto h_IN_alumminium = hc.book1D("Inelastic_alumminium", nbins, 0, 1.1*energy_init*1000000, "Inelastic_alumminium");
 auto h_IN_silicon = hc.book1D("Inelastic_silicon", nbins, 0, 1.1*energy_init*1000000, "Inelastic_silicon");
auto h_IN_phosphorus = hc.book1D("Inelastic_phosphorus", nbins, 0, 1.1*energy_init*1000000, "Inelastic_phosphorus");
 auto h_recoil_PKA_high_Z = hc.book1D("Recoil_spectra_high_Z", nbins, 0, 1.1*energy_init*1000000, "Recoil_spectra_high_Z");
 h_recoil_PKA_high_Z -> setXLabel("Energy [meV]");
 h_recoil_PKA_high_Z -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_recoil_PKA_low_Z = hc.book1D("Recoil_spectra_low_Z", nbins, 0, 1.1*energy_init*1000000, "Recoil_spectra_low_Z");
 h_recoil_PKA_low_Z -> setXLabel("Energy [meV]");
 h_recoil_PKA_low_Z -> setYLabel("Frequency [PKA-1 meV-1]");
 std::string type=" ";
 std::vector<float> Z;
 std::vector<int> Event_name;
 std::vector<float> X;
 std::vector<float> Y;
 std::vector<float> cosZ;
 std::vector<float> cosY;
 std::vector<float> cosX;
 std::vector<float> Energy;
 std::vector<int> Element;
 std::ofstream ofs;
 int event_no=0;
 auto file = particle_type+"_"+std::to_string(energy_init)+"_MeV";
 ofs.open(file+".dat", std::ofstream::out | std::ofstream::trunc);
 ofs.close();
 ofs.open(file+".dat", std::fstream::app);
 int Event_number_old=0;
 int Event_number=0;
 auto FirstHydrogen = 1;
 while (dr.loopEvents()) {
    h_primary->fill(energy_init);
    for (auto primary_recoil = dr.trackBegin();primary_recoil!=dr.trackEnd();++primary_recoil) {
      double edep_tot = 0;
      while (auto segment = diode.next()){
        edep_tot += segment->eDepNonIonising();
      }
      if (edep_tot>0){
        h_NIEL->fill((edep_tot/Units::eV));}
      //if (!primary_recoil->isPrimary() && (primary_recoil -> startEKin()*1000 > 0.021)) {
      if (!primary_recoil->isPrimary()) {
        if (primary_recoil->atomicNumber() > 1 || primary_recoil->pdgCode()==2212) {  // line that defines the conditions for which the recoils are saved for subsequent TRIM simulation
            Event_number=dr.eventNumber();
          if (Event_number!=Event_number_old){
                                            event_no+=1;
                                            Event_number_old=Event_number;
                                             FirstHydrogen = 1;}
        Energy.push_back(primary_recoil -> firstStep()->preEKin()/Units::eV);
        // Z for SRIM is X
        auto z=(primary_recoil-> firstStep()-> preGlobalZ()/Units::um*10000);
        z=z+500000;
        X.push_back(z);
        Z.push_back(primary_recoil-> firstStep()-> preGlobalX()/Units::um*10000);
        Y.push_back(primary_recoil-> firstStep()-> preGlobalY()/Units::um*10000);
        auto dir = primary_recoil -> firstStep() -> preMomentumArray();
        //double r2 = dir[0]*dir[0]+dir[1]*dir[1]+dir[2]*dir[2];
        //std::cout<<dir[0] << " " << dir[1] << " " << dir[2] << " "<< std::endl;
        //calculate the direction cosines
        double cosz=std::cos(dir[2]*(M_PI/180));
        double cosx=std::cos(dir[0]*(M_PI/180));
        double cosy=std::cos(dir[1]*(M_PI/180));
        cosZ.push_back(cosx);
        cosX.push_back(cosz);
        cosY.push_back(cosy);
        Element.push_back(primary_recoil -> atomicNumber());
        Event_name.push_back(event_no);}
   // printf ("Neutron daughter info %s %f keV %s atomic number %d \n",
   // primary_recoil -> pdgNameCStr(),primary_recoil->startEKin()/Units::keV,primary_recoil->creatorProcessCStr(),primary_recoil->atomicNumber());
   // printf("Found event %i/%i [ntrks=%i] ===========================================\n",
          // dr.runNumber(),dr.eventNumber(),dr.nTracks());
         if (primary_recoil->atomicNumber() == 14 or primary_recoil->atomicNumber() == 13 or primary_recoil->atomicNumber() == 12){
           h_recoil_PKA_high_Z ->fill(primary_recoil->startEKin()/Units::eV); }else if(primary_recoil->startEKin()*1000>0.000 && (primary_recoil->atomicNumber()<8 and primary_recoil->atomicNumber()>0)){
           h_recoil_PKA_low_Z ->fill((primary_recoil->startEKin()/Units::eV));}
         if(primary_recoil -> atomicNumber()>0){h_primary_recoil -> fill((primary_recoil->startEKin()/Units::eV));
         h_PKA_atomic_number -> fill(primary_recoil->atomicNumber());
         
         //printf ("PKA info %s %f keV %s atomic number %d \n",
         //primary_recoil -> pdgNameCStr(),primary_recoil->startEKin()/Units::keV,primary_recoil->creatorProcessCStr(),primary_recoil->atomicNumber());
         }
      //   printf("Found event %i/%i [ntrks=%i] ===========================================\n",
      //  dr.runNumber(),dr.eventNumber(),dr.nTracks());
      //   printf("Parent info %s \n", primary_recoil->getParent()->pdgNameCStr());
        if(primary_recoil->getParent() && primary_recoil -> creatorProcess() == "CoulombScat" && primary_recoil->getParent()->isPrimary()){
         // if(primary_recoil -> creatorProcess() == "CoulombScat"){
           type="Coulomb";
           h_PKA_atomic_number_Coulomb -> fill( primary_recoil -> atomicNumber());
           h_recoil_Coulomb_first_gen ->fill(primary_recoil->startEKin()/Units::eV);
           if (primary_recoil -> startEKin()*1000 > 0.000){
             h_primary_recoil_Coulomb_part -> fill((primary_recoil -> startEKin()/Units::eV));}
           //h_primary_recoil_Coulomb->fill((primary_recoil -> startEKin()/Units::eV));
         } 
         else if (primary_recoil -> creatorProcess() == "CoulombScat" ){
          h_recoil_Coulomb_second_gen ->fill(primary_recoil->startEKin()/Units::eV);
          h_PKA_atomic_number_Coulomb -> fill( primary_recoil -> atomicNumber());
         }
         else if (primary_recoil -> creatorProcess() == "protonInelastic" || primary_recoil -> creatorProcess() == "neutronInelastic"){
           type="Inelastic";
            if (primary_recoil->pdgCode()==2112){h_IN_neutron -> fill(primary_recoil->startEKin()/Units::eV);};
            if (primary_recoil->pdgCode()==2212){h_IN_proton -> fill(primary_recoil->startEKin()/Units::eV);};
            if (primary_recoil->pdgCode()==-11){h_IN_electron -> fill(primary_recoil->startEKin()/Units::eV);};
          // printf("Neutron daughter info %s %s %f keV atomic number %d \n",
          //  primary_recoil->pdgNameCStr(),primary_recoil->creatorProcessCStr(),primary_recoil->startEKin()/Units::keV,primary_recoil->atomicNumber());
           if (primary_recoil-> atomicNumber() > 1){h_PKA_atomic_number_Inelastic -> fill(primary_recoil->atomicNumber());};
           if( primary_recoil->atomicNumber() == 1 && primary_recoil->pdgCode()==2212){
                        if (FirstHydrogen == 1){
              h_IN_hydrogen_high->fill(primary_recoil->startEKin()/Units::eV);
              FirstHydrogen = 0;
            } else {
              h_IN_hydrogen_low->fill(primary_recoil->startEKin()/Units::eV);
              }
            h_IN_hydrogen->fill((primary_recoil->startEKin()/Units::eV)); } else if( primary_recoil->atomicNumber()==2 ){h_IN_helium->fill((primary_recoil->startEKin()/Units::eV)); }
           else if( primary_recoil->atomicNumber()==3 ){h_IN_lithium->fill((primary_recoil->startEKin()/Units::eV)); } else if( primary_recoil->atomicNumber()==4 ){h_IN_beryllium->fill((primary_recoil->startEKin()/Units::eV)); }
           else if( primary_recoil->atomicNumber()==5 ){h_IN_boron->fill((primary_recoil->startEKin()/Units::eV)); } else if( primary_recoil->atomicNumber()==6 ){h_IN_carbon->fill((primary_recoil->startEKin()/Units::eV)); }
           else if( primary_recoil->atomicNumber()==7 ){h_IN_nitrogen->fill((primary_recoil->startEKin()/Units::eV)); } else if( primary_recoil->atomicNumber()==8 ){h_IN_oxygen->fill((primary_recoil->startEKin()/Units::eV)); }
           else if( primary_recoil->atomicNumber()==9 ){h_IN_fluor->fill((primary_recoil->startEKin()/Units::eV)); } else if( primary_recoil->atomicNumber()==10 ){h_IN_neon->fill((primary_recoil->startEKin()/Units::eV)); }
           else if( primary_recoil->atomicNumber()==11 ){h_IN_sodium->fill((primary_recoil->startEKin()/Units::eV)); } else if( primary_recoil->atomicNumber()==12 ){h_IN_magnesium->fill((primary_recoil->startEKin()/Units::eV)); }
           else if( primary_recoil->atomicNumber()==13 ){h_IN_alumminium->fill((primary_recoil->startEKin()/Units::eV)); } else if( primary_recoil->atomicNumber()==14 ){h_IN_silicon->fill((primary_recoil->startEKin()/Units::eV)); }
           else if( primary_recoil->atomicNumber()==15 ){h_IN_phosphorus->fill((primary_recoil->startEKin()/Units::eV)); }
           h_primary_recoil_Inelastic->fill((primary_recoil->startEKin()/Units::eV), primary_recoil->weight()); 
         }else if (primary_recoil->atomicNumber()>1 and primary_recoil->creatorProcess()=="hadElastic"){
           type="Elastic";
           h_PKA_atomic_number_Elastic->fill(primary_recoil->atomicNumber());
           h_primary_recoil_Elastic->fill((primary_recoil->startEKin()/Units::eV));
         }
 }
    if (edep_tot>0){
      if (type=="Elastic"){h_primary_recoil_Elastic_NIEL -> fill((edep_tot/Units::eV));} else
        if (type=="Coulomb"){h_primary_recoil_Coulomb_NIEL -> fill((edep_tot/Units::eV));} else
          if (type=="Inelastic"){h_primary_recoil_Inelastic_NIEL -> fill((edep_tot/Units::eV));}
         }
 // }

    } }
uint len=Z.size();
 for (uint j = 0; j!=10;j++){
   ofs<<"#\r\n";
 }
for (uint i = 0; i!=len;i++){
  std::string s =std::to_string(Event_name[i]);
  if (s.length()==1){
      ofs << Event_name[i] << "      " << Element[i] <<" "<< Energy[i] << " " << X[i] <<" "<< Y[i] <<" "<< Z[i] <<" "<< cosX[i] <<" "<< cosY[i] <<" "<< cosZ[i] << "\r\n";}
  else if (s.length()==2){
        ofs << Event_name[i] << "     " << Element[i] <<" "<< Energy[i] << " " << X[i] <<" "<< Y[i] <<" "<< Z[i] <<" "<< cosX[i] <<" "<< cosY[i] <<" "<< cosZ[i] << "\r\n";}
  else if (s.length()==3){
        ofs << Event_name[i] << "    " << Element[i] <<" "<< Energy[i] << " " << X[i] <<" "<< Y[i] <<" "<< Z[i] <<" "<< cosX[i] <<" "<< cosY[i] <<" "<< cosZ[i] << "\r\n";}
       else if (s.length()==4){
  ofs << Event_name[i] << "   " << Element[i] <<" "<< Energy[i] << " " << X[i] <<" "<< Y[i] <<" "<< Z[i] <<" "<< cosX[i] <<" "<< cosY[i] <<" "<< cosZ[i] << "\r\n";}

       else if (s.length()==5){
  ofs << Event_name[i] << "  " << Element[i] <<" "<< Energy[i] << " " << X[i] <<" "<< Y[i] <<" "<< Z[i] <<" "<< cosX[i] <<" "<< cosY[i] <<" "<< cosZ[i] << "\r\n";}
}
 ofs.close();

  //Save histograms to a file which can be browsed with ess_simplehists_browse:
  hc.saveToFile("PKA_lin",true);

  return 0;
}


