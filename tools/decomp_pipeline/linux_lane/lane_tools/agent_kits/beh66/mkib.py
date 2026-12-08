# mkib.py <batchdir> <addr> <macros,comma> <basehdr|-> <notes> [override-decl lines for a no-header class, '|'-separated, each "acc|decl|cmt"]
# R1 implicit-ctor row for an `inline` CAIStateGroup Alloc whose inlined ctor calls an intermediate base ctor out of line.
# Header rows (isurvey col 4 != '-'): #define <macros> + #include the class header. No-header rows: the class is declared in the row on
# <basehdr> (the base's shared header) with the given overrides; no own members unless Ego_r sizeof > the base's (then refused).
import sys,os,re,subprocess
A=os.environ['A']; W=os.environ['W']
B,a,macros,bh,notes=sys.argv[1:6]; ov=sys.argv[6:]
sv={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(A+'/isurvey.tsv')}
r=sv[a]; C=r[2]; n=int(r[1]); size=int(r[4],16); bctor=r[5].zfill(8); bname=r[6]; vt=r[7].zfill(8); B0=bname.split('::')[0]
h=r[3]; os.makedirs(B+'/src',exist_ok=True)
def pdbsrc(nm,cls):
    out=subprocess.run(['python3',A+'/tools/pdb.py',cls,'.'],capture_output=True,text=True).stdout
    for l in out.splitlines():
        p=l.split()
        if p and p[0]==nm: return ' + '.join(sorted({ {'egor':'Ego_r.pdb','fwin':'FableWin.pdb','egod':'Ego_d'}[x.split(':')[0]] for x in p[1:]}))
    return 'NOT IN PDB SETS'
allocn=f'?Alloc@{C}@@SIPAVCAIStateGroupBase@@XZ'; asrc=pdbsrc(allocn,C)
defs='\n'.join(('#include "'+m+'"' if m.endswith('.h') else ('class '+m[4:]+';' if m.startswith('fwd:') else '#define '+m)) for m in macros.split(',') if m)
if h!='-':
    body=f'{defs}\n#include "{h}"\n'
    lay=f'the shared header {h}'
else:
    cur=None; cl=''
    for acc,d,c in [('public','static CAIStateGroupBase* FABLE_FASTCALL Alloc();',f'0x{a.upper()} {asrc}')]+[x.split('|',2) for x in ov]:
        if acc!=cur: cl+=f'{acc}:\n'; cur=acc
        cl+=('    '+d).ljust(72)+'// '+c+'\n'
    body=f'{defs}\n#include <stddef.h>\n#include "fable_compiler.h"\n#include "{bh}"\nclass {C} : public {B0} {{\n{cl}}};\nFABLE_STATIC_ASSERT(sizeof({C}) == 0x{size:x});\n'
    lay=f'no engine header models {C}, so it is declared here on {bh} (its base {B0}; Ego_r.pdb sizeof 0x{size:x} = the base\'s, no own members); virtuals: one per retail vftable slot bound to a {C} spelling, with that spelling\'s access'
src=f'''// {C}::Alloc() -- the AI state-group factory: new {C} (operator new 0x00BFEA1A, 0x{size:X} bytes) with its compiler-generated default constructor inlined: {bname} 0x{bctor.upper()} (out of line), then the {C} vftable 0x{vt.upper()}
// Leaf: {allocn}
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x{a.upper()}, {n} bytes (/Os: push esi ; push 0x{size:x} ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call {bname} ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: {asrc} {allocn}; push 0x{size:x} = sizeof({C}) (Ego_r.pdb); vftable 0x{vt.upper()} (RTTI .?AV{C}@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark {C}'s default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new {C}` inlines the implicit one, as retail does. Layout: {lay}.
'''+''.join(f'//   {x}\n' for x in notes.split('||') if x)+body+f'''
CAIStateGroupBase* FABLE_FASTCALL {C}::Alloc()
{{
    return new {C};
}}
'''
open(f'{B}/src/{a}.cpp','w').write(src)
tst=open(f'{A}/scratch/probe/src/008febe1_test.cpp').read().replace('008febe1',a).replace('CAIStateGroup_MinionWorkInInn',C).replace('0x14',f'0x{size:x}').replace('pad[0xc]',f'pad[0x{size-8:x}]')
open(f'{B}/src/{a}_test.cpp','w').write(tst)
lines=[l for l in open(B+'/spec.tsv')] if os.path.exists(B+'/spec.tsv') else []
lines=[l for l in lines if not l.startswith(a)]+[f'{a}\t{C}\t{n}\t{allocn}\t??2@YAPAXI@Z;??0{B0}@@QAE@XZ;??_7{C}@@6B@\t{vt}\n']
open(B+'/spec.tsv','w').write(''.join(lines)); print('OK',a,C)
