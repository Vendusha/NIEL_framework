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

  std::fstream Filtered;
  Filtered.open("Filtered.txt", std::ofstream::out | std::ofstream::trunc);
  Filtered.close();
  Filtered.open ("Filtered.txt",std::fstream::app);
  int newEvent = 1;
  if (dr.setup()->geo().getName()!="G4GeoSilicon/GeoSilicon")
    return 1;
  //Book histograms (see https://confluence.esss.lu.se/display/DG/SimpleHists for more info):
  SimpleHists::HistCollection hc;
  //hadElastic, protonInelastic, CoulombScat
  while (dr.loopEvents()) {

    // printf("Found event %i/%i [ntrks=%i] ===========================================\n",
                                      // dr.runNumber(),dr.eventNumber(),dr.nTracks());
 for (auto track = dr.trackBegin();track!=dr.trackEnd();++track) {
   // printf("Found event %i/%i [ntrks=%i] ===========================================\n",
          // dr.runNumber(),dr.eventNumber(),dr.nTracks());
     //////////////////////////////Daughters section////////////////////////////
         auto primary_recoil = track;
         if (primary_recoil->creatorProcess() == "CoulombScat" or primary_recoil->creatorProcess()=="hadElastic" or primary_recoil->creatorProcess() == "neutronInelastic" or primary_recoil->creatorProcess() == "protonInelastic")
           {if (newEvent == 1){
               Filtered<<dr.eventNumber()<<std::endl;
               newEvent = 0;}
             }
 }
 newEvent = 1;
  }
  Filtered.close();
  return 0;
}
