# tabfix.py SRCDIR TRY.tsv OUTLIST: drafts whose only fault is a deleting destructor: (1) Fable.exe's ??_GX is `call ~X ; free` -> declare `virtual ~X();` with its address, (2) ??_G of CIntelligentPointer<T> has the other size setting -> `#pragma optimize` line at the end. Reads uc/gcmp-like facts from Fable.exe and the draft's object.
import os,sys,re,subprocess,struct
L=os.environ['L'];LT=os.environ['LT'];os.chdir(os.environ['W']); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
from capstone import *; md=Cs(CS_ARCH_X86,CS_MODE_32); nm={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    c=l.split('\t'); nm.setdefault(c[0],c[1])
d=open(os.environ['FABLE_EXE'],'rb').read(); e=struct.unpack_from('<I',d,0x3c)[0]; k=struct.unpack_from('<H',d,e+6)[0]; o=e+24+struct.unpack_from('<H',d,e+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(k)]
def rd(a,n):
    for vs,va,rs,ro in S:
        if va<=a-0x400000<va+rs: return d[a-0x400000-va+ro:][:n]
SD,TRY,OUT=sys.argv[1:4]; done=[]; T={}
for l in open(TRY):
    c=l.rstrip('\n').split('\t'); T[c[0]]=c
for r,c in sorted(T.items()):
    if c[1]!='SAME' or len(c)<6 or 'NEQ' not in c[5]: continue
    p=f'{SD}/{r}.cpp'; t=open(p).read(); t0=t
    for m in re.finditer(r' 0 (?:BAD|OK) (\w{8}) \?\?_E(\S+?)@@UAEPAXI@Z NOTE \?\?_G bytes NEQ vs the retail slot \((\d+)',' '+c[5]):
        a=int(m[1],16); X=m[2]
        if X.startswith('?$CIntelligentPointer'):
            b=rd(a,40); n=next(x.address+x.size-a for x in md.disasm(b,a) if x.mnemonic=='ret'); l='#pragma optimize("%s", on)'%('' if n==30 else 's')
            if 'CIntelligentPointer<T>' not in t: t=t.rstrip('\n')+f'\n\n{l}   // the copy of CIntelligentPointer<T>\'s deleting destructor gets the setting that Fable.exe has for it; the function above is not affected\n'
            continue
        cs=[]
        for x in md.disasm(rd(a,60),a):
            if x.mnemonic=='call': cs.append(int(x.op_str,16) if x.op_str.startswith('0x') else -1)
            if x.mnemonic=='ret': break
        cls=X.split('@')[0]; t1=cs[0] if cs else 0
        if len(cs)!=2 or cs[1]!=0xbfe9bc or t1 in(0x686830,0x99a300,-1): continue
        if nm.get('%08x'%t1,'').startswith('??1') and not nm['%08x'%t1].startswith('??1'+cls+'@'): print(r,cls,'calls',nm['%08x'%t1]); continue
        g=re.search(r'(?:class|struct)(?: __declspec\(novtable\))? '+cls+r'\b[^;{]*\{[^\n]*\n(?:// Virtual[^\n]*\n)?(?:public:[^\n]*\n)?',t)
        if not g or re.search(r'~'+cls+r'\s*\(',t): print(r,cls,'no place or has a destructor'); continue
        t=t[:g.end()]+f'    virtual ~{cls}();   // 0x{t1:08X}, called by the deleting destructor 0x{m[1].upper()}\n'+t[g.end():]
    if t!=t0: open(p,'w').write(t); done.append(r)
open(OUT,'w').write('\n'.join(done)+'\n'); print(len(done),done)
