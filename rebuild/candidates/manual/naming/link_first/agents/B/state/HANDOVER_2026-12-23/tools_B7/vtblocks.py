# vtblocks.py : per class table one block for VT_QUESTION.md (slots of the emitted ??_7 v the retail table v the landed rows' own names)
import os,sys,struct,subprocess,re
W=os.environ['W']; B='LANEROOT/p9_b7/'; E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(ns)]
def dw(va):
    for vs,v,rs,rp in SEC:
        if v+0x400000<=va<v+0x400000+rs: return struct.unpack_from('<I',E,rp+va-v-0x400000)[0]
self_={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'/rebuild/oracles/self_symbols.tsv') if l.count('\t')>1}
import json,glob
HP=json.load(open(B+'ktm/out/_work/head_pairs.json')); HP=HP.get('pairs',HP); CAT=set(re.findall(r"Address = '(\w{8})'",open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()))
def own(a):   # the landed row's own symbol: self_symbols.tsv, else the respell scan of HEAD, else the source's Leaf line
    if a not in CAT: return None
    if a in self_: return self_[a]
    if HP.get(a+'#self'): return HP[a+'#self']
    f=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%a); m=f and re.search(r'^// *Leaf: *(\S+)',open(f[0],errors='replace').read(),re.M); return m[1] if m else '(landed, symbol not listed)'
BI={}; WIT={}
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv'):
    f=l.rstrip('\n').split('\t'); BI.setdefault(f[1],set()).add(f[0]); WIT.setdefault((f[0],f[1]),f[2])
def kitnames(k):
    R={}
    for l in open(B+k+'/HAND.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>3 and q[0]==q[3]: R[q[0]]=q[2]
    return R
def tables(o):
    t=subprocess.run(['llvm-objdump','-r',o],capture_output=True,text=True).stdout; sy=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout
    num={}
    for b in sy.split('Symbol {')[1:]:
        n=re.search(r'Name: (\S+)',b); s=re.search(r'Section: (\S+) \((-?\d+)\)',b); 
        if n and s and n[1].startswith('??_7') and int(s[2])>0: num[int(s[2])]=n[1]
    ro=subprocess.run(['llvm-readobj','--relocations','--expand-relocs',o],capture_output=True,text=True).stdout; out={}
    for m in re.finditer(r'Section \((\d+)\) \S+ \{(.*?)\n  \}',ro,re.S):
        i=int(m[1])
        if i in num: out[num[i]]=[(int(a,16),s) for a,s in re.findall(r'Offset: 0x([0-9A-Fa-f]+).*?Symbol: (\S+)',m[2],re.S)]
    return out
J=[(k,a) for k,L in (('ko2/out_stream','') ,) for a in ()]
J=[('ko2',a) for a in ('00c73ea0','00c88890')]+[('kss',a) for a in '00ce0ec0 00d2d7b0 00d2d900 00d732c0 00e5fcb0 00e5fce0 00e5fd10 00ee1be0 00e37660 00e57a80'.split()]
RT={s:a for a,S in BI.items() for s in S if s.startswith('??_7')}
BL={}
for k,a in J:
    for t,sl in tables(B+k+'/no/%s.obj'%a).items():
        if RT.get(t) and dw(int(RT[t],16)-4) is not None: BL.setdefault(t,[]).append((k,a,sl))
for t,U in BL.items():
    if RT[t] in ('01238c8c','0126008c','0127094c'): continue   # these have a type descriptor: the gate tool finds them and says OK
    va=RT[t]; K=kitnames(U[0][0]) if U[0][0]!='ko2' else {}; w=WIT.get((t,va)); print('### %s  %s'%(va,t)); print('- Emitted by:',' '.join(a for _,a,_ in U)); print('- Stored by (landed witness of the binding): %s `%s`'%(w,own(w)))
    print('| Slot | Retail | Name in the kit | Name of the landed row | Equal |\n|---|---|---|---|---|'); same=all(x[2]==U[0][2] for x in U)
    if not same: print('(objects differ in their slots)')
    for off,s in sorted(U[0][2]):
        r='%08x'%dw(int(va,16)+off); L=own(r); n=s.replace('??_E','??_G',1) if s.startswith('??_E') else s
        eq='yes' if n==L else 'yes, landed binding' if n in BI.get(r,()) or s in BI.get(r,()) else 'yes, named in this kit' if K.get(r)==n else ('no row' if not L else 'NO')
        print('| %d | %s | `%s` | %s | %s |'%(off//4,r,n,'`%s`'%L if L else '-',eq))
    print()
