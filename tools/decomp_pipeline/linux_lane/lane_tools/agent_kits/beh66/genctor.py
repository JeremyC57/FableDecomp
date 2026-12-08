# genctor.py <run> <addr> <Class> <vft> <len> <form> <pdbsrc> <extra-macros,comma> <body-kind> [anim] [prio]
#  form: CT (creature, target) | C (creature); body-kind: snd (GetSoundPair SWORD_SWING) | anim (CSoundPair(), SetCombatAnimation) | animbase (base class ctor + anim)
import sys,os
R,a,C,vft,ln,form,pdb,extra,kind=sys.argv[1:10]; anim=sys.argv[10] if len(sys.argv)>10 else ''; prio=sys.argv[11] if len(sys.argv)>11 else '150'
A=os.environ['A']; old=open(f'{R}/orig/{a}.cpp').read().split('\n')[0]
oldsig='PAVCThingCreatureBase@@PAVCThing@@' if form=='CT' else 'PAVCThingCreatureBase@@'
leaf=f'??0{C}@@QAE@AAVCThingCreatureBase@@0@Z' if form=='CT' else f'??0{C}@@QAE@AAVCThingCreatureBase@@@Z'
if C=='CCreatureAction_InterruptableFarAttack': leaf=f'??0{C}@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z'
tgt='CThing& target' if C=='CCreatureAction_InterruptableFarAttack' else 'CThingCreatureBase& target'
params=f'CThingCreatureBase& creature, {tgt}' if form=='CT' else 'CThingCreatureBase& creature'
U=C.replace('CCreatureAction_','').upper()
defs=open(A+'/tmpl/defs.txt').read()+''.join(f'#define {m}\n' for m in extra.split(',') if m)+f'#define FABLE_RETAIL_CCREATUREACTION_{U}_VIRTUAL_MODEL\n#define FABLE_RETAIL_CCREATUREACTION_{U}_CTOR\n'
incs=open(A+'/tmpl/incs.txt').read()+f'#include "engine/{C}.h"\n'
args='creature, target' if form=='CT' else 'creature'
if kind=='snd':
    init=f'CCombatActionBase({args}, {prio}, GetSoundPair(creature, "SWORD_SWING"))'; body='{\n}\n'
    what=f'CCombatActionBase({args}, {prio}, GetSoundPair(creature, "SWORD_SWING")), then the vtable'
    callees='CCharString::CCharString(const char*, long) 0x0099EBF0, ?GetSoundPair@CCombatActionBase@@KI?AVCSoundPair@@ABVCThingCreatureBase@@ABVCCharString@@@Z 0x008561A0,\n//   ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30, CCharString::~CCharString 0x0099EAE0.'
else:
    base='CCreatureAction_TrollWhackGroundBase' if kind=='animbase' else 'CCombatActionBase'
    init=f'{base}({args})' if kind=='animbase' else f'CCombatActionBase({args}, {prio}, CSoundPair())'
    body='{\n    CCharString name("%s");\n    SetCombatAnimation(name);\n}\n'%anim
    what=f'{init}, the vtable, then SetCombatAnimation("{anim}")'
    bc='??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30' if form=='CT' else '??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z 0x00858030'
    callees=f'{bc}{" (through the inline CCreatureAction_TrollWhackGroundBase ctor)" if kind=="animbase" else ""},\n//   CCharString::CCharString(const char*, long) 0x0099EBF0, ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z 0x008574D0, CCharString::~CCharString 0x0099EAE0.'
src=f'''// {C}::{C}({params.replace(" creature","").replace(" target","")}) -- the out-of-line constructor: {what}
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) function @ 0x{a.upper()}, {ln} bytes, thiscall; vtable 0x{vft.upper()}.
// Name: {pdb} {leaf} (public, user-declared).
// Callees: {callees}
// Port + respell (agent BEH55, 2026-12-07, run {os.path.basename(R)}): was the pointer form ??0{C}@@QAE@{oldsig}@Z over a row-local
//   class; now the PDB reference form on the shared action header (FABLE_RETAIL_CCREATUREACTION_{U}_VIRTUAL_MODEL + _CTOR, the declaration-only opt-in
//   of run uON4) defined out of line, as the BEH46 uOC row 0x008BFBE0. The callers already bind this spelling (landing beh47 ruling 2: split_fixable until this port).
{defs}{incs}
{C}::{C}({params})
    : {init}
{body}'''
open(f'{R}/rows/{a}.cpp','w').write(src)
