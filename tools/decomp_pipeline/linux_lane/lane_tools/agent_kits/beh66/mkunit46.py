# mkunit46.py <unitdir> <ctoraddr>...: re-author the landed shape-46 NCreatureMode ctor rows onto the PDB spelling and shared headers;
# writes src/<ctor>.cpp + _test.cpp, payload_relanded.json (recheck payload with the new texts), oracle_relanded.tsv, rows_relanded.tsv.
import sys,os,re,json,subprocess,glob
A=os.environ['A']; W=os.environ['W']; T=os.environ['T']
d=sys.argv[1]; addrs=sys.argv[2:]; os.makedirs(d+'/src',exist_ok=True); os.makedirs(d+'/rc',exist_ok=True)
subprocess.run(['python3',T+'/recheck.py',d+'/rc']+addrs,cwd=W,check=True,capture_output=True)
pl=json.load(open(d+'/rc/payload.json')); orc=open(d+'/rc/oracle.tsv').read()
DECL={'GetType':'virtual unsigned long GetType() const;','GetAnimFilter':'virtual const CAnimFilterBase& GetAnimFilter() const;',
      'IsIdleMode':'virtual bool IsIdleMode() const;','FrameUpdate':'virtual void FrameUpdate();','OnActivate':'virtual void OnActivate();',
      'OnDeactivate':'virtual void OnDeactivate();','IsAllowingPlayerSpecialMovementMoves':'virtual bool IsAllowingPlayerSpecialMovementMoves() const;'}
rows=[]
for e in pl['result']['authored']:
    a=e['address']; old=e['source_cpp']
    m=re.search(r'struct (CMode\w+) : (CBase_00861e00|CModeBase) \{',old); cls,ob=m.group(1),m.group(2)
    lit=re.search(r'm_name\("([^"]*)"\)',old).group(1)
    off=re.search(r'CAnimFilterOfGroup m_name;\s*// \+(0x[0-9a-f]+)',old).group(1)
    vtab=re.search(r'vtable \((0x[0-9A-F]+)\)|offset '+cls+r"::`vftable'",old)
    vt=re.search(r'vtable \((0x[0-9A-Fa-f]+)\) is installed',old)
    retail_line=re.search(r'^// Retail bytes:.*$',old,re.M).group(0)
    oldsym=f'??0{cls}@@QAE@PAVCThing@@@Z'
    # sibling virtuals (landed leaves)
    vs=[]
    for f in glob.glob(f'{W}/rebuild/src/compiled/*/*/*.cpp'):
        pass
    out=subprocess.run(['grep','-rhoE',rf'// Leaf: \?[A-Za-z]+@{cls}@NCreatureMode@@U[A-Z0-9_@]*',W+'/rebuild/src/compiled'],capture_output=True,text=True).stdout
    names=sorted(set(re.findall(r'\?([A-Za-z]+)@',out)))
    sibs=[]
    for n in names:
        if n in DECL:
            ad=subprocess.run(['grep','-rlE',rf'// Leaf: \?{n}@{cls}@NCreatureMode@@U',W+'/rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
            sa=re.search(r'_([0-9a-f]{8})\.cpp$',ad[0]).group(1).upper() if ad else '?'
            sibs.append((n,sa))
    standbase= ob=='CBase_00861e00'
    base='CModeStandBase' if standbase else 'CTCCreatureModeManager::CModeBase'
    bctor='??0CModeStandBase@@QAE@AAVCThing@@@Z 0x00861E00' if standbase else '??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z 0x0073EAC0'
    leaf=f'??0{cls}@NCreatureMode@@QAE@AAVCThing@@@Z'
    hdr=f'''// NCreatureMode::{cls}::{cls}(CThing& thing) -- the {base} base constructor with the owner, this mode's vtable, then the CAnimFilterOfGroup
//   member Filter (+{off}) built from "{lit}" through an implicit CCharString temporary (string assigned, CRC of the source string stored)
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) function @ 0x{a.upper()}, 116 bytes, thiscall, `ret 4`.
{retail_line}
// Identity: Ego_r.pdb + FableWin.pdb {leaf} (both PDBs' type records: a user-declared public ctor taking CThing&); the vtable it stores
//   is RTTI .?AV{cls}@NCreatureMode@@ (direct base {"CModeStandBase" if standbase else "CTCCreatureModeManager::CModeBase"}@0); its caller is NCreatureMode::{cls}::Alloc.
// Respell (agent BEH round three, NAME_FIXES.tsv): was {oldsym} on the stand-in base {ob} with local CCharString / CAnimFilterOfGroup /
//   CCRC models; now the class in namespace NCreatureMode over the shared {"engine/CModeStandBase.h" if standbase else "engine/CTCCreatureModeManager.h (FABLE_RETAIL_CMODEBASE_CTOR)"} ({bctor}) and
//   engine/CAnimFilterOfGroup.h with its inline constructor (FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR: Group default-constructed 0x0099E4B0,
//   assigned 0x0099EFB0, GroupCRC = the source string's CRC through the inline CCharString::GetCRC, CCRC::Calc 0x004014A0).
// Members: Ego_r.pdb CAnimFilterOfGroup Filter +{off} (struct_layouts_egor.tsv; members after it, which the ctor does not touch, are not modelled).
//   Virtuals declared as the landed sibling rows spell them{(": "+", ".join(f"{n} 0x{sa}" for n,sa in sibs)) if sibs else ""}.
// Shape: the member initialiser's implicit const char* -> CCharString conversion (the temporary is re-addressed with lea).
'''
    defs='#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS\n'+('#define FABLE_RETAIL_CMODESTANDBASE\n' if standbase else '#define FABLE_RETAIL_CMODEBASE_CTOR\n')+ \
         '#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE\n#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR\n' + \
         '#include "engine/CTCCreatureModeManager.h"\n'+('#include "engine/CModeStandBase.h"\n' if standbase else '')+'#include "engine/CAnimFilterOfGroup.h"\n'
    body=f'''namespace NCreatureMode {{
class {cls} : public {base} {{
public:
    {cls}(CThing& thing);
''' + ''.join(f'    {DECL[n]}'.ljust(73)+f'// 0x{sa}\n' for n,sa in sibs) + f'''private:
    CAnimFilterOfGroup Filter;                                           // +{off}
}};
{cls}::{cls}(CThing& thing)
    : {base}(thing), Filter("{lit}")
{{
}}
}}
'''
    src=hdr+defs+body
    t=e['test_cpp']; t0=t
    t=t.replace('struct Th;','struct Th { int x; };').replace('(Th*) {','(Th&) {').replace('(Th* t)','(Th& t)').replace(' d(0);',' d(th);').replace('    D d(th);','    Th th = { 0 }; D d(th);')
    if 'Th th' not in t: t=t.replace('D d(th);','Th th = { 0 }; D d(th);')
    assert t!=t0 and 'Th&' in t and 'Th th' in t,(a,t)
    open(f'{d}/src/{a}.cpp','w').write(src); open(f'{d}/src/{a}_test.cpp','w').write(t)
    e['source_cpp']=src; e['test_cpp']=t; e['leaf']=leaf
    rows.append(f'{a}\t{e["module"]}\t{e["name"]}\t{oldsym}\t{leaf}')
json.dump(pl,open(d+'/payload_relanded.json','w'),indent=1)
open(d+'/oracle_relanded.tsv','w').write(orc)
open(d+'/rows_relanded.tsv','w').write('address\tcatalog_module\tcatalog_name\told_symbol\tnew_symbol\n'+'\n'.join(rows)+'\n')
print(len(rows),'units')
