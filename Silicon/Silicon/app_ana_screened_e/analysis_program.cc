#include "GriffAnaUtils/All.hh"
#include "Units/Units.hh"
#include "Utils/ArrayMath.hh"
#include "SimpleHists/HistCollection.hh"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <math.h>
#include <sstream>
#include <iomanip>
#include <vector>


//Griff analysis. See https://confluence.esss.lu.se/display/DG/Griff for more info.
std::string remove_extension(const std::string& filename) {
  size_t lastdot = filename.find_last_of(".");
  if (lastdot == std::string::npos) return filename;
  return filename.substr(0, lastdot); 
}

////should take Events.griff and extract the type of event
int main(int argc,char**argv) {
  GriffDataReader dr(argc,argv);
  dr.allowSetupChange();
  GriffAnaUtils::SegmentIterator diode(&dr);
  diode.addFilter(new GriffAnaUtils::SegmentFilter_Volume("Diode"));
  // float energy_cutoff=std::stof(argv[2]);
  // float energy_cutoff = 0.021;
  // float energy_cutoff = 0.010;
  float energy_cutoff = 0.000;
  std::stringstream stream;
  stream << std::fixed << std::setprecision(3) << energy_cutoff;
  std::string s = stream.str();
  std::string filename="test";
  std::string particle_type = "mix";
  double energy_incident = 100;
  if(dr.setup()->gen().getName()=="G4StdGenerators/FlexGen" ){
    energy_incident=(dr.setup()->gen().getParameterDouble("fixed_energy_eV")/1000000);
    std::stringstream e_stream;
    e_stream << std::fixed << std::setprecision(6) << energy_incident;
    std::string e = e_stream.str();
    // std::string e=(dr.setup()->gen().getParameterDouble("fixed_energy_eV")/1000000).str()
    if (dr.setup()->gen().getParameterInt("pdgCode")==1000140280){
      filename="Si_recoil_"+e+"_MeV_cutoff_"+s+"_keV";
      particle_type="Si";
    }
    else if (dr.setup()->gen().getParameterInt("pdgCode")==1000130270){
 filename="Al_recoil_"+e+"_MeV_cutoff_"+s+"_keV";
 particle_type="Al";
      } else if (dr.setup()->gen().getParameterInt("pdgCode")==1000120240){
 filename="Mg_recoil_"+e+"_MeV_cutoff_"+s+"_keV";
 particle_type="Mg";
    } else if (dr.setup()->gen().getParameterInt("pdgCode")==1000020040){
 filename="alpha_recoil_"+e+"_MeV_cutoff_"+s+"_keV";
 particle_type="alpha";
    }
  }else if(dr.setup()->gen().getName()=="G4GriffGen/GriffGen" ){
    ////TODO: figure out a better naming convension for these
    // filename = remove_extension(dr.setup()->gen().getParameterString("input_file"))+"_"+s+"_keV";
    filename="GriffGen";
  }
  std::ofstream ofs;

   dr.setup()->dump();

  if (dr.setup()->geo().getName()!="G4GeoSilicon/GeoSilicon")
    return 1;
  auto descendantFilter = new GriffAnaUtils::TrackFilter_Descendant();
  GriffAnaUtils::TrackIterator descendant(&dr);
  descendant.addFilter(descendantFilter);
 
  //////////////////////Filter primary particles////////////////////////////////////
  GriffAnaUtils::TrackIterator primary_particles(&dr);
  primary_particles.addFilter(new GriffAnaUtils::TrackFilter_Primary());
  GriffAnaUtils::SegmentIterator silicon(&dr);
  silicon.addFilter(new GriffAnaUtils::SegmentFilter_Volume("Silicon"));
  SimpleHists::HistCollection hc;
  auto nbins = 1048;
  // auto h_pka = hc.book1D("Recoil_spectra_PKA", nbins, 0, 25, "Recoil_spectra_PKA");
  auto h_ska = hc.book1D("Recoil_spectra_SKA", nbins, 0, 25, "Recoil_spectra_SKA");
  h_ska -> setXLabel("Log Energy [meV]");
  h_ska -> setYLabel("Frequency [PKA-1 meV-1]");
  auto h_ska_lin = hc.book1D("Recoil_spectra_SKA_lin", nbins, 0, 50000, "Recoil_spectra_SKA_lin");
  h_ska_lin -> setXLabel("Energy [eV]");
  h_ska_lin -> setYLabel("Frequency [PKA-1 meV-1]");


  auto h_ska_cutoff = hc.book1D("Recoil_spectra_SKA_cutoff", nbins, 0, 25, "Recoil_spectra_SKA_cutoff");
  h_ska_cutoff -> setXLabel("Log Energy [meV]");
  h_ska_cutoff -> setYLabel("Frequency [PKA-1 meV-1]");
  // auto h_ska_niel = hc.book1D("Recoil_spectra_ska_niel", nbins, 0, 25, "Recoil_spectra_ska_niel");
  // h_ska_niel -> setXLabel("Log Energy [meV]");
  // h_ska_niel -> setYLabel("Frequency [PKA-1 meV-1]");

  auto h_primary = hc.book1D("Primary_"+particle_type , nbins, 0, 26, "Primary_"+particle_type);
  h_primary -> setXLabel("Log Energy [meV]");
  h_primary -> setYLabel("Total incident counts");
  auto h_primary_lin = hc.book1D("Primary_lin_"+particle_type , nbins, 0, 50000, "Primary_lin_"+particle_type);
  h_primary_lin -> setXLabel("Energy [eV]");
  h_primary_lin -> setYLabel("Total incident counts");

  auto h_secondary_generation = hc.book1D("Second_generation", 1000, 0, 1000, "Second_generation");
  h_secondary_generation -> setXLabel("Number of SKA");
  h_secondary_generation -> setYLabel("Relative occurance");
  auto h_cascade = hc.book1D("Cascade", 1000, 0, 1000, "Cascade");
  h_cascade -> setXLabel("Number of SKA");
  h_cascade -> setYLabel("Relative occurance");

  auto h_range = hc.book1D("Range", 1000, 0, 0.015, "Range");
  h_range -> setXLabel("Range [um]");
  h_range -> setYLabel("Relative occurance");
  auto h_secondary_generation_1_keV = hc.book1D("Second_generation_1_keV", 1000, 0, 1000, "Second_generation_1_keV");
  h_secondary_generation_1_keV -> setXLabel("Number of SKA");
  h_secondary_generation_1_keV -> setYLabel("Relative occurance");
  auto h_secondary_generation_10_keV = hc.book1D("Second_generation_10_keV", 1000, 0, 1000, "Second_generation_10_keV");
  h_secondary_generation_10_keV -> setXLabel("Number of SKA");
  h_secondary_generation_10_keV -> setYLabel("Relative occurance");
  auto h_secondary_generation_100_keV = hc.book1D("Second_generation_100_keV", 1000, 0, 1000, "Second_generation_100_keV");
  h_secondary_generation_100_keV -> setXLabel("Number of SKA");
  h_secondary_generation_100_keV -> setYLabel("Relative occurance");
  //Book histograms (see https://confluence.esss.lu.se/display/DG/SimpleHists for more info):
  //Loop over events and extract info via Griff interface:
  // auto energy_cutoff = 0.000; //try to write it in keV
  // std::fstream myfile;
  std::vector<float> Z;
  std::vector<float> X;
  std::vector<float> Y;
  std::vector<float> Z_end;
  std::vector<float> X_end;
  std::vector<float> Y_end;
  std::vector<float> Energy;
  std::vector<int> Element;
 auto primary = "1";
  int SaveTracks = 0; //0 or 1 to save the tracks one by one
  int events = 0;
  auto file = filename;
  auto save_this = 1;
  //////////////////////////////////////////////////////////////////
  while (dr.loopEvents()) {
    auto edep_non_ion = 0.0;
    while (auto si_segment = silicon.next()) {
      // w = si_segment->getTrack()->weight();
      edep_non_ion += si_segment->eDepNonIonising();
    }
 
    save_this =0;
 // for (auto track = dr.trackBegin(); track!=dr.trackEnd(); ++track) {
    if (dr.nTracks()>0){
    auto track = dr.trackBegin();
    if (track->isPrimary()){
    primary="0";
    // printf("SCA %s %s %f keV, daughters %d , NIEL %f \n",
    //         track -> pdgNameCStr(), track -> creatorProcessCStr(), track -> startEKin()/Units::keV,track -> nDaughters(), edep_non_ion);
    

    // track -> pdgNameCStr(), track -> creatorProcessCStr(), track -> startEKin()/Units::keV,track -> nDaughters());
    // printf("////////NewEvent///////// \n");
    // printf("PKA %s %s %f keV, daughters %d \n",
                                   // track -> pdgNameCStr(), track -> creatorProcessCStr(), track -> startEKin()/Units::keV,track -> nDaughters());
    // std::cout<<"Primary"<<std::endl;
    int daughter_1_keV=0;
    int daughter_10_keV=0;
    int daughter_100_keV=0;
      if(track->atomicNumber()>1){
      h_primary->fill(log(track->firstStep()->preEKin()/Units::meV));
      h_primary_lin->fill((track->firstStep()->preEKin()/Units::eV));
      h_secondary_generation->fill(track->nDaughters());
   
      printf("PKA %s %s %f keV, daughters %d \n",
      track -> pdgNameCStr(), track -> creatorProcessCStr(), track -> startEKin()/Units::keV,track -> nDaughters());
      if (track->nDaughters()>0){  for(uint i=0; i<track->nDaughters(); ++i){
          auto d_trk = track->getDaughter(i);
          if (d_trk->startEKin()/Units::eV>1000){
            daughter_1_keV+=1;
            if (d_trk->startEKin()/Units::eV>10000){
              daughter_10_keV+=1;
              if (d_trk->startEKin()/Units::eV>100000){
                daughter_100_keV+=1;
              }
            }
          }

          h_secondary_generation_1_keV->fill(daughter_1_keV);
          h_secondary_generation_10_keV->fill(daughter_10_keV);
          h_secondary_generation_100_keV->fill(daughter_100_keV);

        }
      }
      }
      auto x_end = 0.0;
      auto y_end = 0.0;
      auto z_end = 0.0;

         descendantFilter->setAncestor(track);
         int total_cascade =0;
         while (auto particle_descendant = descendant.next()){
           auto energy = particle_descendant -> firstStep()->preEKin()/Units::keV;
           if (energy > energy_cutoff ) {
             if ((!(particle_descendant ->isPrimary()))){
               // std::cout<<"NotPrimary"<<std::endl;
              printf("PKA %s %s %f keV, daughters %d \n",
                                    particle_descendant -> pdgNameCStr(), particle_descendant -> creatorProcessCStr(), particle_descendant -> startEKin()/Units::keV,particle_descendant -> nDaughters());
           Energy.push_back(particle_descendant -> firstStep()->preEKin()/Units::keV);
           Z.push_back(particle_descendant-> firstStep()-> preGlobalZ()/Units::um);
           X.push_back(particle_descendant-> firstStep()-> preGlobalX()/Units::um);
           Y.push_back(particle_descendant-> firstStep()-> preGlobalY()/Units::um);
           X_end.push_back(particle_descendant -> lastStep() -> postGlobalX()/Units::um);
           x_end =(particle_descendant -> lastStep() -> postGlobalX()/Units::um);
           y_end =(particle_descendant -> lastStep() -> postGlobalY()/Units::um);
           z_end =(particle_descendant -> lastStep() -> postGlobalZ()/Units::um);
           Y_end.push_back(particle_descendant -> lastStep() -> postGlobalY()/Units::um);
           Z_end.push_back(particle_descendant -> lastStep() -> postGlobalZ()/Units::um);
           Element.push_back(particle_descendant -> atomicNumber());
           Element.push_back(particle_descendant -> atomicNumber());
             h_ska_cutoff->fill(log(particle_descendant->startEKin()/Units::meV));
             save_this = 1;
             total_cascade+=1;
             }

           }
           // for (auto i = Z.begin(); i != Z.end(); ++i){
           // std::cout << *i << " ";}
           // std::cout<<std::endl;
           if (particle_descendant ->nDaughters()==0){

             h_range->fill(pow(x_end,2)+pow(y_end,2)+pow(z_end,2));
         }
               if (energy > energy_cutoff ) {
               // edep += particle_descendant->getNIEL();
               h_ska->fill(log(particle_descendant->startEKin()/Units::meV));
               h_ska_lin->fill((particle_descendant->startEKin()/Units::eV));
               }}
         h_cascade->fill(total_cascade);
    // }
         if (save_this ==1){
           // std::cout<<"SavingThis"<<std::endl;
           if (SaveTracks==1){
           stream.str("");
           stream << std::fixed << events;
           s = stream.str();
           file = filename+"_"+s;
           ofs.open(file+".txt", std::ofstream::out | std::ofstream::trunc);
           ofs.close();
           ofs.open(file+".txt", std::fstream::app);}
         events+=1;
         // if (track -> isPrimary() && energy > energy_cutoff ) {
           uint len=Z.size();
           // std::cout<<len<<std::endl;
           for (uint i = 0; i!=len;i++){
               if (SaveTracks==1){
                 ofs << Element[i] <<" "<< X[i] <<" "<< Y[i] <<" "<< Z[i] <<" "<< Energy[i] <<" "<< X_end[i] <<" "<< Y_end[i] <<" "<< Z_end[i] <<" "<<primary<<" "<<Element[i]<< std::endl;
             primary="1";
             }
           }
           if (SaveTracks==1){
             ofs.close();}

           Z={};X={};Y={};Z_end={},X_end={},Y_end={};Energy={};Element={};
                          }} }//}
  }
  // myfile.close();
  //Save histograms to a file which can be browsed with ess_simplehists_browse:
  hc.saveToFile("Screened",true);

  return 0;
}



