# mkscript.py <batchdir> <addr> <includer row (path under $W/rebuild/src/compiled)>: an NScript level-script Alloc row in the AUTH30 R2 / nf88 form
# (preamble = the includer's #define/#include lines up to its include of the class header; + the class's _ALLOC_DECLS opt-in; a helper takes Alloc's address).
import sys,os,re,subprocess,glob
W=os.environ['W']; A=os.environ['A']; EXE=os.environ['FABLE_EXE']
d,a,inc=sys.argv[1:4]
pool={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv')}
r=pool[a]; n=int(r[1]); full=r[2]; cls=full.split('::')[-1]; hdr=r[11]; ctor=r[6]
dis=subprocess.run(['objdump','-d','-M','intel',f'--start-address=0x{a}',f'--stop-address=0x{int(a,16)+n:x}',EXE],capture_output=True,text=True).stdout
ins=[l.split('\t')[-1].strip() for l in dis.splitlines() if re.match(r'\s+[0-9a-f]+:\t',l)]
exp=['push   esi','push   edi','push','mov    esi,edx','mov    edi,ecx','call   0xbfea1a','add    esp,0x4','test   eax,eax','je','push   esi','push   edi','mov    ecx,eax','call','pop    edi','pop    esi','ret','pop    edi','xor    eax,eax','pop    esi','ret']
assert len(ins)==len(exp) and all(i.startswith(e) for i,e in zip(ins,exp)),ins
size=int(ins[2].split()[-1],16); assert ins[12].split()[-1][2:].zfill(8)==ctor,(ins[12],ctor)
def sets(sym):
    e=any(l.rstrip('\n').split('\t')[1:2]==[sym] for l in open(W+'/ghidra_out/egor_pdb_names.tsv') if sym in l)
    f=any(l.rstrip('\n').split('\t')[1:2]==[sym] for l in open(W+'/ghidra_out/fablewin_pdb_names.tsv') if sym in l)
    return ' + '.join(x for x,y in (('Ego_r.pdb',e),('FableWin.pdb',f)) if y)+('' if e and f else ' (one PDB)') if (e or f) else None
leaf=f'?Alloc@{cls}@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z'
cs=f'??0{cls}@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z'
ls,cts=sets(leaf),sets(cs); assert ls and cts,(ls,cts)
mac='FABLE_RETAIL_'+cls.upper()+'_ALLOC_DECLS'
src_inc=open(f'{W}/rebuild/src/compiled/{inc}').read().splitlines()
pre=[]; incaddr=re.search(r'_([0-9a-f]{8})\.cpp$',inc).group(1)
for l in src_inc:
    if l.startswith(('#define','#include')) and not l.startswith('#define FABLE_RETAIL_'+cls.upper()+'_ALLOC'):
        if l.startswith(f'#include "{hdr}"'):
            pre.append(f'#define {mac}'); pre.append(l); break
        pre.append(l)
else: sys.exit('includer has no include of '+hdr)
push=f'0x{size:x}'
src=f'''// NScript::{cls}::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new {cls}(data, game)
//   (operator new({push}) 0x00BFEA1A, null-checked, then the out-of-line constructor 0x{ctor.upper()}), returned as its CScriptBase
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {n} bytes, static __fastcall (data in ecx, the interface in edx): push esi ; push edi ; push {push} ;
//   mov esi,edx ; mov edi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ; push esi ; push edi ; mov ecx,eax ; call {cls}::{cls} ;
//   pop edi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Identity: {ls} {leaf} (public static __fastcall). Constructor {cs} ({cts}), the landed row 0x{ctor.upper()}.
// Model (EXTRA_RULES AUTH30 R2, the nf88 form): {hdr} with the add-only opt-in {mac}, which defines Alloc in the class (and declares the
//   constructor where the header does not); preamble = the opt-ins and includes of the landed includer 0x{incaddr.upper()} of the same header.
// Fidelity: scaffolding, not retail. CScriptInfoManager::RegisterScripts takes Alloc's address; the helper below does the same, so this TU emits the
//   in-class Alloc (a pick-any COMDAT, GOTCHAS nf88 / nf387).
'''+'\n'.join(pre)+f'''
namespace {{
typedef CScriptBase* (FABLE_FASTCALL *ScriptAllocFn)(CScriptDataBase*, CGameScriptInterfaceBase&);
ScriptAllocFn GetScriptAlloc() {{ return &NScript::{cls}::Alloc; }}
}}
'''
tst=f'''#include <cstdio>
struct Data {{ int id; }};
struct Game {{ int id; }};
struct Base {{ virtual ~Base() {{}} }};
static Data* g_data = 0; static Game* g_game = 0;
struct Script : Base {{ Script(Data* d, Game& g) {{ g_data = d; g_game = &g; }} char pad[0x{size-4:x}]; }};
static Base* Alloc(Data* d, Game& g) {{ return new Script(d, g); }}
int main()
{{
    Data d = {{ 1 }}; Game g = {{ 2 }};
    Base* b = Alloc(&d, g); if (!b || g_data != &d || g_game != &g || sizeof(Script) != 0x{size:x}) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}
    delete b;
    std::printf("{a}_TEST PASS\\n");
    return 0;
}}
'''
os.makedirs(d+'/src',exist_ok=True)
open(f'{d}/src/{a}.cpp','w').write(src); open(f'{d}/src/{a}_test.cpp','w').write(tst)
sp=d+'/spec.tsv'; old=open(sp).read() if os.path.exists(sp) else ''
old='\n'.join(l for l in old.splitlines() if l and not l.startswith(a))
open(sp,'w').write((old+'\n' if old else '')+f'{a}\t{full}\t{n}\t{leaf}\t??2@YAPAXI@Z;{cs};{leaf}\n')
print(a,cls,push,ctor,ls,'|',cts,'|',mac)
