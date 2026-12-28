import sys,os,re; S=os.environ['S']; sys.path[:0]=[S+'/tmp1/mv',os.environ['L']+'/r/C_UNDEADFELLOW_1']; sys.dont_write_bytecode=True
from v import allrun
from mkp import *
import struct
src=open(os.environ['L']+'/r/copychk.sh').read(); i=src.index('def obj(p):'); exec(src[i:src.index('def moved',i)])
F=['/O2','/Oy','/W3','/Og-','/d2vol8']; REF=obj(S+'/tmp1/uf/fin/00ef87d0.obj'); LEAF='?Main@CUndeadFellow@CPersonalScript_EmptyScript@NScript@@EAEXXZ'
def meas(V):
    J=[('und/'+re.sub(r'\W','_',n),t,f,[]) for n,t,f in V]
    for (n,_,_),(d,r) in zip(V,allrun(J,3)):
        if isinstance(r,str): print('%-26s NO OBJECT %s'%(n,r[-200:].replace('\n',' '))); continue
        o=obj(S+'/tmp1/mv/o/'+d+'/x.obj'); x=['%s %s>%s'%(q[:46],len(REF[q][0]) if q in REF else '-',len(o[q][0]) if q in o else '-') for q in sorted(set(REF)|set(o)) if REF.get(q)!=o.get(q)]
        print('%-26s own %s %d | functions %d differ from main\'s %d: %s'%(n,'SAME' if o[LEAF]==REF[LEAF] else 'OTHER',len(o[LEAF][0]),len(o),len(x),'; '.join(x)[:420]),flush=True)
