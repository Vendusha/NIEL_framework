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
  // auto h_e_dep_NIEL = hc.book1D("Edep_NIEL_"+particle_type ,nbins, 0, 2*energy_init, "Primary_"+particle_type);
  auto h_NIEL = hc.book1D("Primary_NIEL", nbins, 0, 30, "Primary_NIEL");
  auto h_primary = hc.book1D("Primary_"+particle_type , nbins, 0, 2*energy_init, "Primary_"+particle_type);
  h_primary ->setXLabel("Energy [MeV]");
  h_primary ->setYLabel("Number of incident " + particle_type + "s");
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
 auto h_primary_recoil = hc.book1D("Recoil_spectra_PKA", nbins, 0, 30, "Recoil_spectra_PKA");
 h_primary_recoil -> setXLabel("Log Energy [meV]");
 h_primary_recoil -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_primary_recoil_Coulomb = hc.book1D("Recoil_spectra_PKA_Coulomb", nbins, 0,30, "Recoil_spectra_Coulomb");
 h_primary_recoil_Coulomb -> setXLabel("Log Energy [meV]");
 h_primary_recoil_Coulomb -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_primary_recoil_Coulomb_part = hc.book1D("Recoil_spectra_PKA_Coulomb_part", nbins, 0,30, "Recoil_spectra_Coulomb_part");
 h_primary_recoil_Coulomb_part -> setXLabel("Log Energy [meV]");
 h_primary_recoil_Coulomb_part -> setYLabel("Frequency [PKA-1 meV-1]");

 auto h_primary_recoil_Coulomb_NIEL = hc.book1D("Recoil_spectra_PKA_Coulomb_NIEL", nbins, 0,30, "Recoil_spectra_Coulomb_NIEL");
 h_primary_recoil_Coulomb_NIEL -> setXLabel("Log Energy [meV]");
 h_primary_recoil_Coulomb_NIEL -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_primary_recoil_Elastic = hc.book1D("Recoil_spectra_PKA_Elastic", nbins, 0, 30, "Recoil_spectra_PKA_Elastic");
 h_primary_recoil_Elastic -> setXLabel("Log Energy [meV]");
 h_primary_recoil_Elastic -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_primary_recoil_Elastic_NIEL = hc.book1D("Recoil_spectra_PKA_Elastic_NIEL", nbins, 0, 30, "Recoil_spectra_PKA_Elastic_NIEL");
 h_primary_recoil_Elastic_NIEL -> setXLabel("Log Energy [meV]");
 h_primary_recoil_Elastic_NIEL -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_primary_recoil_Inelastic = hc.book1D("Recoil_spectra_PKA_Inelastic", nbins, 0, 30, "Recoil_spectra_PKA_Inelastic");
 h_primary_recoil_Inelastic -> setXLabel("Log Energy [meV]");
 h_primary_recoil_Inelastic -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_primary_recoil_Inelastic_NIEL = hc.book1D("Recoil_spectra_PKA_Inelastic_NIEL", nbins, 0, 30, "Recoil_spectra_PKA_Inelastic_NIEL");
 h_primary_recoil_Inelastic_NIEL -> setXLabel("Log Energy [meV]");
 h_primary_recoil_Inelastic_NIEL -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_IN_hydrogen = hc.book1D("Inelastic_hydrogen", nbins, 0, 30, "Inelastic_hydrogen");
 auto h_IN_hydrogen_high = hc.book1D("Inelastic_hydrogen_high", nbins, 0, 30, "Inelastic_hydrogen_high");
  auto h_IN_hydrogen_low = hc.book1D("Inelastic_hydrogen_low", nbins, 0, 30, "Inelastic_hydrogen_low");
 auto h_IN_helium = hc.book1D("Inelastic_helium", nbins, 0, 30, "Inelastic_helium");
 auto h_IN_lithium = hc.book1D("Inelastic_lithium", nbins, 0, 30, "Inelastic_lithium");
 auto h_IN_beryllium = hc.book1D("Inelastic_beryllium", nbins, 0, 30, "Inelastic_beryllium");
 auto h_IN_boron = hc.book1D("Inelastic_boron", nbins, 0, 30, "Inelastic_boron");
 auto h_IN_carbon = hc.book1D("Inelastic_carbon", nbins, 0, 30, "Inelastic_carbon");
 auto h_IN_nitrogen = hc.book1D("Inelastic_nitrogen", nbins, 0, 30, "Inelastic_nitrogen");
 auto h_IN_oxygen = hc.book1D("Inelastic_oxygen", nbins, 0, 30, "Inelastic_oxygen");
 auto h_IN_fluor = hc.book1D("Inelastic_fluor", nbins, 0, 30, "Inelastic_fluor");
 auto h_IN_neon = hc.book1D("Inelastic_neon", nbins, 0, 30, "Inelastic_neon");
 auto h_IN_sodium = hc.book1D("Inelastic_sodium", nbins, 0, 30, "Inelastic_sodium");
 auto h_IN_magnesium = hc.book1D("Inelastic_magnesium", nbins, 0, 30, "Inelastic_magnesium");
 auto h_IN_alumminium = hc.book1D("Inelastic_alumminium", nbins, 0, 30, "Inelastic_alumminium");
 auto h_IN_silicon = hc.book1D("Inelastic_silicon", nbins, 0, 30, "Inelastic_silicon");
 auto h_IN_phosphorus = hc.book1D("Inelastic_phosphorus", nbins, 0, 30, "Inelastic_phosphorus");
 auto h_recoil_PKA_high_Z = hc.book1D("Recoil_spectra_high_Z", nbins, 0, 30, "Recoil_spectra_high_Z");
 h_recoil_PKA_high_Z -> setXLabel("Log Energy [meV]");
 h_recoil_PKA_high_Z -> setYLabel("Frequency [PKA-1 meV-1]");
 auto h_recoil_PKA_low_Z = hc.book1D("Recoil_spectra_low_Z", nbins, 0, 30, "Recoil_spectra_low_Z");
 h_recoil_PKA_low_Z -> setXLabel("Log Energy [meV]");
 h_recoil_PKA_low_Z -> setYLabel("Frequency [PKA-1 meV-1]");
 std::string type=" ";
 int Event_number_old=0;
 int Event_number=0;
