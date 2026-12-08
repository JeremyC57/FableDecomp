# genG.py <run> <addr>...: CCombatSequence ??_G rows on the uDG form (header _INLINE_CTOR + anonymous helper); copies/edits headers into <run>/HEADERS
import sys,os,re
A=os.environ['A']; W=os.environ['W']; R=sys.argv[1]; run=os.path.basename(R)
tri={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(A+'/scratch/tri60.tsv')}
G=W+'/ghidra_out/'; fw={}; dset=set()
for l in open(G+'fablewin_pdb_names.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: fw.setdefault(q[1],q[0].upper().zfill(8))
for l in open(G+'egod_carved_names.tsv',errors='replace'): dset.add(l.split('\t')[0])
vst={l.split()[0]:l.split()[2:] for l in open(A+'/scratch/vst.txt')}
gd=open(A+'/tmpl/gdefs.txt').read(); gi=open(A+'/tmpl/gincs.txt').read()
os.makedirs(R+'/HEADERS/engine',exist_ok=True)
for a in sys.argv[2:]:
    t=tri[a]; C=t[1]; vf=t[2].upper(); U=C.upper(); hn=t[4]
    ctor=f'??0{C}@@QAE@AAVCThingCreatureBase@@0@Z'; cadr=fw.get(ctor)
    g=f'??_G{C}@@UAEPAXI@Z'
    gsrc=f'FableWin.pdb only (one PDB, used as proven; 0x{fw[g]})' if g in fw else 'Ego_d.pdb carved names only (one PDB, used as proven)'
    if g not in fw: assert g in dset,a
    comdat=[x.rstrip('*') for x in vst[a] if x.startswith('008b3') or x.startswith('008b4') or x.startswith('008b50') or x.startswith('008b51') or x.startswith('008b52') or x.startswith('008b53')]
    alloc=[x.rstrip('*') for x in vst[a] if x not in comdat and x.rstrip('*') not in comdat]
    # header
    hp=f'{R}/HEADERS/engine/{hn}'
    src=hp if os.path.exists(hp) else f'{W}/rebuild/include/engine/{hn}'
    L=open(src).read().split('\n')
    vm=[i for i,l in enumerate(L) if l.startswith(f'#ifdef FABLE_RETAIL_{U}_VIRTUAL_MODEL')][0]
    ci=[i for i in range(vm,len(L)) if L[i].startswith(f'class {C} ')][0]
    ce=[i for i in range(ci,len(L)) if L[i].startswith('};')][0]
    ins=ce-1 if L[ce-1].strip()=='public:' else ce
    blk=[f'#ifdef FABLE_RETAIL_{U}_INLINE_CTOR',
         'public:' if L[ins-1].strip() in ('protected:','private:') or re.match(r'\s*(protected|private):',L[ins-1]) else None,
         f'    // Opt-in (agent BEH55, 2026-12-07, run {run}, row 0x{a.upper()}): no layout change. FableWin.pdb only (one PDB; 0x{cadr})',
         f'    // {ctor} (public; two parameters, so user-declared). Inline: retail expands it in the',
         f'    // allocator (CCombatSequenceBase ctor 0x008B0AB0, then the vtable 0x{vf}, at 0x{alloc[0][:8].upper() if alloc else "?"}) and keeps a COMDAT copy (vtable store 0x{comdat[0].upper()}). Needs FABLE_RETAIL_CCOMBATSEQUENCEBASE_CTOR.',
         f'    {C}(CThingCreatureBase& creature, CThingCreatureBase& target) : CCombatSequenceBase(creature, target) {{ }}',
         '#endif']
    blk=[b for b in blk if b is not None]
    assert cadr, (a,ctor)
    # check the protected/private state at the insertion point
    acc='public'
    for l in L[ci:ins]:
        m=re.match(r'\s*(public|protected|private):',l)
        if m: acc=m.group(1)
    if acc!='public' and blk[1]!='public:': blk.insert(1,'public:')
    N=L[:ins]+blk+L[ins:]
    out=[]
    for j,l in enumerate(N):
        if j>=ins+len(blk) and l.startswith('FABLE_STATIC_ASSERT('):
            old=j-len(blk)+1
            l=l.replace('FABLE_STATIC_ASSERT(',f'FABLE_STATIC_ASSERT_AT({old}, ',1)+'   // pinned at its old line (BEH55)'
        out.append(l)
    open(hp,'w').write('\n'.join(out))
    short=re.sub(r'^CCombatSequence_?','',C)
    row=f'''// {C}::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~{C}
//   (CCombatSequenceBase::~CCombatSequenceBase 0x008B0A60) expanded, then operator delete when bit 0 of the flags is set; returns this
// Leaf: {g}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, 30 bytes. Identity: slot 0 of vftable 0x{vf} (RTTI .?AV{C}@@ : CCombatSequenceBase).
// Name: {gsrc} {g}.
// Port + respell (agent BEH55, 2026-12-07, run {run}; the BEH46 uDG form, row 0x008B5480): was the made-up ?ScalarDeletingDestructor@{C}@@QAEPAXI@Z over a
//   row-local struct whose made-up ?Dtor@{C}@@QAEXXZ reached the base destructor 0x008B0A60; now the member the compiler emits for the shared
//   header class: the unnamed-namespace helper constructs the class through the new FABLE_RETAIL_{U}_INLINE_CTOR, so its vtable store emits the
//   vtable and this ??_G (the helper is internal, no address). Callees ??1CCombatSequenceBase@@UAE@XZ 0x008B0A60 (bound), ??3@YAXPAX@Z 0x00BFE9BC.
{gd}#define FABLE_RETAIL_{U}_VIRTUAL_MODEL
#define FABLE_RETAIL_{U}_INLINE_CTOR
{gi}#include "engine/{hn}"

namespace {{
CCombatSequenceBase* Emit{short}DeletingDestructor(CThingCreatureBase& creature, CThingCreatureBase& target)
{{
    return new {C}(creature, target);
}}
}}
'''
    open(f'{R}/rows/{a}.cpp','w').write(row)
    print(a,C,hn,'ins',ins,'acc',acc)
