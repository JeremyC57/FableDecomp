from pick import *
R=pickle.load(open(BD+'ex.pkl','rb'))
for A in('0143bc78','0143bc2c','01238c6c','0143e8e0','004292c0','00c351b0'):
    S=sorted({e[0] for v in R.values() for e in v if e[1]==A});print(A,len(S),S)
f=SXF['00c6cc60'];print(current(f)[0])
