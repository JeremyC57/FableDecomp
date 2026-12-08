# mkthing.py <batch> <addr> <Class> <ctoraddr> <size hex> <macros,...> <notes>: the CThing-family tailjmp Alloc on its shared header:
# `new (false) <Class>` through CThing::operator new(size_t, bool) 0x004C7380, the user-declared out-of-line ctor tail-jumped.
import sys,os,subprocess
A=os.environ['A']; B,a,C,ct,size,macros,notes=sys.argv[1:8]; os.makedirs(B+'/src',exist_ok=True)
def pdbsrc(nm):
    out=subprocess.run(['python3',A+'/tools/pdb.py',C,'.'],capture_output=True,text=True).stdout
    for l in out.splitlines():
        p=l.split()
        if p and p[0]==nm: return ' + '.join(sorted({ {'egor':'Ego_r.pdb','fwin':'FableWin.pdb','egod':'Ego_d'}[x.split(':')[0]] for x in p[1:]}))
    return 'NOT IN PDB SETS'
allocn=f'?Alloc@{C}@@SIPAVCClass@@XZ'; ctn=f'??0{C}@@QAE@XZ'
defs='\n'.join(('#include "'+m+'"' if m.endswith('.h') else ('class '+m[4:]+';' if m.startswith('fwd:') else '#define '+m)) for m in macros.split(',') if m)
src=f'''// {C}::Alloc() -- class-factory hook: CThing's pooled operator new(sizeof({C}) = 0x{int(size,16):X}, false), then the out-of-line default constructor
// Leaf: {allocn}
// Retail: Fable.exe @ 0x{a.upper()}, 26 bytes (`xor dl,dl ; mov ecx,0x{int(size,16):x} ; call CThing::operator new 0x004C7380 ; test eax,eax ; je ; mov ecx,eax ;
//   jmp {C}::{C} 0x{ct.upper()} ; xor eax,eax ; ret`): `new (false) {C}` (the landed CThingObject::Alloc 0x00527320 form), the ctor call a
//   sibling tail jump. Identity: {pdbsrc(allocn)} {allocn}; ctor {pdbsrc(ctn)} {ctn} (user-declared, public, in both PDBs' type records:
//   R1_CTOR_FLAGS.tsv), so the header declares it (R1). Model: the shared header, no local class.
'''+''.join(f'//   {x}\n' for x in notes.split('||') if x)+defs+f'''

CClass* __fastcall {C}::Alloc()
{{
    return new (false) {C};
}}
'''
open(f'{B}/src/{a}.cpp','w').write(src)
tst=f'''#include <cstdio>
#include <cstdlib>
// Behaviour of {C}::Alloc: the class's own operator new(size, flag) with flag false, then the constructor on the block; null stays null.
static int g_flag = -1; static unsigned g_size = 0; static int g_ctor = 0; static bool g_fail = false;
struct T {{
    static void* operator new(size_t n, bool flag) {{ g_size = (unsigned)n; g_flag = flag; return g_fail ? 0 : std::malloc(n); }}
    static void operator delete(void* p, bool) {{ std::free(p); }}
    static void operator delete(void* p) {{ std::free(p); }}
    T() {{ ++g_ctor; }}
    char body[0x{int(size,16):x}];
}};
static T* Alloc() {{ return new (false) T; }}
int main()
{{
    T* t = Alloc();
    if (!t || g_flag != 0 || g_size != 0x{int(size,16):x} || g_ctor != 1) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}
    delete t; g_fail = true;
    if (Alloc() != 0 || g_ctor != 1) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}
    std::printf("{a}_TEST PASS\\n");
    return 0;
}}
'''
open(f'{B}/src/{a}_test.cpp','w').write(tst)
lines=[l for l in open(B+'/spec.tsv')] if os.path.exists(B+'/spec.tsv') else []
lines=[l for l in lines if not l.startswith(a)]+[f'{a}\t{C}\t26\t{allocn}\t??2CThing@@KIPAXI_N@Z;{ctn}\t-\n']
open(B+'/spec.tsv','w').write(''.join(lines)); print('OK',a,C)
