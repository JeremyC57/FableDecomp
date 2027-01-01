"""body.py DIR FROMDIR NAME[=stub]..: in the unit of FROMDIR replace the body of CTCInventoryWeapons::NAME by a stand-in (measurement only)"""
import sys,glob,os,shutil
d,fr,names=sys.argv[1],sys.argv[2],sys.argv[3:]
if os.path.exists(d): shutil.rmtree(d)
os.makedirs(d); shutil.copytree(fr+'/rebuild',d+'/rebuild'); shutil.copy(fr+'/rows',d+'/rows')
p=glob.glob(d+'/rebuild/src/compiled/00/5c/*_005c3e91.cpp')[0]; t=open(p,encoding='latin1').read(); q=t.index('#pragma optimize("s", on)\n\n'); t=t[:q]+'#pragma optimize("s", on)\nvoid StandInBody();\n\n'+t[q+27:]
for n in names:
    i=t.index('CTCInventoryWeapons::%s('%n); i=t.rindex('\n',0,i)+1; a=t.index('\n{\n',i)+1; b=t.index('\n}\n',a)+3
    ret='    return CCountedPointer<NUISystem::CComponent>();\n' if t[i:].startswith('CCounted') else ''
    t=t[:i]+'#pragma auto_inline(off)\n'+t[i:a]+'{\n    StandInBody();\n'+ret+'}\n#pragma auto_inline(on)\n'+t[b:]
open(p,'w',encoding='latin1',newline='').write(t)
