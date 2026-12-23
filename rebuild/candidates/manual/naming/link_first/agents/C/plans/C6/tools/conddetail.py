"""conddetail.py : for each conditional edit: compile it once more; per added pick-any copy its retail address (decoded from Fable.exe through a caller whose bytes are placed), the landed row there, and who uses it."""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from probe import *
import refs
EXE=open(os.environ['FABLE_EXE'],'rb').read()
g=open(ME+'/tmp/cond.tsv','w');g.write('row\tfor_copy\tedit\tadded\tretail\tlanded_there\tused_by\n')
for a,i,c in json.load(open(ME+'/tmp/cond.json')):
    src=open(ME+'/tmp/s2/%s.cond%d.cpp'%(a,i)).read(); e=build(a,'try',src=src,force=True)
    if e: print('ERR',a,e[:100]); continue
    N=funcs(opath(a,'try')); o=own(a,N); allr=refs.allrefs(opath(a,'try'))
    for m in c['added']:
        va='';use=set()
        for f,F_ in N.items():
            for x in F_.rel:
                if x[2]!=m or f==m: continue
                use.add('own function' if f==o else 'copy '+f[:60])
                base_=a if f==o else next((h for h in ADDR.get(f,()) if h in CAT and os.path.exists(opath(h)) and f in hf(h) and verdict(F_,hf(h)[f])=='EQ'),None)
                if base_ and not va:
                    p=int(base_,16)+x[0]; w=struct.unpack_from('<i',EXE,p-0x400000)[0]; va='%08x'%((w+p+4)&0xffffffff if x[1]==20 else w&0xffffffff)
        if any(k=='data' for _,k in allr.get(m,set())|(allr.get('??_E'+m[4:],set()) if m.startswith('??_G') else set())): use.add('class table or data')
        L=''
        if va in CAT:
            q=re.search(r'^//\s*Leaf:\s*(\S+)',source(va),re.M); L=SELF.get(va) or (q[1] if q else CAT[va][0])
        g.write('\t'.join([a,c['for_'],c['kind']+' '+c['note'][:80],m,va or 'unknown',L or 'no row' if va else '',', '.join(sorted(use)) or 'not used by a placed function'])+'\n')
