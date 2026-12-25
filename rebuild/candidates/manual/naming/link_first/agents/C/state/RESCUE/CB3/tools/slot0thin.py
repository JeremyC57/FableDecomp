"""slot0thin.py TABLES.tsv OUTDIR: for each table whose slot 0 is a landed deleting destructor under a made-up name, writes a thin row OUTDIR/<home>.cpp of the row that constructs the class
(first landed row of the table whose own name is ??0, else ??1, else the first). The check (tabver / ver.sh) decides whether it stands."""
import sys,os,re,struct,glob
D='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/'; H=D+'ht/'; T,O=sys.argv[1:3]; os.makedirs(O,exist_ok=True)
S={}
for l in open(H+'rebuild/oracles/self_symbols.tsv'):
    c=l.rstrip('\n').split('\t'); S[c[0]]=c[1]
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',b,o+40*i) for i in range(n)]
def rd(va,k):
    r=va-0x400000
    for nme,vs,v,rs,p in sec:
        if v<=r<v+max(vs,rs): return b[p+r-v:p+r-v+k]
P={}
for f in glob.glob(H+'rebuild/src/compiled/*/*/*.cpp'): P[f[-12:-4]]=f
seen={}
for l in open(T):
    t,nm,_,rows=l.rstrip('\n').split('\t')[:4]; rows=rows.split(',')
    m=re.match(r'\?\?_7((?:\w+@)+)@6B(?:\w+@)*@?$',nm)
    s0='%08x'%struct.unpack('<I',rd(int(t,16),4))[0]; own=S.get(s0)
    x=rd(int(s0,16),5)
    if own is None: print(t,nm,'slot 0',s0,'no landed row'); continue
    if re.match(r'\?\?_[GE]',own): continue
    if not m: print(t,nm,'slot 0',s0,own,'BY HAND (name of the table)'); continue
    if x[:2]==b'\x81\xe9' or x[:2]==b'\x83\xe9': print(t,nm,'slot 0',s0,own,'thunk, by hand'); continue
    if s0 in rows: print(t,nm,'slot 0',s0,'is a row of the list'); continue
    c=m[1]; e=[r for r in rows if S.get(r,'').startswith('??0'+c)] or [r for r in rows if S.get(r,'').startswith('??1'+c)] or rows; e=e[0]; cls='::'.join(reversed(c.strip('@').split('@')))
    d=[r for r in S if False]
    if s0 in seen: print(s0,'two tables',seen[s0],t); continue
    seen[s0]=t; w='constructor' if S.get(e,'').startswith('??0') else 'destructor' if S.get(e,'').startswith('??1') else 'function'
    open(f'{O}/{s0}.cpp','w').write(f"""// {cls}::`scalar deleting destructor'(unsigned int flags) -- the destructor of the class, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_G{c}@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x{s0.upper()}, slot 0 of the class table 0x{t.upper()} of {cls}.
// TU: VC7.1 writes the function beside the class table. The file of the {w} 0x{e.upper()} stores the table; that file is included with no code of its own.
#include "../src/compiled/{P[e][len(H+'rebuild/src/compiled/'):]}"
"""); print(s0,cls,'thin row of',e,'was',own)
