# mkmode.py <batchdir> <addr> [hdr-defines,...]: an NCreatureMode::CModeX::Alloc(CThing&) row (call shape) + test + spec line.
# With a header (pool column) and defines: includes it. Without: the NF462 form (class in the row on its RTTI direct base CModeStandBase
# or CTCCreatureModeManager::CModeBase, ctor + GetType + Alloc declared, own members opaque).
import sys,os,re,subprocess
W=os.environ['W']; EXE=os.environ['FABLE_EXE']; A=os.environ['A']
d,a=sys.argv[1:3]; defs=sys.argv[3].split(',') if len(sys.argv)>3 and sys.argv[3] else []
pool={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv')}
r=pool[a]; n=int(r[1]); full=r[2]; cls=full.split('::')[-1]; hdr=r[11]
dis=subprocess.run(['objdump','-d','-M','intel',f'--start-address=0x{a}',f'--stop-address=0x{int(a,16)+n:x}',EXE],capture_output=True,text=True).stdout
ins=[l.split('\t')[-1].strip() for l in dis.splitlines() if re.match(r'\s+[0-9a-f]+:\t',l)]
exp=['push   esi','push','mov    esi,ecx','call   0xbfea1a','add    esp,0x4','test   eax,eax','je','push   esi','mov    ecx,eax','call','pop    esi','ret','xor    eax,eax','pop    esi','ret']
assert len(ins)==len(exp) and all(i.startswith(e) for i,e in zip(ins,exp)),ins
size=int(ins[1].split()[-1],16); ctor=ins[9].split()[-1][2:].zfill(8).upper()
def sets(sym):
    p=subprocess.run(['grep','-hF',sym,W+'/ghidra_out/egor_pdb_names.tsv',W+'/ghidra_out/fablewin_pdb_names.tsv'],capture_output=True,text=True).stdout
    e=any(l.rstrip('\n').split('\t')[1]==sym for l in open(W+'/ghidra_out/egor_pdb_names.tsv') if sym in l)
    f=any(l.rstrip('\n').split('\t')[1]==sym for l in open(W+'/ghidra_out/fablewin_pdb_names.tsv') if sym in l)
    return ' + '.join(x for x,y in (('Ego_r.pdb',e),('FableWin.pdb',f)) if y)+('' if e and f else ' (one PDB)') if (e or f) else None
leaf=f'?Alloc@{cls}@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z'; cs=f'??0{cls}@NCreatureMode@@QAE@AAVCThing@@@Z'
ls=sets(leaf); cts=sets(cs); assert ls and cts,(ls,cts)
# landed ctor row leaf
import glob
cf=glob.glob(f'{W}/rebuild/src/compiled/{ctor[0:2].lower()}/{ctor[2:4].lower()}/*_{ctor.lower()}.cpp')
cl=re.search(r'// Leaf: (\S+)',open(cf[0]).read()).group(1) if cf and re.search(r'// Leaf: (\S+)',open(cf[0]).read()) else '?'
head=f'''// NCreatureMode::{cls}::Alloc(CThing& thing) -- the mode registry factory: a new {cls} for `thing` (operator new(0x{size:x}) 0x00BFEA1A,
//   null-checked, then the constructor 0x{ctor}), returned as its CTCCreatureModeManager::CModeBase
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {n} bytes: push esi ; push 0x{size:x} ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call {cls}::{cls}(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: {ls} {leaf} (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor {cs} ({cts}; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x{ctor}{" (leaf "+cl+")" if cl not in (cs,"?") else ""}.
'''
if hdr and defs:
    body=''.join(f'#define {x}\n' for x in defs)+f'#include "{hdr}"\n'
    model=''
else:
    rt=[l.split('\t') for l in open(W+'/ghidra_out/rtti_bases.tsv') if l.startswith(f'.?AV{cls}@NCreatureMode@@\t')][0]
    base=rt[3].split('@')[0]
    if base=='CModeStandBase':
        body='#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS\n#define FABLE_RETAIL_CMODESTANDBASE\n#include "engine/CTCCreatureModeManager.h"\n#include "engine/CModeStandBase.h"\n'
        bdecl='CModeStandBase'; bnote='CModeStandBase@0 : CTCCreatureModeManager::CModeBase@0) from the shared engine/CModeStandBase.h (FABLE_RETAIL_CMODESTANDBASE)'
    elif base=='CTCCreatureModeManager::CModeBase':
        body='#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS\n#include "engine/CTCCreatureModeManager.h"\n'
        bdecl='CTCCreatureModeManager::CModeBase'; bnote='CTCCreatureModeManager::CModeBase@0) from the shared engine/CTCCreatureModeManager.h'
    else: sys.exit(f'{a} {cls}: base {base} has no shared header path here')
    head+=f'''// Model (the NF462 form, ruling r460a; landed precedents 0x0073EC10, 0x00743680): {cls} has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AV{cls}@NCreatureMode@@ : {bnote},
//   over the containers-free view of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS). Declared: the ctor, the GetType
//   override (CModeBase slot 1 is pure) and Alloc; own members opaque. No cast: CModeBase is at offset 0.
'''
    model=f'''class {cls} : public {bdecl} {{
public:
    {cls}(CThing& thing);{" "*max(1,30-len(cls))}// 0x{ctor}
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x{size:x} - sizeof({bdecl})];   // sizeof({cls}) = 0x{size:x}
}};
'''
src=head+body+'namespace NCreatureMode {\n'+model+f'''CTCCreatureModeManager::CModeBase* __fastcall {cls}::Alloc(CThing& thing)
{{
    return new {cls}(thing);
}}
}}
'''
tst=f'''#include <cstdio>
struct Thing {{ int id; }};
static Thing* g_owner = 0;
struct Base {{ virtual ~Base() {{}} }};
struct Mode : Base {{ Mode(Thing& t) {{ g_owner = &t; }} char pad[0x{size-4:x}]; }};
static Base* Alloc(Thing& t) {{ return new Mode(t); }}
int main()
{{
    Thing t = {{ 7 }};
    Base* b = Alloc(t); if (!b || g_owner != &t || sizeof(Mode) != 0x{size:x}) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}
    delete b;
    std::printf("{a}_TEST PASS\\n");
    return 0;
}}
'''
os.makedirs(d+'/src',exist_ok=True)
open(f'{d}/src/{a}.cpp','w').write(src); open(f'{d}/src/{a}_test.cpp','w').write(tst)
sp=d+'/spec.tsv'; old=open(sp).read() if os.path.exists(sp) else ''
old='\n'.join(l for l in old.splitlines() if l and not l.startswith(a))
open(sp,'w').write((old+'\n' if old else '')+f'{a}\t{full}\t{n}\t{leaf}\t??2@YAPAXI@Z;{cs}\n')
print(a,cls,hex(size),ctor,ls,'|',cts,'| ctor leaf',cl)
