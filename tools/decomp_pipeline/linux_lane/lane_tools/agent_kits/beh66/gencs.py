# gencs.py <run> <classlist>: uFC-form Create rows for each CCombatSequence_<X> in classlist, header _CREATE opt-ins, binder 0x008B0D10 respell
import sys,os,re,glob,shutil
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/w23/wt_BEH66'; A=S+'/w23/agentBEH66'
R=sys.argv[1]; xs=[l.split('\t') for l in open(sys.argv[2]).read().splitlines() if l.strip()]
surv={l.split('\t')[1]:l.split('\t') for l in open(A+'/work/seq_survey.tsv').read().splitlines()}
pdb={}
for tag,f in (('Ego_r','egor_pdb_names.tsv'),('FableWin','fablewin_pdb_names.tsv')):
    for l in open(W+'/ghidra_out/'+f):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and q[1].startswith('?Create@CCombatSequence'): pdb.setdefault(q[1],[]).append(f'{tag}.pdb 0x{q[0].upper()}')
tmpl=open(S+'/w23/agentBEH50/runs/uFC/rows/008b6450.cpp').read()
os.makedirs(R+'/HEADERS/engine',exist_ok=True); os.makedirs(R+'/orig',exist_ok=True); os.makedirs(R+'/rows',exist_ok=True)
bsrc=open(glob.glob(W+'/rebuild/src/compiled/00/8b/*_008b0d10.cpp')[0]).read()
binc=[]; bdef=[]; tab=[]; rel=[]; selfs=[]; rows=[]
for ad,x,cls in xs:
    sym=f'?Create@{cls}@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z'
    src=pdb[sym]
    hp=R+f'/HEADERS/engine/{cls}.h'
    if not os.path.exists(hp): hp=W+f'/rebuild/include/engine/{cls}.h'
    h=open(hp).read()
    mac=re.search(r'#ifdef (FABLE_RETAIL_\w+)_VIRTUAL_MODEL',h).group(1)
    assert mac+'_INLINE_CTOR' in h and mac+'_CREATE' not in h, (cls, mac)
    # header: insert _CREATE before the VIRTUAL_MODEL class's closing };
    i=h.index('#ifdef '+mac+'_VIRTUAL_MODEL'); j=h.index('\n};',i)
    ins=(f'\n#ifdef {mac}_CREATE\n'
         f'    // Opt-in (agent BEH55, 2026-12-07, run uCS, row 0x{ad.upper()} and its binder 0x008B0D10): declaration only, no layout change, no slot.\n'
         f'    // {" + ".join(src)} {sym} (public static __fastcall):\n'
         f'    // the factory CCombatManager::RegisterCombatSequences registers; retail expands the inline constructor in it.\n'
         f'public:\n    static CCombatSequenceBase* __fastcall Create(CThingCreatureBase& creature, CThingCreatureBase& target);   // 0x{ad.upper()}\n#endif')
    h2=h[:j]+ins+h[j:]
    # pin any plain __LINE__ assert after the insertion
    nl=ins.count('\n'); out=[]
    for k,line in enumerate(h2.split('\n')):
        if 'FABLE_STATIC_ASSERT(' in line and k> h[:j].count('\n'):
            raise SystemExit('plain assert after insertion in '+cls)
        out.append(line)
    open(R+f'/HEADERS/engine/{cls}.h','w').write(h2)
    # row
    of=glob.glob(W+f'/rebuild/src/compiled/*/*/*_{ad}.cpp')[0]; shutil.copy(of,R+f'/orig/{ad}.cpp'); o=open(of).read()
    import subprocess
    d=subprocess.run(['objdump','-d','-M','intel',f'--start-address=0x{ad}',f'--stop-address={int(ad,16)+80}',os.environ['FABLE_EXE']],capture_output=True,text=True).stdout
    vt='0x%08X'%int(re.findall(r'mov\s+DWORD PTR \[\w+\],0x([0-9a-f]+)',d)[0],16)
    rl=[x for x in d.splitlines() if re.search(r'\bret\b',x)][1]; ln=int(rl.split(':')[0].strip(),16)+1-int(ad,16)
    oldself=open(W+'/rebuild/oracles/self_symbols.tsv').read().split('\n'+ad+'\t')[1].split('\t')[0]
    reg=re.search(r'RegisterCombatSequence\(CreateSeq'+x+r', "(\w+)"\)',bsrc).group(1)
    body=tmpl.split('#define FABLE_RETAIL_CCHARSTRING',1)[1]
    body='#define FABLE_RETAIL_CCHARSTRING'+body.replace('FABLE_RETAIL_CCOMBATSEQUENCE_WILLFORCEPUSHLONGRANGE',mac).replace('CCombatSequence_WillForcePushLongRange',cls)
    assert 'WillForcePushLongRange' not in body and 'WILLFORCEPUSHLONGRANGE' not in body
    hdr=(f'// {cls}::Create(CThingCreatureBase&, CThingCreatureBase&) -- the factory CCombatManager::RegisterCombatSequences registers:\n'
         f'//   `return new {cls}(creature, target);` with the inline constructor expanded (CCombatSequenceBase ctor, then the vtable)\n'
         f'// Leaf: {sym}\n'
         f'// Retail: Fable.exe (TLC, VC7.1) function @ 0x{ad.upper()}, {ln} bytes, static __fastcall (ecx = creature, edx = target): operator new(0x28) 0x00BFEA1A, null\n'
         f'//   test, ??0CCombatSequenceBase@@QAE@AAVCThingCreatureBase@@0@Z 0x008B0AB0, vtable {vt}; 0 when the allocation fails.\n'
         f'// Name: {" + ".join(src)} {sym}\n'
         f'//   (public static). The registered factory of {reg} (binder 0x008B0D10, ported in this run).\n'
         f'// Port + respell (agent BEH55, 2026-12-07, run uCS; the BEH50 uFC form): was the made-up free __fastcall\n'
         f'//   {oldself} over row-local models'+(f' (the made-up class name {x}; retail RTTI and both PDBs name {cls})' if 'CCombatSequence_'+x!=cls else '')+' (bound in the\n'
         f'//   binder as the made-up ?CreateSeq{x}@@YIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z). Now the static member on the shared header\n'
         f'//   engine/{cls}.h (_VIRTUAL_MODEL + _INLINE_CTOR + the new declaration-only _CREATE).\n')
    open(R+f'/rows/{ad}.cpp','w').write(hdr+body)
    # binder
    decl=re.search(r'CCombatSequenceBase\* __fastcall CreateSeq'+x+r'\(CThingCreatureBase& attacker, CThingCreatureBase& defender\);   // [0-9A-F]+\n',bsrc).group(0)
    bsrc=bsrc.replace(decl,'',1).replace(f'RegisterCombatSequence(CreateSeq{x}, ',f'RegisterCombatSequence({cls}::Create, ',1)
    bdef+= [f'#define {mac}_VIRTUAL_MODEL', f'#define {mac}_CREATE']; binc.append(f'#include "engine/{cls}.h"')
    old=f'?CreateSeq{x}@@YIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z'
    tab.append(f'replace\t{old} -> {sym}\t{ad}\t008b0d10\tagent BEH55 uCS: the made-up free factory (in no PDB set) -> the {" + ".join(src)} static (uFC form)')
    rel.append(f'{ad}\t{cls}\tCreate'); selfs.append(f'{ad}\t{sym}\tRELOCATION_MATCH\t{sym}'); rows.append(ad)
