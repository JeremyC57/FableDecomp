# gen_oc47.py <run-dir> <spec.json>: CCombatSequence OnCreate rows on the uBA / uOC route (BEH44 gen_oc, BEH46 gen_oc46), BEH48 form.
# spec entries: {addr, seq, acts:[[ActionClass, ctor_addr, note]], amac:[macros], ahdr:[headers], body:[lines], extra:[comment lines], pre_defs:[macros]}
# Head comment fields are derived: the sequence vftable from the header's VIRTUAL_MODEL comment, the length from the catalog, the made-up spellings
# the HEAD source carried from orig/<addr>.cpp (CCombatSequenceBase_008b0650 / CCombatAction_<addr> / CCountedPointer stand-ins).
import sys,json,re,os
A='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66'; W=os.environ['W']
R=sys.argv[1]; spec=json.load(open(sys.argv[2])); run=os.path.basename(R.rstrip('/'))
defs=open(A+'/scratch/defs_common.txt').read(); incs=open(A+'/scratch/incs_common.txt').read()
cat={}
for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv'):
    q=l.split('\t',3)
    if len(q)>2: cat[q[0]]=q[2]
for e in spec:
    a=e['addr']; seq=e['seq']; hdr=open(f"{W}/rebuild/include/engine/{seq}.h").read()
    vt=re.search(r'Retail vftable\s*\n//\s*(0x[0-9A-F]{8})',hdr) or re.search(r'vftable\s+(0x[0-9A-F]{8})',hdr)
    vt=vt.group(1) if vt else '?'
    orig=open(f'{R}/orig/{a}.cpp').read()
    was=sorted(set(re.findall(r'\b(CCombatSequenceBase_008b0650|CCombatAction_[0-9a-f]{8}|CCombatAction_[A-Za-z]+)\b',orig)))
    acts='; '.join(f'{c} ctor 0x{x.upper()} ({n})' for c,x,n in e['acts'])
    out=[f"// {seq}::OnCreate() -- {e['what']}",
         f"// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {cat.get(a,'?')} bytes, thiscall, plain `ret`.",
         f"// Leaf: ?OnCreate@{seq}@@UAEXXZ",
         f"// Identity (proven): slot 1 (OnCreate) of {seq} vftable {vt}; FableWin.pdb ?OnCreate@{seq}@@UAEXXZ (the row's landed Leaf).",
         f"// Callees: operator new 0x00BFEA1A; {acts}; CCountedPointer<CCombatActionBase>::Reset 0x00905FD0,",
         "//   ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z 0x008B0B10, ?OnCreate@CCombatSequenceBase@@UAEXXZ 0x008B0650, the count block's deleter and operator delete 0x00BFE9BC.",
         f"// Port (agent BEH55, 2026-12-07, run {run}; landing beh46 ruling 1, nf303): onto the shared headers (the BEH46 uOC route) -- engine/{seq}.h (_VIRTUAL_MODEL)",
         "//   over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb GetCreature / GetTarget references and PushAction),",
         "//   engine/CCombatAction.h and " + ', '.join(e['ahdr']) + '.',
         "//   Was: the row-local " + ' / '.join(was+['CCountedPointer']) + " models (made-up binders ?AddAction@CCombatSequenceBase_008b0650@@QAEXABUCCountedPointer@@@Z,",
         "//   ?OnCreate@CCombatSequenceBase_008b0650@@UAEXXZ, ?Reset@CCountedPointer@@QAEXPAVCCombatActionBase@@@Z" + (', the pointer-form action ctor binder' if any(w.startswith('CCombatAction_') for w in was) else '') + ')' + '.']
    out+=e.get('extra',[])
    out+=['// Pick-any: FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes the emitted ReleaseData<CCombatActionBase> copy symeq to its owner 0x0085A640.']
    src='\n'.join(out)+'\n'+''.join('#define %s\n'%m for m in e.get('pre_defs',[]))+defs
    src+=''.join('#define %s\n'%m for m in e['amac'])
    src+='#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640\n'
    src+='#define FABLE_RETAIL_CCOMBATSEQUENCEBASE\n#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS\n'
    src+='#define FABLE_RETAIL_%s_VIRTUAL_MODEL\n'%seq.upper()
    src+=incs+''.join('#include "%s"\n'%h for h in e['ahdr'])
    src+='#include "engine/CCombatAction.h"\n#include "engine/%s.h"\n\nvoid %s::OnCreate()\n{\n'%(seq,seq)
    src+=''.join('    %s\n'%l for l in e['body'])+'}\n'
    open(f'{R}/rows/{a}.cpp','w').write(src); print(a,'ok',vt)
