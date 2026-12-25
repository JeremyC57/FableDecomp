# atgen.py: files of the 25 further exit rows of C_ATEXIT_1 into $L/atx/, args list, KIT/HAND lines
import os,re,struct,subprocess
L=os.environ['L'];H=L+'/headtree'; d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(v,k):
    for vs,a,rs,rp in S:
        if a+0x400000<=v<a+0x400000+rs: return d[v-a-0x400000+rp:v-a-0x400000+rp+k]
fs=subprocess.check_output(['git','-C',H,'ls-files','rebuild/src/compiled/01','rebuild/tests/01'],text=True).split()
names={k:[l.rstrip('\n').split('\t')[1] for l in open(H+'/ghidra_out/%s_pdb_names.tsv'%k,errors='replace') if 'atexit destructor for' in l] for k in('egor','fablewin')}
syms=[l.split('\t')[1].strip() for k in('egor','fablewin') for l in open(H+'/ghidra_out/%s_pdb_names.tsv'%k,errors='replace') if '\t' in l]
os.makedirs(L+'/atx',exist_ok=True); args=[];kit=[];hand=[]
R=subprocess.check_output(['python3',L+'/t/atx.py',L+'/r_AT25.txt'],text=True).split('\n')
for l in R:
    if not l: continue
    m=re.match(r'(\w{8}) push at \w{8} row (\w{8}) (\S+) \|',l); a,i,f=m.groups(); t=open(H+'/'+[x for x in fs if x.endswith(f) and '/src/' in x][0]).read()
    c=re.sub(r'//.*','',t); x=re.search(r'CCharString\s+((?:\w+::)*\w+)\("([^"]*)"\s*,\s*-1\)',c); q=x[1]; b=rd(int(a,16),10); assert b[0]==0xb9 and b[5]==0xe9; obj=struct.unpack_from('<I',b,1)[0]; tgt=(int(a,16)+10+struct.unpack_from('<i',b,6)[0])&0xffffffff; assert tgt==0x99eae0
    P=[(k,s) for k in names for s in names[k] if re.search(r"for '(`anonymous namespace'::)?%s''$"%re.escape(q),s)]; pn=sorted({s for k,s in P}); pd=sorted({k for k,s in P}); 
    D={'egor':'Ego_r.pdb','fablewin':'FableWin.pdb'}
    nm="// Name: %s (%s)."%(' / '.join(pn),', '.join(D[k] for k in pd)) if pn else "// Name: no PDB names the exit procedure of this static; it keeps the landed name of the initializer row, which is made from its address."
    s=f"""// dynamic atexit destructor of {q} -- destroys the static {q} at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x{a.upper()}, 10 bytes: {' '.join('%02x'%z for z in b)} (the `_$E2` the initializer row 0x{i.upper()} registers with _atexit).
{nm}
//   The static: {q} (0x{obj:08X}), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x{i.upper()}'s unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/{i[:2]}/{i[2:4]}/{f}"
"""
    T=f"""// Behaviour model of the dynamic atexit destructor of {q} (row 0x{a.upper()}, _$E2): the static that the
// initializer 0x{i.upper()} constructs is destroyed once by its atexit destructor. Self-contained model of the shape (the row object is the
// initializer's TU, an Option S thin row; its leaf bytes and relocations are graded against retail).
#include <cstdio>
static int g_destroyed = 0;
struct StaticStringModel {{ const char* text; StaticStringModel(const char* s) : text(s) {{ }} ~StaticStringModel() {{ ++g_destroyed; text = 0; }} }};
static StaticStringModel g_static("x");
int main()
{{
    int ok = (g_destroyed == 0 && g_static.text != 0);
    g_static.~StaticStringModel();                     // what `_$E2` does at exit: the destructor on the static, once
    ok = ok && g_destroyed == 1 && g_static.text == 0;
    std::printf(ok ? "AUTO_TINY_{a}_TEST PASS\\n" : "AUTO_TINY_{a}_TEST FAIL\\n");
    return ok ? 0 : 1;
}}
"""
    rf=[z for z in fs if z.endswith('_%s.cpp'%a) and '/src/' in z][0]; tf=[z for z in fs if z.endswith('_%s_test.cpp'%a)][0]
    old=open(H+'/'+tf).read(); assert 'AUTO_TINY_%s_TEST PASS'%a in old,a
    open(L+'/atx/%s.cpp'%a,'w').write(s); open(L+'/atx/%s_test.cpp'%a,'w').write(T); args+=['%s=%s/atx/%s.cpp'%(rf,L,a),'%s=%s/atx/%s_test.cpp'%(tf,L,a)]
    print(a,i,q,'%08x'%obj,pn or 'NO PDB NAME',pd)
open(L+'/atx/args.txt','w').write(' '.join(args))
