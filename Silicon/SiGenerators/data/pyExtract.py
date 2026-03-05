import SimpleHists as sh
import numpy as np
import matplotlib.pyplot as plt
def extract_integral(hist, threshold):
    contents, edges = hist.histogram()
    index = np.searchsorted(edges, threshold, side = 'right')
    return (centers_from_borders(edges)[index:],(contents[index:]))

def centers_from_borders(borders):
    """From histogram, calculates the centers of everything"""
    return borders[:-1] + np.diff(borders) / 2
string="1.5_electrons"
hist = (sh.HistCollection(string+".shist"))
recoil_hist=hist.hist("Recoil_spectra_Coulomb")
# recoil_hist.rebin(215)
# primary_hist=hist.hist("Recoil_spectra_Coulomb")
primary=15000000
n = 10000 #number_of_simulated
x,y = extract_integral(recoil_hist, 0.021)
norm=np.sum(y)
y=y/norm
Energy_eV=np.random.choice(x,n,p=y)*1000
# plt.figure()
# plt.plot(x,y)
# plt.show()
# print(x,y)
event_name=np.arange(n)
atom_number=np.ones(n)*14
x=np.zeros(n)
y=np.zeros(n)
z=np.zeros(n)
cosx=np.ones(n)
cosy=np.zeros(n)
cosz=np.zeros(n)
np.savetxt(string+".txt",np.c_[event_name, atom_number, Energy_eV, x,y,z, cosx,cosy,cosz])