bsrc=bsrc.replace('#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLFORCEPUSHLONGRANGE_CREATE\n','#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLFORCEPUSHLONGRANGE_CREATE\n'+'\n'.join(bdef)+'\n',1)
bsrc=bsrc.replace('#include "engine/CCombatSequence_WillForcePushLongRange.h"\n','#include "engine/CCombatSequence_WillForcePushLongRange.h"\n'+'\n'.join(binc)+'\n',1)
note=(f'// Respell (agent BEH55, 2026-12-07, run uCS): {len(xs)} more factories are their PDB statics <class>::Create (Ego_r / FableWin), each\n'
      '//   declared by the new _CREATE opt-in of its shared engine/<class>.h (with _VIRTUAL_MODEL); their made-up CreateSeq<X> declarations are gone (22 named\n'
      '//   made-up classes are the RTTI / PDB ones, e.g. CreateSeqBanditAttackShort = CCombatSequence_BanditAttackNear, WhisperLunge = CCombatSequenceWhisperLunge).\n')
bsrc=bsrc.replace('#define FABLE_RETAIL_CCHARSTRING\n',note+'#define FABLE_RETAIL_CCHARSTRING\n',1)
shutil.copy(glob.glob(W+'/rebuild/src/compiled/00/8b/*_008b0d10.cpp')[0],R+'/orig/008b0d10.cpp')
open(R+'/rows/008b0d10.cpp','w').write(bsrc)
open(R+'/rows.txt','w').write('\n'.join(rows+['008b0d10'])+'\n')
open(R+'/TABLE_CHANGES.tsv','w').write('action\tsymbol\ttarget\twitness\tnote\n'+'\n'.join(tab)+'\n')
open(R+'/relabel.tsv','w').write('\n'.join(rel)+'\n')
open(R+'/SELF_SYMBOLS.tsv','w').write('address\tsymbol\tstatus\tleaf_given\n'+'\n'.join(selfs)+'\n008b0d10\t?RegisterCombatSequences@CCombatManager@@AAEXXZ\tRELOCATION_MATCH\t?RegisterCombatSequences@CCombatManager@@AAEXXZ\n')
print(len(rows),'rows')
