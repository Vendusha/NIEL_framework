import G4CustomPyGen
from Units import _Units as Units
import math
import Core.FindData
import numpy as np
import random
import G4GriffGen.GriffGen as Gen
import G4GeoSilicon.GeoSilicon as geomodule
import G4GeoSilicon.GeoSiliconEmpty as geomoduleEmpty
import random
import SimpleHists as sh
#import debugger
# import pdb
# attributes = dir(Units._Units)
# print(attributes)
# pdb.set_trace()
#import G4CollectFilters.StepFilterEkin as F
def random_pick(energies, probabilities): # if we have just the list of energies and probabilities, this function can be feeded into a generatpr
    x = random.uniform(0, 1)
    cumulative_probability = 0.0
    for item, item_probability in zip(energies, probabilities):
        cumulative_probability += item_probability
        if x < cumulative_probability: break
    return item

class Co60Gen(G4CustomPyGen.GenBase):
#this is Co-60 gamma generator
    def declare_parameters(self):
        self.addParameterDouble("energy_MeV", 0.2)
        self.addParameterString("particle_type",'gamma')
        self.addParameterDouble("beam_x",0)
        self.addParameterDouble("beam_y",0)
    def init_generator(self,gun):
        gun.set_type(self.particle_type)
    def generate_event(self,gun):
        gun.set_energy(random_pick([1.332,1.173],[0.50033177,0.49966822])*Units.MeV) # Cobalt has two characteristic peaks, those peaks have a relative intensity with respect to each other. Random_pick treats the intensities as probability.
        #The probability is taken from nds.iaea.org
        gun.set_direction(0,0,1)
        gun.set_position(0,0,-0.1*Units.cm) 
class LjubljanareactorGen(G4CustomPyGen.GenBase):

    def declare_parameters(self):
        self.addParameterString("energy_histogram",
               "SiGenerators/Ljubljana_reactor_cc.shist:Ljubljana_reactor:MeV")
        # self.addParameterString("energy_histogram",
               # "SiGenerators/test.shist:Coulomb_spectra_PKA:MeV")
    def init_generator(self, gun):
        # gun.set_type(1000140280)
        gun.set_type("neutron")
        self._esampler = self.create_hist_sampler(self.energy_histogram)

    def generate_event(self, gun):
        ux,uy,uz = self.randIsotropic()
        gun.set_direction(uz,ux,uy)
        gun.set_position(0, 0, 0)
        gun.set_energy(self._esampler())
        # gun.pdgCode=1000140280

class Si_SKAGen(G4CustomPyGen.GenBase):
    def declare_parameters(self):
        self.addParameterDouble("energy_MeV", 0.2)
    def init_generator(self,gun):
        gun.set_type(1000140280)
        gun.set_energy((self.energy_MeV)*Units.MeV)
    def generate_event(self,gun):
        gun.pdgCode=1000140280
        gun.set_direction(0,0,1)
        gun.set_position(0,0,-0.1*Units.cm) 

class CoulombSKAGen(G4CustomPyGen.GenBase):

    def declare_parameters(self):
        self.addParameterDouble("energy_MeV", 0.2)
        self.addParameterString("energy_histogram",
               "SiGenerators/"+str(self.energy_MeV)+".shist:Coulomb_spectra:MeV")
        # self.addParameterString("energy_histogram",
               # "SiGenerators/test.shist:Coulomb_spectra_PKA:MeV")
    def init_generator(self, gun):
        gun.set_type(1000140280)
        self._esampler = self.create_hist_sampler(self.energy_histogram)

    def generate_event(self, gun):
        ux,uy,uz = self.randIsotropic()
        gun.set_direction(uz,ux,uy)
        gun.set_position(0, 0, 0)
        gun.set_energy(self._esampler())
        gun.pdgCode=1000140280

class ElectronSKAGen(G4CustomPyGen.GenBase):
    def declare_parameters(self):
        self.addParameterString("energy_MeV", "1.5")
        self.addParameterString("energy_histogram",
               "SiGenerators/"+str(self.energy_MeV)+"_electrons.shist:Recoil_spectra_Coulomb:keV")
        # self.addParameterString("energy_histogram",
               # "SiGenerators/test.shist:Coulomb_spectra_PKA:MeV")
    def init_generator(self, gun):
        gun.set_type(1000140280)
        self._esampler = self.create_hist_sampler(self.energy_histogram)

    def generate_event(self, gun):
        ux,uy,uz = self.randIsotropic()
        gun.set_direction(uz,ux,uy)
        gun.set_position(0, 0, 0)
        gun.set_energy(self._esampler())
        gun.pdgCode=1000140280

