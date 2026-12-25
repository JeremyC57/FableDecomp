# mkh.py : new shared headers of C_ACTION_1 (four classes) -> r/C_ACTION_1/newinc ; hand text of 006f5c10 -> r/C_ACTION_1/e
import re,glob
A='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ACTION_1/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/'
import os; os.makedirs(A+'newinc/engine',exist_ok=True)
import struct
_s=open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/disas.py').read(); _i=_s.index('for a') if 'for a' in _s else len(_s); _g={}
import sys; sys.argv=['x']; exec(_s[:_s.rfind('\n',0,_i)+1],_g); rd=_g['rd']
def hdr(c,base,tab,size,own,virts,ctor,mem,copy,egor,nslots=81):
    virts=re.sub(r'// slot (\d+)',lambda m:'// slot %s, 0x%08X'%(m.group(1),struct.unpack('<I',rd(int(tab,16)+4*int(m.group(1)),4))[0]),virts)
    U=c.upper(); BU='FABLE_RETAIL_VT_'+base.upper()
    t='''#ifndef FABLE_ENGINE_%s_H
#define FABLE_ENGINE_%s_H
// %s (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table %s, %d slots: slot 0 the deleting destructor, %s; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: %s : %s. Layout: %s
#ifndef %s
#define %s                                 // the base with its whole list of virtual functions
#endif
'''%(U,U,c,tab,nslots,own,c,base,egor,BU,BU)
    t+='#include "engine/%s.h"\n'%base+('#include "engine/CIntelligentPointer.h"\n' if mem else '')+'class CThing;\nclass %s : public %s {\npublic:\n'%(c,base)
    if ctor: t+='#ifdef FABLE_RETAIL_%s_INLINE_CTOR\n    %s()%s { }%s\n#else\n    %s();%s\n#endif\n'%(U,c,ctor[0],ctor[1],c,ctor[1])
    if copy: t+='#ifdef FABLE_RETAIL_%s_COPY_CTOR\n    %s(const %s& other);    // %s\n#endif\n'%(U,c,c,copy)
    t+=virts+(('private:\n' if 0 else '')+'    CIntelligentPointer<CThing> %s;    // +0x114\n'%mem if mem else '')+'};\nFABLE_STATIC_ASSERT(sizeof(%s) == %s);\n#endif\n'%(c,size)
    if c=='CCreatureAction_PickUpJug':
        t=t.replace('#include "engine/%s.h"'%base,'#include "engine/CCreatureAction_Tankard.h"    // the base class').replace('#ifndef %s\n#define %s                                 // the base with its whole list of virtual functions\n#endif\n'%(BU,BU),'')
    if base=='CCreatureAction_ShowTrophy': t=t.replace('#include "engine/%s.h"'%base,'#define FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_USE\n#include "engine/%s.h"'%base) if 0 else t
    open(A+'newinc/engine/%s.h'%c,'w',newline='').write(t)
V=lambda s,n:'    virtual %s    // %s\n'%(s,n)
hdr('CCreatureAction_HobbeSpellcasterAim','CCreatureAction_GenericAimProjectileWeapon','0x01263CF4','0x11c','FinishAction 4, Clone 11 and Initialise 12',
 V('CCreatureActionBase* Clone() const;','slot 11')+V('void Initialise();','slot 12')+V('void FinishAction();','slot 4'),('','    // 0x006F5A70'),'PEffect','0x006F8890','PEffect of Ego_r.pdb behind the base (0x114).')
hdr('CCreatureAction_HobbeSpellcasterFire','CCreatureAction_GenericFireProjectileWeapon','0x01263E3C','0x114','PerformAction 3 and Clone 11',
 V('CCreatureActionBase* Clone() const;','slot 11')+V('void PerformAction();','slot 3'),('','    // 0x006F5AC0'),None,None,'no member of its own (Ego_r.pdb).')
hdr('CCreatureAction_WaspQueenDeath','CCombatActionBase','0x012629BC','0x11c','FinishAction 4, Clone 11 and Initialise 12',
 V('CCreatureActionBase* Clone() const;','slot 11')+V('void FinishAction();','slot 4')+V('void Initialise();','slot 12'),(' : CCombatActionBase(250)',''),'PEmitter','0x006F8560','PEmitter of Ego_r.pdb behind the base (0x114).')
hdr('CCombatAction_StrikeResponseMazeDoForcePush','CCombatAction_GenericStrikeResponseBase','0x012625E4','0x148','FinishAction 4 and Clone 11',
 'private:\n'+V('CCreatureActionBase* Clone() const;','slot 11')+'public:\n'+V('void FinishAction();','slot 4'),('','    // 0x006F5690'),None,None,'no member of its own (Ego_r.pdb).')
