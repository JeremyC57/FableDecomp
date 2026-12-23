"""hdrgain.py: the landing gate's shared-header stop (kit/hdr_gate.py: verify_and_land.shared_header_redefinitions + GENERIC_STRUCT) on every patched row, HEAD text v. patched
text (ov2) -> data/hdrgain.tsv (row, gained warnings). A row listed here would be refused at landing as it stands."""
import sys,glob; sys.path[:0]=['.','pylib']
from base import *
import hdrgain_f as HF; G=HF.G

out=[]; n=0
for p in sorted(glob.glob(ME+'/blocks/rows/*.patch')):
    a=os.path.basename(p)[:-6]; q='rebuild/src/compiled/'+ent[a]['Source'].replace('\\','/'); n+=1
    o=open(W+'/'+q,encoding='latin1').read(); t=open(ME+'/ov2/'+q,encoding='latin1').read(); m=ent[a].get('Module','')
    g=HF.gain(a,t)
    if g: out.append((a,' ; '.join(sorted(g))))
open(ME+'/data/hdrgain.tsv','w').write('row\tgained\n'+''.join('\t'.join(x)+'\n' for x in out)); print(n,'rows',len(out),'gain a warning')
print(G.warnings('class CResource { public: int x; };\n','rebuild/src/compiled/x.cpp','CResource'))
