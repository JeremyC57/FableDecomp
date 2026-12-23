"""selfcheck.py: (1) every home function as built == Fable.exe at its address (relocated fields left out); (2) every row's own function likewise. -> tmp/selfcheck.tsv lists what does not match
negative test: with --mutate one byte of each function is changed and every one must be reported"""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from rig import *
from names import EXE,SELF
mut='--mutate' in sys.argv
def eq(f,a):
    o=int(a,16)-0x400000; r=bytearray(EXE[o:o+f.n]); m=bytearray(f.masked)
    for off,ty,_,_ in f.rel:
        r[off:off+4]=b'\0'*4
    if mut: m[0]^=1
    return bytes(r[:f.n])==bytes(m)
bad=[];ok=0;H=set()
for r in rows():
    F=funcs(opath(r[2])); H.add(r[2])
    if r[1] not in F: bad.append(('home',r[2],r[1],'absent')); continue
    if eq(F[r[1]],r[2]): ok+=1
    else: bad.append(('home',r[2],r[1],'differs from retail; self='+SELF.get(r[2],'')))
print('homes ok',ok,'bad',len(bad)); ok2=0;nb=len(bad)
for a in open(ME+'/tmp/all.txt').read().split():
    if a in H: continue
    F=funcs(opath(a)); s=SELF.get(a,'')
    if s not in F:
        m=re.search(r'^//\s*Leaf:\s*(\S+)',source(a),re.M); s=m[1] if m else s
    if s not in F: bad.append(('own',a,s,'absent')); continue
    if eq(F[s],a): ok2+=1
    else: bad.append(('own',a,s,'differs'))
print('own ok',ok2,'bad',len(bad)-nb)
if not mut: open(ME+'/tmp/selfcheck.tsv','w').write('\n'.join('\t'.join(b) for b in bad)+'\n')
