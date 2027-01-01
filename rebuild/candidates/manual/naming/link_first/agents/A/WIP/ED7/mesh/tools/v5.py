from v4 import *
A='    PD3DDevice->SetStreamSource(0, 0, 0, 0);\n    PD3DDevice->SetIndices(0);\n'
def fl(t,x): assert t.count(A)==1; return t.replace(A,x)
H=helpers(T)
V={'hr_decl_init':'    long hr = PD3DDevice->SetStreamSource(0, 0, 0, 0);\n    hr = PD3DDevice->SetIndices(0);\n',
'hr_sep':'    long hr;\n    hr = PD3DDevice->SetStreamSource(0, 0, 0, 0);\n    hr = PD3DDevice->SetIndices(0);\n',
'hr_two':'    long hr = PD3DDevice->SetStreamSource(0, 0, 0, 0);\n    long hr2 = PD3DDevice->SetIndices(0);\n'}
if __name__=='__main__':
    print('plain',unit('m',mag(H,None)))
    for k,x in V.items(): print(k,unit('m',mag(fl(H,x),None)))
