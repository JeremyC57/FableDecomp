# mknohdr_inl.py <batchdir> <addr>...: R1 implicit-ctor rows for the no-header `inline` CAIStateGroup Allocs whose base is CAIStateGroupBase.
# Class declared in the row on engine/CAIStateGroupBase.h (retail branch + MEMBERS): no ctor (R1), Alloc, and one override per retail
# vftable slot that differs from the base vftable 0x01288C60, with the base slot's signature and the access of the spelling bound at that
# slot (landed // Leaf: or self_symbols; PDB name set when unlanded). Own members from Ego_r.pdb at retail offsets (pack(1), opaque).
import sys,os,re,subprocess,struct,glob
W=os.environ['W']; A=os.environ['A']; B=sys.argv[1]; os.makedirs(B+'/src',exist_ok=True)
sys.argv=[sys.argv[0]]+sys.argv[1:]
exec(open(A+'/tools/vtdiff.py').read().split('sv={')[0])   # rd, vt, nm, bound
sv={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(A+'/isurvey.tsv')}
lay={}
for l in open(W+'/ghidra_out/struct_layouts_egor.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=5 and p[0].startswith('CAIStateGroup_'): lay.setdefault(p[0],[]).append((int(p[2]),p[3],p[4]))
SCAL={'long':('long',4),'ulong':('unsigned long',4),'float':('float',4),'bool':('bool',1),'int':('int',4)}
BASE={1:('void','Initialise','CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority, const CCharString& name',''),
 2:('void','OnActivate','',''),3:('bool','InitCreaturePosition','',''),4:('bool','AllowPriorityOverlap','',''),5:('bool','IsStillValid','',' const'),
 6:('const CCharString*','GetDebugText','',' const'),7:('bool','IsTimingCritical','',' const'),8:('EAIStateGroupType','GetStateGroupType','',' const'),
 9:('void','Cleanup','',''),10:('void','OnReplace','',''),11:('bool','IsRunnable','',''),12:('void','Update','',''),
 13:('void','InitStateGroup','const CWorld& world, CThingAICreature& creature','')}
def pdbn(C,meth):
    out=subprocess.run(['python3',A+'/tools/pdb.py',C,r'\?'+meth+'@'],capture_output=True,text=True,env=dict(os.environ)).stdout
    return {l.split()[0]:' + '.join(sorted({ {'egor':'Ego_r.pdb','fwin':'FableWin.pdb','egod':'Ego_d'}[x.split(':')[0]] for x in l.split()[1:]})) for l in out.splitlines() if l.strip()}
spec=open(B+'/spec.tsv','a')
for a in sys.argv[2:]:
    r=sv[a]; C=r[2]; n=int(r[1]); size=int(r[4],16); v=int(r[7],16)
    s=vt(v); b=vt(0x01288C60)
    if len(s)!=len(b): print('HOLD',a,C,'NEWSLOTS',len(s)); continue
    decl=[]; hold=None
    for k in range(1,len(s)):
        if s[k]==b[k]: continue
        ad='%08x'%s[k]; sp=nm(ad); rt,meth,args,cv=BASE[k]
        pn=pdbn(C,meth)
        if sp=='UNLANDED':
            c=[x for x in pn if x.startswith(f'?{meth}@{C}@@')]
            if len(c)!=1: hold=f'slot {k} {ad} unlanded, PDB {c}'; break
            sp=c[0]; src=pn[sp]+' (slot target not landed)'
        elif not sp.startswith(f'?{meth}@{C}@@'):
            hold=f'slot {k} {ad}: landed spelling {sp} is a stand-in; PDB {list(pn)}'; break
        else: src=(pn.get(sp) or 'NOT IN PDB SETS')+f', the landed row 0x{ad.upper()}'
        acc={'U':'public','M':'protected','E':'private'}[sp.split('@@')[1][0]]
        decl.append((acc,f'virtual {rt} {meth}({args}){cv};',f'slot {k:<2} 0x{ad.upper()} {src} {sp}'))
    if hold: print('HOLD',a,C,hold); continue
    mem=sorted((o,t,m) for o,t,m in lay.get(C,[]) if m!='_padding_' and o>=0x14)
    lines=[]; off=0x14
    for o,t,m in mem:
        if o>off: lines.append(f'    unsigned char _pad_0x{off:x}[0x{o-off:x}];'.ljust(60)+f'// +0x{off:x}')
        if t in SCAL: ct,k2=SCAL[t]; lines.append(f'    {ct} {m};'.ljust(60)+f'// +0x{o:x}')
        else:
            nxt=[x[0] for x in mem if x[0]>o]+[size]; k2=min(nxt)-o
            known=8 if t.startswith('CIntelligentPointer<') else 12 if t=='C3DVector' else None
            if known: k2=known
            lines.append(f'    unsigned char {m}[0x{k2:x}];'.ljust(60)+f'// +0x{o:x} {t.replace("_const_"," const")}')
        off=o+k2
    if off<size: lines.append(f'    unsigned char _pad_0x{off:x}[0x{size-off:x}];'.ljust(60)+f'// +0x{off:x}')
    egsize=None
    for l in open(W+'/ghidra_out/struct_layouts_egor.tsv'):
        if l.startswith('@STRUCT\t'+C+'\t'): egsize=int(l.split('\t')[2]); break
    if egsize!=size: print('HOLD',a,C,'size',egsize,size); continue
    allocn=f'?Alloc@{C}@@SIPAVCAIStateGroupBase@@XZ'; asrc=pdbn(C,'Alloc').get(allocn,'NOT IN PDB SETS')
    cur=None; body=''
    for acc,d,c in [('public','static CAIStateGroupBase* FABLE_FASTCALL Alloc();',f'0x{a.upper()} {asrc}')]+decl:
        if acc!=cur: body+=f'{acc}:\n'; cur=acc
        body+=('    '+d).ljust(72)+'// '+c+'\n'
    if lines: body+='public:\n'+'\n'.join(lines)+'\n'
    memdesc=('own members from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) at the retail offsets, under pack(1), opaque `unsigned char X[N]` where the type is a class (real type in the comment; the inlined ctor constructs none of them)'
             if mem else "no own members (Ego_r.pdb sizeof = the base's)")
    asserts=f'FABLE_STATIC_ASSERT(sizeof({C}) == 0x{size:x});\n'+(f'FABLE_STATIC_ASSERT(offsetof({C}, {mem[0][2]}) == 0x{mem[0][0]:x});\n' if mem else '')
    src=f'''// {C}::Alloc() -- the AI state-group factory: new {C} (operator new 0x00BFEA1A, 0x{size:X} bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the {C} vftable 0x{r[7].upper()}
// Leaf: {allocn}
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x{a.upper()}, {n} bytes (/Os: push esi ; push 0x{size:x} ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: {asrc} {allocn}; push 0x{size:x} = sizeof({C}) (Ego_r.pdb {egsize} bytes); vftable 0x{r[7].upper()} (RTTI .?AV{C}@@ : CAIStateGroupBase).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark {C}'s default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new {C}` inlines the implicit one, as retail does.
// Layout: no engine header models {C}, so it is declared here (the no-header form of the landed b14 rows) on engine/CAIStateGroupBase.h
//   (its polymorphic FABLE_RETAIL_CAISTATEGROUPBASE branch + _MEMBERS, sizeof 0x14); {memdesc}.
//   Virtuals: the slots where retail vftable 0x{r[7].upper()} differs from the base's 0x01288C60, each with the base slot's signature and the
//   access of the spelling bound at that slot. Nothing else is declared.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#pragma pack(push, 1)
class {C} : public CAIStateGroupBase {{
{body}}};
#pragma pack(pop)
{asserts}
CAIStateGroupBase* FABLE_FASTCALL {C}::Alloc()
{{
    return new {C};
}}
'''
    open(f'{B}/src/{a}.cpp','w').write(src)
    tst=open(f'{A}/scratch/probe/src/008febe1_test.cpp').read().replace('008febe1',a).replace('CAIStateGroup_MinionWorkInInn',C).replace('0x14',f'0x{size:x}').replace('pad[0xc]',f'pad[0x{size-8:x}]')
    open(f'{B}/src/{a}_test.cpp','w').write(tst)
    spec.write(f'{a}\t{C}\t{n}\t{allocn}\t??2@YAPAXI@Z;??0CAIStateGroupBase@@QAE@XZ;??_7{C}@@6B@\t{r[7]}\n')
    print('OK',a,C,len(decl),'overrides',len(mem),'members')