int event_no=0;
auto FirstHydrogen = 1;
  while (dr.loopEvents()) {
    h_primary->fill(energy_init);
    for (auto primary_recoil = dr.trackBegin();primary_recoil!=dr.trackEnd();++primary_recoil) {
      double edep_tot = 0;
      while (auto segment = diode.next()){
        edep_tot += segment->eDepNonIonising();
      }
      if (edep_tot>0){
        h_NIEL->fill(log(edep_tot/Units::meV));}
      if (!primary_recoil->isPrimary()) {
                    Event_number=dr.eventNumber();
          if (Event_number!=Event_number_old){
                                            event_no+=1;
                                            Event_number_old=Event_number;
                                             FirstHydrogen = 1;}
   // printf ("Neutron daughter info %s %f keV %s atomic number %d \n",
   // primary_recoil -> pdgNameCStr(),primary_recoil->startEKin()/Units::keV,primary_recoil->creatorProcessCStr(),primary_recoil->atomicNumber());
   // printf("Found event %i/%i [ntrks=%i] ===========================================\n",
          // dr.runNumber(),dr.eventNumber(),dr.nTracks());
         if (primary_recoil->atomicNumber() == 14 or primary_recoil->atomicNumber() == 13 or primary_recoil->atomicNumber() == 12){
           h_recoil_PKA_high_Z ->fill(primary_recoil->startEKin()/Units::meV); }else if(primary_recoil->startEKin()*1000>0.021 && (primary_recoil->atomicNumber()<8 and primary_recoil->atomicNumber()>0)){
           h_recoil_PKA_low_Z ->fill(log(primary_recoil->startEKin()/Units::meV));}
         if(primary_recoil->atomicNumber()>0){h_primary_recoil->fill(log(primary_recoil->startEKin()/Units::meV)); }
         h_PKA_atomic_number->fill(primary_recoil->atomicNumber());
         if(primary_recoil -> creatorProcess() == "CoulombScat"){
           type="Coulomb";
           h_PKA_atomic_number_Coulomb -> fill( primary_recoil -> atomicNumber());
           h_primary_recoil_Coulomb -> fill(log(primary_recoil -> startEKin()/Units::meV));
           if (primary_recoil -> startEKin()/Units::meV > 10000){
             h_primary_recoil_Coulomb_part -> fill(log(primary_recoil -> startEKin()/Units::meV));}
         }else if (primary_recoil -> creatorProcess() == "protonInelastic" || primary_recoil -> creatorProcess() == "neutronInelastic"){
           type="Inelastic";
           // printf("Neutron daughter info %s %s %f keV atomic number %d \n",
           // primary_recoil->pdgNameCStr(),primary_recoil->creatorProcessCStr(),primary_recoil->startEKin()/Units::keV,primary_recoil->atomicNumber());
           if (primary_recoil-> atomicNumber() > 1){h_PKA_atomic_number_Inelastic -> fill(primary_recoil->atomicNumber());};
           if( primary_recoil->atomicNumber() == 1 && primary_recoil->pdgCode()==2212 ){
            h_IN_hydrogen->fill(log(primary_recoil->startEKin()/Units::meV)); 
            if (FirstHydrogen == 1){
              h_IN_hydrogen_high->fill(log(primary_recoil->startEKin()/Units::meV));
              FirstHydrogen = 0;
            } else {
              h_IN_hydrogen_low->fill(log(primary_recoil->startEKin()/Units::meV));
              }
            }else if( primary_recoil->atomicNumber()==2 ){h_IN_helium->fill(log(primary_recoil->startEKin()/Units::meV)); }
           else if( primary_recoil->atomicNumber()==3 ){h_IN_lithium->fill(log(primary_recoil->startEKin()/Units::meV)); }else if( primary_recoil->atomicNumber()==4 ){h_IN_beryllium->fill(log(primary_recoil->startEKin()/Units::meV)); }
           else if( primary_recoil->atomicNumber()==5 ){h_IN_boron->fill(log(primary_recoil->startEKin()/Units::meV)); }else if( primary_recoil->atomicNumber()==6 ){h_IN_carbon->fill(log(primary_recoil->startEKin()/Units::meV)); }
           else if( primary_recoil->atomicNumber()==7 ){h_IN_nitrogen->fill(log(primary_recoil->startEKin()/Units::meV)); }else if( primary_recoil->atomicNumber()==8 ){h_IN_oxygen->fill(log(primary_recoil->startEKin()/Units::meV)); }
           else if( primary_recoil->atomicNumber()==9 ){h_IN_fluor->fill(log(primary_recoil->startEKin()/Units::meV)); }else if( primary_recoil->atomicNumber()==10 ){h_IN_neon->fill(log(primary_recoil->startEKin()/Units::meV)); }
           else if( primary_recoil->atomicNumber()==11 ){h_IN_sodium->fill(log(primary_recoil->startEKin()/Units::meV)); }else if( primary_recoil->atomicNumber()==12 ){h_IN_magnesium->fill(log(primary_recoil->startEKin()/Units::meV)); }
           else if( primary_recoil->atomicNumber()==13 ){h_IN_alumminium->fill(log(primary_recoil->startEKin()/Units::meV)); }else if( primary_recoil->atomicNumber()==14 ){h_IN_silicon->fill(log(primary_recoil->startEKin()/Units::meV)); }
           else if( primary_recoil->atomicNumber()==15 ){h_IN_phosphorus->fill(log(primary_recoil->startEKin()/Units::meV)); }
           h_primary_recoil_Inelastic->fill(log(primary_recoil->startEKin()/Units::meV), primary_recoil->weight()); 
         }else if (primary_recoil->atomicNumber()>1 and primary_recoil->creatorProcess()=="hadElastic"){
           type="Elastic";
           h_PKA_atomic_number_Elastic->fill(primary_recoil->atomicNumber());
           h_primary_recoil_Elastic->fill(log(primary_recoil->startEKin()/Units::meV));
         }
 }
    if (edep_tot>0){
      if (type=="Elastic"){h_primary_recoil_Elastic_NIEL -> fill(log(edep_tot/Units::meV));} else
        if (type=="Coulomb"){h_primary_recoil_Coulomb_NIEL -> fill(log(edep_tot/Units::meV));} else
          if (type=="Inelastic"){h_primary_recoil_Inelastic_NIEL -> fill(log(edep_tot/Units::meV));}
         }
 // }

    } }
  //Save histograms to a file which can be browsed with ess_simplehists_browse:
  hc.saveToFile("PKA_log",true);

  return 0;
}


