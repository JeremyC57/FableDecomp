import sys,os,re,subprocess
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf7 import *
def rep(J):
    goc(J)
    for j in J:
        o=T0+'/o/'+j[0]+'/x.obj'
        if not os.path.exists(o): continue
        r=subprocess.run(['python3',os.environ['L']+'/t/homes.py',o],capture_output=True,text=True).stdout
        print(j[0],[re.sub(r'.*DIFFERS (\S{0,34})\S* .*?, (\d+)\).*(used|unused)$',r'\1 \2',l) for l in r.splitlines() if 'DIFFERS' in l])
if __name__=='__main__':
    J=[]; AF='\ninline CScriptGameResourceObjectScriptedThingBase::~CScriptGameResourceObjectScriptedThingBase() { }\n'
    for sp in (0,):
        t=HEAD%(A+D+O+X+PD,SP(sp))
        for v in (8,11,12,13,14,15): J.append(('u8_af_v%d'%v,'#define BUD\n'+ret(t)+AF,P+['/d2vol%d'%v],[]))
    rep(J)
