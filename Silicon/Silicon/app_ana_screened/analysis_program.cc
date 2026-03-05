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



////should take Events.griff and extract the type of event
int main(int argc,char**argv) {
  GriffDataReader dr(argc,argv);
  dr.allowSetupChange();
  GriffAnaUtils::SegmentIterator diode(&dr);
  diode.addFilter(new GriffAnaUtils::SegmentFilter_Volume("Diode"));
  float energy_cutoff = 0.021;

   dr.setup()->dump();
   auto descendantFilter = new GriffAnaUtils::TrackFilter_Descendant();
   GriffAnaUtils::TrackIterator descendant(&dr);
   descendant.addFilter(descendantFilter);
//   //////////////////////Filter primary particles////////////////////////////////////
//   GriffAnaUtils::TrackIterator primary_particles(&dr);
//   primary_particles.addFilter(new GriffAnaUtils::TrackFilter_Primary());
     SimpleHists::HistCollection hc;
   auto nbins = 1048;
//   // auto h_pka = hc.book1D("Recoil_spectra_PKA", nbins, 0, 25, "Recoil_spectra_PKA");
//   auto h_ska = hc.book1D("Recoil_spectra_SKA_daugters_0", nbins, 0, 25, "Recoil_spectra_SKA_daughters_0");
//   h_ska -> setXLabel("Log Energy [meV]");
//   h_ska -> setYLabel("Frequency [PKA-1 meV-1]");
   auto h_ska_all = hc.book1D("Recoil_spectra_SKA_all_recoils", nbins, 0, 25, "Recoil_spectra_SKA_daughters_all_recoils");
   h_ska_all -> setXLabel("Log Energy [meV]");
   h_ska_all -> setYLabel("Frequency [PKA-1 meV-1]");
//   auto h_ska_cutoff = hc.book1D("Recoil_spectra_SKA_cutoff", nbins, 0, 25, "Recoil_spectra_SKA_cutoff");
//   h_ska_cutoff -> setXLabel("Log Energy [meV]");
//   h_ska_cutoff -> setYLabel("Frequency [PKA-1 meV-1]");

   auto h_primary = hc.book1D("Primary", nbins, 0, 26, "Primary");
   h_primary -> setXLabel("Log Energy [meV]");
   h_primary -> setYLabel("Total incident counts");
//   //Book histograms (see https://confluence.esss.lu.se/display/DG/SimpleHists for more info):
//   //Loop over events and extract info via Griff interface:
//   // auto energy_cutoff = 0.000; //try to write it in keV
//   // std::fstream myfile;
//   std::vector<float> Z;
//   std::vector<float> X;
//   std::vector<float> Y;
//   std::vector<float> Z_end;
//   std::vector<float> X_end;
//   std::vector<float> Y_end;
//   std::vector<float> Energy;
//   std::vector<int> Element;
//   auto primary = "1";
//   int SaveTracks = 0; //0 or 1 to save the tracks one by one
//   int events = 0;
//   auto file = filename;
//   //////////////////////////////////////////////////////////////////
   while (dr.loopEvents()) {
 //  for (auto track = dr.trackBegin(); track!=dr.trackEnd(); ++track) {
     if (dr.nTracks()>0){
     auto track = dr.trackBegin();
      if (track->isPrimary()){
        h_primary->fill(log(track->firstStep()->preEKin()/Units::meV));
      }
      printf("////////NewEvent///////// \n");
      printf("PKA %s %s %f keV, daughters %d \n",
                                     track -> pdgNameCStr(), track -> creatorProcessCStr(), track -> startEKin()/Units::keV,track -> nDaughters());
     descendantFilter->setAncestor(track);
     while (auto particle_descendant = descendant.next()){
      if (particle_descendant->startEKin()/Units::keV>energy_cutoff && !(particle_descendant->isPrimary())){
      printf("PKA %s %s %f keV, daughters %d \n",
                                      particle_descendant -> pdgNameCStr(), particle_descendant -> creatorProcessCStr(), particle_descendant -> startEKin()/Units::keV,particle_descendant -> nDaughters());
     h_ska_all->fill(log(particle_descendant->startEKin()/Units::meV));
      }
     }
}
//       if(track->atomicNumber()==14){
//       h_primary->fill(log(track->firstStep()->preEKin()/Units::meV));}
//       printf("PKA %s %s %f keV, daughters %d \n",
//       track -> pdgNameCStr(), track -> creatorProcessCStr(), track -> startEKin()/Units::keV,track -> nDaughters());
//          if (SaveTracks==1){
//            stream.str("");
//            stream << std::fixed << events;
//            s = stream.str();
//            file = filename+"_"+s;
//            ofs.open(file+".txt", std::ofstream::out | std::ofstream::trunc);
//            ofs.close();
//            ofs.open(file+".txt", std::fstream::app);}
//          descendantFilter->setAncestor(track);
//             events+=1;
//          while (auto particle_descendant = descendant.next()){

//            auto energy = particle_descendant -> firstStep()->preEKin()/Units::keV;
//            if (energy > energy_cutoff ) {
//           if (!particle_descendant->isPrimary() && particle_descendant->atomicNumber()==14){
//             h_ska_all->fill(log(particle_descendant->startEKin()/Units::meV));
//           }
//            if (particle_descendant ->nDaughters()==0){
//              printf("SKA %s %s %f keV, daughters %d \n",
//              particle_descendant -> pdgNameCStr(), particle_descendant -> creatorProcessCStr(), particle_descendant -> startEKin()/Units::keV,particle_descendant -> nDaughters());
//            Energy.push_back(particle_descendant -> firstStep()->preEKin()/Units::keV);
//            Z.push_back(particle_descendant-> firstStep()-> preGlobalZ()/Units::um);
//            X.push_back(particle_descendant-> firstStep()-> preGlobalX()/Units::um);
//            Y.push_back(particle_descendant-> firstStep()-> preGlobalY()/Units::um);
//            X_end.push_back(particle_descendant -> lastStep() -> postGlobalX()/Units::um);
//            Y_end.push_back(particle_descendant -> lastStep() -> postGlobalY()/Units::um);
//            Z_end.push_back(particle_descendant -> lastStep() -> postGlobalZ()/Units::um);
//            Element.push_back(particle_descendant -> atomicNumber());
//            h_ska_cutoff->fill(log(particle_descendant->startEKin()/Units::meV)); }

//            }
//            // for (auto i = Z.begin(); i != Z.end(); ++i){
//            // std::cout << *i << " ";}
//            // std::cout<<std::endl;
//              if (particle_descendant ->nDaughters()==0){
//                // edep += particle_descendant->getNIEL();
//                h_ska->fill(log(particle_descendant->startEKin()/Units::meV));
//              }}

//          // if (track -> isPrimary() && energy > energy_cutoff ) {
//            uint len=Z.size();
//            // std::cout<<len<<std::endl;
//            for (uint i = 0; i!=len;i++){
//                if (SaveTracks==1){
//                  ofs << Element[i] <<" "<< X[i] <<" "<< Y[i] <<" "<< Z[i] <<" "<< Energy[i] <<" "<< X_end[i] <<" "<< Y_end[i] <<" "<< Z_end[i] <<" "<<primary<<" "<<Element[i]<< std::endl;
//              primary="1";
//              }
//            }
//            if (SaveTracks==1){
//              ofs.close();}

//            Z={};X={};Y={};Z_end={},X_end={},Y_end={};Energy={};Element={};
//     }} //}
//   // myfile.close();
//   //Save histograms to a file which can be browsed with ess_simplehists_browse:
   }
   hc.saveToFile("Screened",true);

   return 0;
 }



