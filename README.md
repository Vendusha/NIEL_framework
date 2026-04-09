# NIEL_framework

First install things from here: https://mctools.github.io/simplebuild-dgcode/install.html
Then before running any simulation:
1) conda activate dgcode
2) cd ~/sbverify/ && sb && cd -
3) mkdir NIEL_framework && cd NIEL_framework
3) The NIEL framework can be downloaded here from github:
git clone https://github.com/Vendusha/NIEL_framework.git
4) cd NIEL_framework
5) sb --init dgcode
6) cd Silicon && sb
All up until now this was the whole installation
After this is done in every terminal:
1) conda activate dgcode
2) cd ~/sbverify/ && sb && cd -
2) cd ~/NIEL_framework/Silicon && sb && cd -
These two steps must be done every time before either running G4 simulations or before visualizing the G4 results.
Now description of the G4 simulation:
Folder Silicon is the part where different particles are being shooted on a Silicon target.
1) The geometry
The folder is structured as follows: G4GeoSilicon contains the geometry. pycpp_GeoSilicon contains the geometry for the NIEL_project, the folders pycpp_GeoSiliconEmpty and pycpp_GeoSiliconLGAD are there for alternative and historical projects (empty geometry, LGAD diodes).
The geometry file is called in folder Silicon/Silicon/python/Common.py
The Empty and Silicon geometries can be called by argument geo_gen="Silicon" and geo_gen="Empty" the default being "Silicon".
The Silicon_sample geometry:
The geometry of the sample can be set up differently by several parameters:
 "diode_posz_mm",0.0 the position in Z, for most of the simulations I chose to have sample directly at (0,0,0) coordinates and I have been shooting the particles from a distance in vacuum
"diode_thickness_mm",0.1 the diode thickness is set at 100 um currently
"diode_size_mm",1.0, the diode size in x and y is 1 mm
"material_diode","G4_Si", the diode material is pure Silicon

Eample command line usage: sb_silicon_sim -j64 -n geo_gen="Silicon" diode_thickness_mm=0.1 100000 event_gen="energyGen" particle_type="proton" energy_MeV=2000 -l QGSP_BERT_HP

2)After the geometry is defined the whole simulation is called in Silicon/Silicon/python/Common.py

3) Silicon/SiGenerators is not used in most simulations, however there are some custom data for generators like the Ljubljana reactor neutrons.
4) Silicon/Silicon/app_ana_**** are the c++ analysis file. When the simulation is invoked it creates griff files with all sorts of information. These files tends to be too large therefore for most of my simulations I ran bashscripts that immediately analyzed the simulations and deleted the original griff files.
From the analysis folder, in the end I used mainly app_ana_BIC_hist_log and app_ana_BIC_hist_TRIM . The first one provided the data with logarithmic binning: ready for visualization by the user. The second one prepared data with original binning for subsequent use for TRIM simulation. The rest of app_ana_**** is there for historical purposes.

Example part of a bash_script:
#!/bin/bash

cd ./protons
path=${PWD}
for dir in $path/*/
do
 cd $dir
 path2=${PWD}
 echo $path2
 DIRNAME=$(basename $path2)
 echo $DIRNAME
NUM_EVENTS=100000000
 sb_silicon_sim -j64 -n $NUM_EVENTS event_gen="energyGen" particle_type="proton" energy_MeV=$DIRNAME -l QGSP_BERT_HP
 sb_silicon_ana_bic_hist_trim silicon.*.griff
 sb_silicon_ana_bic_hist_log silicon.*.griff
 find . -name "*.griff" -delete
 cd ../
done

This requires a folder ./protons that has inside the energy of the protons in MeV that we are interested in. (I.e. we have a folder named "proton" and inside are folders "1", "2" and "3", this would simulate 1MeV ray of protons, 2 MeV ray of protons and 3 MeV ray of protons)
For each energy PKA_lin.shist and PKA_log.shist are saved along with a dat file.
The shist files can be viewed by using a command sb_simplehists_browse PKA_log.shist which launches an interactive window where there are PKA distribution of every element. In the PKA_log.shist file the distributions are with log binning (easy for visualization but impractical for further merge with TRIM results), in the PKA_lin the distributions are with lin binning (hard for visualization but practical for python extraction of the spectra and merge with TRIM results). Furthermore there is a file in a format neutron_1.00000_MeV dat which can be inserted DIRECTLY to TRIM and make the full simulation. 
The 9 columns in the dat files are event number, Z of the recoil, its Energy in eV, the depth of the first PKA occuring x in Angstroms the lateral-position y (Angstroms) and Z(Angstroms) and the directions cos X cos (Y) cos(Z).

The location of all the Geant4 results
#TRIM

What kind of data do I have? 
A) Physics lists QGSP_BERT_HP, QGSP_BIC_HP, QGSP_BIC_HP__SS for electrons, gammas
These can be visualized and the data can be prepared for either TRIM simulation or for merge between TRIM and Geant4