def readAmBe():
    datafile = Core.FindData("SFGenerators","Neutron_CDF_Temp.txt")
    datafile_1 = Core.FindData("SFGenerators","Neutron_Energy_Temp.txt")
    with open(datafile) as f:
        neutronCDF = np.array(f.read().split(), dtype=np.float64)
    with open(datafile_1) as f_1:
        neutronEnergy = np.array(f_1.read().split(), dtype=np.float64)
    return (neutronCDF, neutronEnergy)


class NeutronGen(G4CustomPyGen.GenBase): 
#this is neutron generator
    def declare_parameters(self):
        self.addParameterDouble("SourceDistance",30) #distance of the source in cm
        self.addParameterDouble("BeamWidth", 2) #width of the beam in cm
        self.addParameterDouble("BeamHeight", 2) #height of the beam in cm
        self.addParameterDouble("NeutronEnergy", 1000) #NeutronEnergy in meV
        #dimensions of the source
    def init_generator(self, gun):
        gun.set_type('neutron')
    def generate_event(self, gun):
        gun.set_direction(0, 0, 1)
        gun.set_type('neutron')
        gun.set_energy(max(0,self.randGauss(0.001*self.NeutronEnergy*Units.meV,self.NeutronEnergy*Units.meV)))

        xdir = self.rand(-self.BeamWidth/2,self.BeamWidth/2)*Units.cm
        ydir = self.rand(-self.BeamHeight/2,self.BeamHeight/2)*Units.cm
        zdir = self.SourceDistance*Units.cm
        gun.set_position(xdir,ydir,-zdir)


class ThermalizedGen(G4CustomPyGen.GenBase):
    def declare_parameters(self):
        self.addParameterString("energy_histogram",
               "BeamMonitor/Thermalized.shist:ThermalizedNeutronZoom:eV")
        self.addParameterDouble("cone_opening_deg",45.0, 5.0, 180.0 )
    def init_generator(self,gun):
        gun.set_type('neutron')
        self._uzcut = math.cos(self.getParameterDouble("cone_opening_deg")*math.pi/180)
        gun.set_position(112*Units.mm,0,0)
        self._esampler = self.create_hist_sampler(self.energy_histogram)
    def generate_event(self,gun):
        gun.set_energy(self._esampler())
        while True:
            ux,uy,uz = self.randIsotropic()
            if uz>self._uzcut:
                break
        gun.set_direction(uz,ux,uy)
class ThermalizedGammaGen(G4CustomPyGen.GenBase):
    def declare_parameters(self):
        self.addParameterString("energy_histogram",
               "BeamMonitor/Thermalized.shist:GammasFromThermalizer:MeV")
        self.addParameterDouble("cone_opening_deg",45.0, 5.0, 180.0 )
    def init_generator(self,gun):
        gun.set_type('gamma')
        self._uzcut = math.cos(self.getParameterDouble("cone_opening_deg")*math.pi/180)
        gun.set_position(112*Units.mm,0,0)
        self._esampler = self.create_hist_sampler(self.energy_histogram)
    def generate_event(self,gun):
        gun.set_energy(self._esampler())
        while True:
            ux,uy,uz = self.randIsotropic()
            if uz>self._uzcut:
                break
        gun.set_direction(uz,ux,uy)

class IsoAngle(G4CustomPyGen.GenBase): 
#this is a single energy neutron generator with an isotropic cone 
    def declare_parameters(self):
        self.addParameterDouble("cone_opening_deg",30.0, 5.0, 180.0 ) 
    def init_generator(self,gun):
        self._uzcut = math.cos(self.getParameterDouble("cone_opening_deg")*math.pi/180)
        gun.set_position(0,0,0)
        gun.set_energy(25*Units.meV)
        gun.set_type('neutron')
    def generate_event(self,gun):
        while True:
            ux,uy,uz = self.randIsotropic()
            if uz>self._uzcut: 
                break
        gun.set_direction(-uz,-ux,-uy)
        gun.set_position(0,0,0)
        gun.set_energy(25*Units.meV)

class SinglePath(G4CustomPyGen.GenBase):
    def declare_parameters(self):
        self.addParameterDouble("energy_MeV",1.6) # 120 GeV
        self.addParameterString("particle_type",'pi+')
        # self.addParameterDouble("GaussianCenter" ,22.02) # center of the Gaussian in ms
        # self.addParameterDouble("GaussianSpread" ,0.11) # % of the Gaussian FWHM in absolute numbers
    def init_generator(self,gun):
        gun.set_type(self.particle_type)
        gun.set_energy((self.energy_MeV)*Units.MeV)
        gun.set_position (0,0,-20*Units.cm)
    def generate_event(self,gun):
        gun.set_direction(0,0,1)

