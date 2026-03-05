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

  std::fstream Events;

  Events.open("Events.txt", std::ofstream::out | std::ofstream::trunc);
  Events.close();
  Events.open ("Events.txt",std::fstream::app);
  if (dr.setup()->geo().getName()!="G4GeoSilicon/GeoSilicon")
    return 1;
  //Book histograms (see https://confluence.esss.lu.se/display/DG/SimpleHists for more info):
  SimpleHists::HistCollection hc;
  //hadElastic, protonInelastic, EventsScat
  int newEvent = 1;
  while (dr.loopEvents()) {
    // printf("Found event %i/%i [ntrks=%i] ===========================================\n",
                                      // dr.runNumber(),dr.eventNumber(),dr.nTracks());
 for (auto track = dr.trackBegin();track!=dr.trackEnd();++track) {
   // printf("Found event %i/%i [ntrks=%i] ===========================================\n",
          // dr.runNumber(),dr.eventNumber(),dr.nTracks());
     //////////////////////////////Daughters section////////////////////////////
   if (newEvent == 1){
         auto primary_recoil = track;
   if (primary_recoil->creatorProcess() == "CoulombScat"){Events<<dr.eventNumber()<<std::endl;newEvent=0;}
   else if (primary_recoil->creatorProcess() == "hadElastic"){Events<<dr.eventNumber()<<std::endl;newEvent=0;}
         else if (primary_recoil->creatorProcess() == "neutronInelastic" or primary_recoil->creatorProcess() == "protonInelastic"){
           if (primary_recoil->atomicNumber()>1){Events<<dr.eventNumber()<<std::endl;}
             }
 }
 }
 newEvent = 1;
         }
  Events.close();

  return 0;
}
