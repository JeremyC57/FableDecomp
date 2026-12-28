import sys,os,re,subprocess
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf6 import *
PD='#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY\n'; I='#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY\n'
if __name__=='__main__':
    print('retail         [1003] ....CCC...aaaaaaaa..dbdb......CT.........S.TT  (order by address)')
    J=[]
    for k,(a,b) in {'a':(A+D+X+PD,''),'i':(A+D+X+PD+I,''),'o':(A+D+O+X+PD,'')}.items():
        for sp in (0,1):
            t=HEAD%(a,b+SP(sp))
            for v in (7,8,10,16): J.append(('u7_%s%d_v%d'%(k,sp,v),'#define BUD\n'+ret(t),P+['/d2vol%d'%v],[]))
    goc(J)
    for j in J:
        o=T0+'/o/'+j[0]+'/x.obj'; r=subprocess.run(['python3',os.environ['L']+'/t/homes.py',o],capture_output=True,text=True).stdout
        print(j[0],[re.sub(r'.*DIFFERS (\S{0,60})\S* .*?, (\d+)\).*(used|unused)$',r'\1 \2 \3',l) for l in r.splitlines() if 'DIFFERS' in l])