#####################################################


class energyGen(G4CustomPyGen.GenBase):
    def declare_parameters(self):
        self.addParameterDouble("energy_MeV", 0.2)
        self.addParameterString("particle_type",'proton')
        self.addParameterDouble("beam_x",0)
        self.addParameterDouble("beam_y",0)
    def init_generator(self,gun):
        gun.set_type(self.particle_type)
        gun.set_energy((self.energy_MeV)*Units.MeV)
        # gun.set_position()
    def generate_event(self,gun):
        gun.set_direction(0,0,1)
        x=self.rand(0,self.beam_x)*Units.um
        y=self.rand(0,self.beam_y)*Units.um
        gun.set_position(x,y,-0.1*Units.cm)
     	# gun.set_random_direction()

#####################################################
        
def launch(geo):
    import G4Launcher
    launcher = G4Launcher()
    #launcher.addParameterString('event_gen','SinglePath')
    launcher.addParameterString('event_gen','else') 
    launcher.addParameterString('geo_gen','silicon') 
    launcher.addParameterString('griff_file','else.txt') 
    #geometry:
    launcher.setGeo(geo)

    #generator
    if launcher.getParameterString('geo_gen') == 'Empty':
        geo = geomoduleEmpty.create()
    else:
        geo = geomodule.create()

    if launcher.getParameterString('event_gen') == 'IsoAngle':
        gen = IsoAngle()
    elif launcher.getParameterString('event_gen') == 'Co60':
        gen=Co60Gen()
    elif launcher.getParameterString('event_gen') == 'energyGenPKA':
        gen = energyGen()
    elif launcher.getParameterString('event_gen') == 'LjubljanaGen':
        gen = LjubljanareactorGen()
    elif launcher.getParameterString('event_gen') == 'CoulombGenSKA':
        gen = CoulombSKAGen()
    elif launcher.getParameterString('event_gen') == 'ElectronGenSKA':
        gen = ElectronSKAGen()
    elif launcher.getParameterString('event_gen') == 'Si_SKA':
        gen = Si_SKAGen()
    elif launcher.getParameterString('event_gen') == 'GriffGen':
        gen = Gen.create()
        gen.input_file=launcher.getParameterString("griff_file")
        gen.primary_only = False
    elif launcher.getParameterString('event_gen')=='energyGen':
        gen = energyGen()

    elif launcher.getParameterString('event_gen')=='SinglePath':
        gen = SinglePath()
    elif launcher.getParameterString('event_gen')=='ThermalizedGammaGen':
        gen = ThermalizedGammaGen()
    elif launcher.getParameterString('event_gen')=='AmBeGen':
        gen = AmBeGen()
    elif launcher.getParameterString('event_gen')=='ThermalizedGen':
        gen = ThermalizedGen()
    elif launcher.getParameterString('event_gen')=="SiliconGen":
        import G4StdGenerators.FlexGenDefaultSpherical
        gen = G4StdGenerators.FlexGenDefaultSpherical.create()
    else:
        import G4StdGenerators.FlexGenDefaultSpherical
        gen = G4StdGenerators.FlexGenDefaultSpherical.create()
        # gen.particleName = 'neutron'
        # print(gen.__dict__)
        #gen.pdgCode = 2112
        # gen.fixed_energy_eV = 200e3

    #filter:
    #if launcher.getParameterString('event_gen') =='energyGenPKA':
    #    import G4CollectFilters.StepFilterPKA as F
    #    launcher.setFilter(F.create())
    # if launcher.getParameterString('event_gen') =='ElectronGenSKA':
        # launcher.setFilter("trk.")
    launcher.setGen(gen)
    # if launcher.getParameterString('event_gen') == 'energyGen':
    #     f = F.create()
    #     f.prestep_minEkin_eV = 21
    #     launcher.setFilter(f)
    
    #general stuff:
    #launcher.cmd_preinit('/process/eLoss/StepFunction 0.1 0.0001 um')
    #launcher.cmd_preinit('/process/eLoss/minKinEnergy 0.01 eV')
    #launcher.cmd_postinit('/run/setCutForAGivenParticle proton 0 um')
    #launcher.cmd_postinit('/run/setCut 0 um')
    #launcher.cmd_preinit('/cuts/setLowEdge 1 eV')
    #launcher.cmd_preinit('/run/setCut 1 eV')
    launcher.setOutput('silicon','REDUCED')
    
    #launch:
    launcher.go()
