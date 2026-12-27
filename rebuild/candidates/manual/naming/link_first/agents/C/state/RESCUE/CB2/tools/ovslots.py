#!/usr/bin/env python3
# ovslots.py TABLE LEN [BASETABLE BASELEN] : the slots of a class table in Fable.exe that differ from the base's, with the name of the home at HEAD (wt_cb2_h) and the PDBs' spelling of the same member name in the class (arg 5)
import struct,re,sys,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; b=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
sec=[struct.unpack_from('<IIII',b,o+40*i+8) for i in range(n)]
def rd(va):
    for vs,v,rs,r in sec:
        if v<=va-0x400000<v+rs: return struct.unpack_from('<I',b,r+va-0x400000-v)[0]
se={}
for l in open(S+'wt_cb2_h/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t'); se[q[0]]=q[1]
fm={m[1]:f for f in subprocess.run(['git','ls-files','rebuild/src/compiled'],cwd=S+'wt_cb2_h',capture_output=True,text=True).stdout.split() if (m:=re.search(r'_([0-9a-f]{8})\.cpp$',f))}
def nm(a):
    if se.get(a,'none')!='none': return se[a]
    if a in fm:
        m=re.search(r'^// Leaf: (\S+)',open(S+'wt_cb2_h/'+fm[a],encoding='latin1').read(),re.M); return 'L '+(m[1] if m else '-')
    return 'NOROW'
t,k=int(sys.argv[1],16),int(sys.argv[2]); P=['%08x'%rd(int(sys.argv[3],16)+4*i) for i in range(int(sys.argv[4]))] if len(sys.argv)>4 else []
pdb=open(S+'research/pdbnames/Ego_r.txt',encoding='latin1').read().split('\n') if len(sys.argv)>5 else []
for i in range(k):
    a='%08x'%rd(t+4*i)
    if i<len(P) and a==P[i]: continue
    x=nm(a); m=re.match(r'(?:L )?\?(\w+)@',x); y=''
    if pdb and m: y=' | '.join(l for l in pdb if l.startswith('?%s@%s@@'%(m[1],sys.argv[5])))
    print(i,a,x[:110],'' if y and y in x else '=> '+y if y else '')
