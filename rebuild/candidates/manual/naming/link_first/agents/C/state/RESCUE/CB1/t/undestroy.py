"""undestroy.py KIT ADDR...: DESTROYS.tsv lines for unwind rows: what each one destroys, read from Fable.exe's instructions and the names of the kit's HAND.tsv and the export's self names"""
import os,sys,re,glob,struct,subprocess
import capstone
L=os.environ['L']; k=sys.argv[1]; K=L+'/k/%s/'%k; H=glob.glob(L+'/v12/kt/head_*')[0]
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
S=[struct.unpack_from('<IIII',b,o+40*i+8) for i in range(ns)]
def rd(a,n):
    for vs,va,rs,ro in S:
        if va+0x400000<=a<va+0x400000+rs: return b[ro+a-va-0x400000:ro+a-va-0x400000+n]
N={}
for l in open(H+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    q=l.split('\t'); N[q[0]]=q[1]
for f in glob.glob(H+'/rebuild/src/compiled/00/*/*.cpp'):
    a=f[-12:-4]
    if a in N: continue
    m=re.search(r'^// Leaf: (\S+)',open(f,encoding='utf-8',errors='replace').read(),re.M)
    if m: N[a]=m[1]
for f in glob.glob(L+'/k/C_PK*/HAND.tsv')+[K+'HAND.tsv']:
    for l in open(f):
        q=l.rstrip('\n').split('\t')
        if len(q)==4 and re.match('00[0-9a-f]{6}$',q[3]): N[q[3]]=q[2]
def human(s): return subprocess.run(['llvm-undname','--no-access-specifier','--no-calling-convention','--no-return-type','--no-member-type',s],capture_output=True,text=True).stdout.strip().split('\n')[-1]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); R=[]
for a in sys.argv[2:]:
    A=int(a,16); off=0; base='?'; d=None; push=False; txt=[]
    for i in md.disasm(rd(A,32),A):
        txt.append(i.mnemonic+' '+i.op_str); m=i.mnemonic; s=i.op_str
        x=re.match(r'(\w+), (?:dword ptr )?\[ebp ([-+]) (0x[0-9a-f]+|\d+)\]',s)
        if m=='mov' and x: base='slot'+x[2]+x[3]
        elif m=='lea' and x: base='local'
        elif m=='add' and s.startswith('ecx, '): off=int(s.split(', ')[1],0)
        elif m=='push': push=True
        if m in('jmp','call'): d=int(s,16) if s.startswith('0x') else None; break
    h='%08x'%d if d else None; n=N.get(h)
    if not n: print('LOOK',a,h,'no name',txt); continue
    u=human(n); c=re.sub(r'\b(class|struct) ','',u)
    if push and 'operator delete' in c: R.append((a,'It frees the memory of the object whose constructor failed (0x%s).'%h.upper())); print('LOOK',a,'operator delete: name the class by hand'); continue
    if '::~' not in c: print('LOOK',a,h,c,txt); continue
    cl=c[:c.rindex('::~')].replace('(void) const','').replace(' *','*'); cl=re.sub(r"<(\w+), ([^&]*)&\[thunk\]: `vcall'\{0, \{flat\}\}>",r'<\1, \2&\1::GetIndexSlot>',cl)
    w='the local %s'%cl if base=='local' else ('the %s part of the member under construction'%cl if base[4]=='+' else 'the %s at +0x%02X'%(cl,off))
    R.append((a,'It destroys %s (0x%s).'%(w,h.upper()))); print(a,R[-1][1],'|',' ; '.join(txt))
f=K+'DESTROYS.tsv'; old=dict(l.rstrip('\n').split('\t') for l in open(f)) if os.path.exists(f) else {}; old.update({x:y for x,y in R if x not in old}); open(f,'w').write(''.join('%s\t%s\n'%z for z in sorted(old.items())))