hdr('CCreatureAction_CastWillDrainLifeSpell','CCombatActionBase','0x012645EC','0x11c','PerformAction 3, Clone 11 and Initialise 12',
 V('void Initialise();','slot 12')+V('void PerformAction();','slot 3')+V('CCreatureActionBase* Clone() const;','slot 11'),(' : CCombatActionBase(150), Level(0), DrainDefIndex(0)','    // 0x008BBB10'),None,None,'Level and DrainDefIndex of Ego_r.pdb behind the base (0x114).')
_f=A+'newinc/engine/CCreatureAction_CastWillDrainLifeSpell.h'; _t=open(_f).read(); _a='};\nFABLE_STATIC_ASSERT('; assert _t.count(_a)==1
open(_f,'w',newline='').write(_t.replace(_a,'    long Level;            // +0x114\n    long DrainDefIndex;    // +0x118\n'+_a))
hdr('CCreatureAction_BriarRoseConcentrateOutof','CCreatureAction_CastWillDrainLifeSpell','0x01280BB4','0x11c','Clone 11 and Initialise 12',
 V('CCreatureActionBase* Clone() const;','slot 11')+V('void Initialise();','slot 12'),None,None,None,'no member of its own (Ego_r.pdb).')
hdr('CCreatureAction_ShowToSheatheTrophy','CCreatureAction_ShowTrophy','0x0125F9F4','0xc0','FinishAction 4 and Clone 11',
 V('void FinishAction();','slot 4')+V('CCreatureActionBase* Clone() const;','slot 11'),None,None,None,'no member of its own (Ego_r.pdb).',70)
hdr('CCreatureAction_PickUpJug','CCreatureAction_PickUpThingAtTable','0x012963A4','0xb4','PerformAction 3 and Clone 11',
 V('void PerformAction();','slot 3')+V('CCreatureActionBase* Clone() const;','slot 11'),None,None,None,'no member of its own (Ego_r.pdb).',70)
# opt-in in a header that exists: from HEAD (handinc, for the tool) and from the header with the table opt-ins (inc)
os.makedirs(A+'handinc/engine',exist_ok=True)
def optin(h,anchor,add):
    for src,dst in ((W+'include/engine/%s.h'%h,A+'handinc/engine/%s.h'%h),(O+'%s.h'%h if os.path.exists(O+'%s.h'%h) else W+'include/engine/%s.h'%h,A+'inc/engine/%s.h'%h)):
        x=open(src,encoding='latin-1',newline='').read(); assert x.count(anchor)==1,(h,anchor)
        if add not in x: x=x.replace(anchor,add+anchor)   # the tool's header has the switch already after its second run
        open(dst,'w',encoding='latin-1',newline='').write(x)
O='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tt/act1/research/RS2/work/ov/engine/'
optin('CCreatureAction_NymphGetHit','    CCreatureAction_NymphGetHit() { }\n','''#ifdef FABLE_RETAIL_CCREATUREACTION_NYMPHGETHIT_COPY_CTOR
    CCreatureAction_NymphGetHit(const CCreatureAction_NymphGetHit& other);    // 0x006F8940 (account C, 2026-12-25; off by default)
#endif
''')
optin('CCreatureAction_ShowTrophy','#ifndef FABLE_RETAIL_SHOWTROPHY_IMPLICIT_DTOR_PASS33\n','''#ifdef FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_COPY_CTOR
    CCreatureAction_ShowTrophy(const CCreatureAction_ShowTrophy& other);    // 0x006DFB90 (account C, 2026-12-25; off by default)
#endif
''')
optin('CCreatureAction_Tankard','    virtual void PerformAction();\n    virtual CCreatureActionBase* Clone() const;\nprotected:\n','''#ifdef FABLE_RETAIL_CCREATUREACTION_PICKUPTHINGATTABLE_COPY_CTOR
    CCreatureAction_PickUpThingAtTable(const CCreatureAction_PickUpThingAtTable& other);    // 0x0084C9A0 (account C, 2026-12-25; off by default)
#endif
''')
optin('CCreatureAction_DragonBurninateInto','    CCreatureAction_DragonBurninateInto(CThingCreatureBase& creature, std::vector<C3DVector>& movement_points, C3DVector& previous_point,\n','#ifdef FABLE_RETAIL_CCREATUREACTION_DRAGONBURNINATEINTO_COPY_CTOR\n    CCreatureAction_DragonBurninateInto(const CCreatureAction_DragonBurninateInto& other);    // 0x00953DF0 (account C, 2026-12-25; off by default)\n#endif\n')
optin('CCreatureAction_ReloadMissileWeapon','    CCreatureAction_ReloadMissileWeapon(CThingCreatureBase& creature);\n','#ifdef FABLE_RETAIL_CCREATUREACTION_RELOADMISSILEWEAPON_COPY_CTOR\n    CCreatureAction_ReloadMissileWeapon(const CCreatureAction_ReloadMissileWeapon& other);    // 0x00719DD0 (account C, 2026-12-25; off by default)\n#endif\n')
optin('CCombatAction_GenericStrikeResponseBase','    void SetMoveOnHitOverride(bool b) { MoveOnHitOverride=b; }\n','''#ifdef FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_COPYCTOR
    // Off by default (account C, 2026-12-25): the copy constructor, out of line in Fable.exe (0x006F83C0); the Clone functions of the derived classes call it.
    CCombatAction_GenericStrikeResponseBase(const CCombatAction_GenericStrikeResponseBase& other);
#endif
''')
optin('CCreatureAction_ProjectileCrouch','private:\n    bool      TurnToFaceTarget;','#ifdef FABLE_RETAIL_CCREATUREACTION_PROJECTILECROUCH_VIRTUALS\n    // Off by default (account C, 2026-12-25). Every virtual function of the class, order of the FableWin.pdb class record; and the two other constructors.\n    virtual CCreatureActionBase* Clone() const;\n    virtual void Initialise();\n    virtual void FrameUpdate();\n    CCreatureAction_ProjectileCrouch(CThingCreatureBase& creature, CThingCreatureBase& target, bool turn_to_face_target);    // 0x008B8260\n    CCreatureAction_ProjectileCrouch(const CCreatureAction_ProjectileCrouch& other);    // 0x008B8A10\n#endif\n')
# hand text
t=open(glob.glob(W+'src/compiled/00/6f/*_006f5c10.cpp')[0],encoding='latin-1',newline='').read().replace('\r\n','\n')
def cut(c):
    global t
    i=t.index('class %s : public'%c); j=t.index('};\n',i)+3; b=t[i:j]; t=t[:i]+'@@%s@@'%c+t[j:]; return b
