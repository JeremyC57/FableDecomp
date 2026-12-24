"""strongcmp.py : the strong template copies of the five rows of gd11 against Fable.exe at their homes"""
import os,sys
sys.path.insert(0,os.environ['KEEP']); sys.argv[1:]=[]
import curetable as C
b=open(os.environ['FABLE_EXE'],'rb').read(); H={'GetDef@VCThingBaseDef':0x42af3c,'GetSubDef@VCVillagePeopleDef':0x512fe0,'GetSubDef@VCCreatureDef':0x485815}
for a in ('00659164','0071da70','00811470','008115a0','008ed1f0'):
  n=C.read(os.environ['L']+'/gsd/n/%s.obj'%a)[0]
  for k in n:
    for t,h in H.items():
      if k.startswith('??$'+t+'@@'):
        v=n[k]; x=v[0]; x=bytes.fromhex(x) if isinstance(x,str) else x; o=h-0x400000; m={i for r in v[1] for i in range(r[0],r[0]+4)}
        print(a,t,'selection',v[2],len(x),'bytes, differ at',[hex(i) for i in range(len(x)) if i not in m and x[i]!=b[o+i]][:6],len(v[1]),'relocations')