for c in ('CCreatureAction_CastWillDrainLifeSpell','CCreatureAction_HobbeSpellcasterAim','CCreatureAction_HobbeSpellcasterFire','CCreatureAction_WaspQueenDeath','CCombatAction_StrikeResponseMazeDoForcePush'):
    cut(c); t=t.replace('@@%s@@'%c,'#include "engine/%s.h"\n'%c)
n={}
for c,v in (('RockTrollFallToDeath',('Clone','FinishAction','Initialise')),('BreakIntoMelee',('Clone','Initialise')),('MidAttackKnockdown',('Clone','Initialise')),('TurnStrikeLeft',('Clone','Initialise')),('TurnStrikeRight',('Clone','Initialise'))):
    c='CCreatureAction_'+c; b=cut(c); d={'Clone':'virtual CCreatureActionBase* Clone() const;                          // slot 11','FinishAction':'virtual void FinishAction();                                         // slot 4','Initialise':'virtual void Initialise();                                           // slot 12'}
    b=b[:-3]+''.join('    %s\n'%d[x] for x in v)+'};\n'; t=t.replace('@@%s@@'%c,b)
FWD='class CThingCreatureBase; class CSoundPair;\n'
VT=['CCombatActionBase','CCombatAction_GenericStrikeResponseBase','CCreatureAction_GenericAimProjectileWeapon','CCreatureAction_GenericFireProjectileWeapon']+['CCreatureAction_'+x for x in 'ScreamerDrainAttack BanditKingGetHit NymphGetHit NymphGetHitDie ScreamerDrainOutOf InterruptableMidAttack CombatIdle CombatBoast ScreamerIdle ScreamerAdvance ScreamerBackOff ScorpionKingDeath InterruptableFarAttack InterruptableNearAttack LeapBack GenericStrafeLeft GenericStrafeRight SummonerStrike SummonerDie'.split()]+['CCombatAction_StrikeResponseScorpionKing']
s='#define FABLE_RETAIL_CCREATUREACTION_STRAFEFORWARD_RTTI_DECLS\n#define FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_RTTI_DECLS\n'+''.join('#define FABLE_RETAIL_VT_%s\n'%x.upper() for x in VT)+''.join('#define FABLE_RETAIL_%s_INLINE_CTOR\n'%x for x in ('CCREATUREACTION_HOBBESPELLCASTERAIM','CCREATUREACTION_HOBBESPELLCASTERFIRE','CCREATUREACTION_WASPQUEENDEATH','CCOMBATACTION_STRIKERESPONSEMAZEDOFORCEPUSH'))
a='#include "fable_string.h"\n'; assert t.count(a)==1
b='#include "engine/CCreatureActionBase.h"\n'; assert t.count(b)==1; t=t.replace(b,FWD+b)
t=t.replace(a,'// Class tables (account C, 2026-12-25): each FABLE_RETAIL_VT_<CLASS> gives the class its whole list of virtual functions, so the 29 tables of this row have retail\'s 81 slots.\n'+s+a)
open(A+'e/006f5c10.cpp','w',encoding='latin-1',newline='').write(t)
