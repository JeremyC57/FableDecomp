# mktf.py: the 35 row sources and the changed tests of C_TABFN_1 into in/C_TABFN_1/src and tests. 19 rows are written here on the class's own header; 16 are A's drafts (RS2/rows) with the text corrected.
import os,re,glob
W=os.environ['W']; os.chdir(W); I=os.environ['L']+'/in/C_TABFN_1/'; D=os.environ['RS']+'/RS2/rows/'; S={}; T={}
for k in('src','tests'): os.makedirs(I+k,exist_ok=True)
head=lambda r:open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read().replace('\r\n','\n')
test=lambda r:open(glob.glob(f'rebuild/tests/*/*/*_{r}_test.cpp')[0]).read().replace('\r\n','\n')
def top(what,leaf,r,size,where,more=''):
    return f"// {what}\n// Leaf: {leaf}\n// Retail: Fable.exe (TLC, VC7.1) @ 0x{r.upper()}, {size} bytes, thiscall; {where}.\n// Name: Ego_r.pdb and FableWin.pdb.{more}\n"
UI='#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE\n'
PH='#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTCPHYSICSBASE\n#include "engine/CTCPhysicsBase.h"\n\n'
SH='#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT\n'
SC=SH+'#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION\n'
SI='#include "engine/ETCInterfaceType.h"\n#include "engine/NThingShot_CTCShotDefinitionBase.h"\n\n'
TG='#define FABLE_RETAIL_FIRE_RANGED_WEAPON\n#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#include "engine/ETCInterfaceType.h"\nclass C3DVector;\n#include "engine/CTCTargetingBase.h"\n\n'
OPT='#pragma optimize("s", on)   // a size-optimised unit (`push`/`pop` for the constant)\n'
S['0052e830']=top('NUISystem::CComponent::ProcessEvent(EEvent) -- does nothing','?ProcessEvent@CComponent@NUISystem@@UAEXW4EEvent@2@@Z','0052e830','3','slot 1 of the CObserver part of 17 class tables, CComponent\'s 0x01246064 among them',' Was a method of a class named after the address.')+'''#define FABLE_RETAIL_CUIINTERFACE
#define FABLE_RETAIL_COBSERVER
#define FABLE_RETAIL_CACTIONPARAM
#include "engine/NUISystem_CComponent.h"

void NUISystem::CComponent::ProcessEvent(NUISystem::EEvent)
{
}
'''
S['00543a80']=top('NUISystem::CIconText::MakeUnavailable() -- the text is not available any more','?MakeUnavailable@CIconText@NUISystem@@UAEXXZ','00543a80','8','slot 92 of the class table 0x012470CC')+UI+'''#include "engine/NUISystem_CIconText.h"

void NUISystem::CIconText::MakeUnavailable()
{
    Unavailable = true;
}
'''
S['00550be0']=top("NUISystem::CMesh::SetOrientation(CRightHandedSet&) -- store the mesh's orientation frame",'?SetOrientation@CMesh@NUISystem@@UAEXAAVCRightHandedSet@@@Z','00550be0','47','slot 148 of the class table 0x01249F9C',' No callees.')+'// Shape: `add ecx,174h`, then six dwords copied one member at a time through edx (the address of the member is formed once).\n'+UI+'''#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/NUISystem_CMesh.h"

void NUISystem::CMesh::SetOrientation(CRightHandedSet& orientation)
{
    Orientation = orientation;
}
'''
S['00641480']=top("CTCLight::OnInitialActivate() -- with a light def attached and not initialised yet, switch the light on or off as the def's StartActive says",'?OnInitialActivate@CTCLight@@UAEXXZ','00641480','25','slot 6 of the class table 0x0125A194',' Was "ApplyDefActiveState".')+'''// Callee: CTCLight::SetActive(bool) 0x006412B0 (the byte is widened with `movzx` and pushed).
// Shape: two early ways out, then the call; the last call stays `call ; ret`.
'''+''.join(f'#define FABLE_RETAIL_{x}\n' for x in 'BASE_OBJECT CCLASS DEF_CLASS_BASE CTCBASE CTHING CLIGHTDEF C3DVECTOR CENGINEPERSISTENTPRIMITIVEBASE CIVCOUNTEDPOINTER'.split())+'''#include "engine/CThing.h"
#include "engine/CTCLight.h"

void CTCLight::OnInitialActivate()
{
    if (!PLightDef.IsNull() && !Initialised)
        SetActive(PLightDef->StartActive);
}
'''
S['004dda7f']=top("CTCTargetingBase::GetInterfaceType() const -- the component's interface type, 8",'?GetInterfaceType@CTCTargetingBase@@UBE?AW4ETCInterfaceType@@XZ','004dda7f','4','slot 21 of the class tables of CTCTargetingBase 0x01271E74, CTCTargetingAI 0x012411FC, CTCTargetingSpirit 0x012419A4 and CTCTargetingPlayer 0x0124280C','\n//   None of the three derived classes has a function of this name in the PDBs. Was named after CTCTargetingAI.')+OPT+TG+'''ETCInterfaceType CTCTargetingBase::GetInterfaceType() const
{
    return TCI_TARGETING;
}
'''
S['004debff']=top('CTCTargetingBase::GetPBestCreatureForInteractionTypeWithinRangeLimit(ECreatureInteractionType, float, float) const -- none','?GetPBestCreatureForInteractionTypeWithinRangeLimit@CTCTargetingBase@@UBEPAVCThingCreatureBase@@W4ECreatureInteractionType@@MM@Z','004debff','5','slot 31 of the class tables of CTCTargetingBase 0x01271E74, CTCTargetingSpirit 0x012419A4 and CTCTargetingPlayer 0x0124280C')+TG+'''CThingCreatureBase* CTCTargetingBase::GetPBestCreatureForInteractionTypeWithinRangeLimit(ECreatureInteractionType, float, float) const
{
    return 0;
}
'''
was=' Was named after CTCShotDefinitionThrow, whose table 0x0123CDC4 holds the inherited function.'
S['004d5472']=top("NThingShot::CTCShotDefinitionBase::GetInterfaceType() const -- the component's interface type, 119",'?GetInterfaceType@CTCShotDefinitionBase@NThingShot@@UBE?AW4ETCInterfaceType@@XZ','004d5472','4','slot 21 of 14 class tables of the shot definitions',was)+OPT+SH.replace('#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT\n','#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT\n#define FABLE_RETAIL_SHOT_BASE_CTOR_PASS33\n')+SI+'''ETCInterfaceType NThingShot::CTCShotDefinitionBase::GetInterfaceType() const
{
    return TCI_SHOT_DEFINITION;
}
'''
S['004d5476']=top('NThingShot::CTCShotDefinitionBase::GetStatToModifyOnHit(EHeroExperienceStatCategory&) -- a shot trains stat category 1; returns true','?GetStatToModifyOnHit@CTCShotDefinitionBase@NThingShot@@UAE_NAAW4EHeroExperienceStatCategory@@@Z','004d5476','12','slot 30 of 12 class tables of the shot definitions',was)+'''// Overrides: CTCShotDefinitionDrainLife (0x004DB19B) returns false, the fireball (0x004DCB11) stores 2.
// Shape: the constant 1 is built once (`xor eax,eax ; inc eax`) and serves as the stored category and as `true` in al.
#pragma optimize("s", on)   // a size-optimised unit
'''+SH+SI+'''bool NThingShot::CTCShotDefinitionBase::GetStatToModifyOnHit(EHeroExperienceStatCategory& category)
{
    category = (EHeroExperienceStatCategory)1;
    return true;
}
'''
for r,f,sl,n in(('004d5482','UpdateMovement',35,'four'),('004d5518','OnSubShotTrigger',40,'eleven'),('007c2ce0','InitMovement',33,'')):
    S[r]=top(f'NThingShot::CTCShotDefinitionBase::{f}() -- does nothing',f'?{f}@CTCShotDefinitionBase@NThingShot@@MAEXXZ',r,'1',f'slot {sl} of '+(f'{n} class tables of the shot definitions' if n else "the class's own table 0x0126E1A4 (the derived classes override it)"))+SC+SI+f'''void NThingShot::CTCShotDefinitionBase::{f}()
{{
}}
'''
S['007bee10']=top("NThingShot::CTCShotDefinitionBase::GetShotDamage() const -- the shot def's HitThingDamage times the damage multiplier",'?GetShotDamage@CTCShotDefinitionBase@NThingShot@@UBEMXZ','007bee10','10','slot 31 of 13 class tables of the shot definitions',was)+'''// Caller: 0x007BDCFC, CTCShotDefinitionMultiArrow::GetShotDamage, the override that calls its base (at 0x007BDD6B).
// Shape: `mov eax,[ecx+38h] ; fld [eax+54h] ; fmul [ecx+44h]`.
'''+SH+SI+'''float NThingShot::CTCShotDefinitionBase::GetShotDamage() const
{
    return DamageMultiplier * PShotDef->HitThingDamage;
}
'''
S['005e9aa0']=top('CTCTavernGame::EndRound() -- the round is over: the game is not in session any more','?EndRound@CTCTavernGame@@UAEXXZ','005e9aa0','5','slot 33 of the class table 0x012560BC',' Was a method of a class named after the address.')+'''#define FABLE_RETAIL_CTCTAVERNGAME
#include "engine/CTCTavernGame.h"

void CTCTavernGame::EndRound()
{
    GameInSession = false;
}
'''
S['006af740']=top('CTCPhysicsBase::UpdateOldPos() -- once per world frame, copy Position into OldPosition, remember the frame and copy Moving into OldMoving','?UpdateOldPos@CTCPhysicsBase@@MAEXXZ','006af740','64','slot 96 of six class tables, the class\'s own 0x0125D2C4 among them',' Was "UpdateOldPosition".')+'''// Callees: CTCBase::GetWorld() 0x00686A70 and the static CWorld::GetFrame() 0x0049D870, reached through the GetWorld() expression.
// Shape: `cmp [esi+24h],eax ; je`, the 12-byte copy through `lea` bases, then the one-bit copy OldMoving = Moving
//   (`mov dl,al ; shl dl,1 ; xor ; and dl,2 ; xor`).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CWORLD
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"

void CTCPhysicsBase::UpdateOldPos()
{
    long frame = GetWorld().GetFrame();
    if (OldPositionLastFrameSet != frame) {
        OldPosition = Position;
        OldPositionLastFrameSet = frame;
        OldMoving = Moving;
    }
}
'''
for r,f,a,sl,n,acc in(('006b1070','ResetRHSet','const CRightHandedSet&',32,'three','UAEXABVCRightHandedSet@@@Z'),('006b1080','SetPositionToNavigateTo','const C3DVector&',33,'five','UAEXABVC3DVector@@@Z'),('006b13c0','UpdateOldRHSet','',95,'three','MAEXXZ')):
    S[r]=top(f'CTCPhysicsBase::{f}({a}) -- does nothing',f'?{f}@CTCPhysicsBase@@{acc}',r,'3' if a else '1',f"slot {sl} of {n} class tables, the class's own 0x0125D2C4 among them")+PH+f'''void CTCPhysicsBase::{f}({a})
{{
}}
'''
S['007720c0']=top('CTCShop::OnCreate() -- no shopkeeper is available yet','?OnCreate@CTCShop@@UAEXXZ','007720c0','5','slot 4 of the class table 0x0126A94C',' Was "Clear".')+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSHOP_VALIDSTOCK
#include "fable_string.h"
#include "engine/CTCShop.h"

void CTCShop::OnCreate()
{
    ShopKeeperAvailable = false;
}
'''
S['0084c4e0']=top('CCreatureAction_PlayAnimationWithLookTurning::Clone() const -- a new action of this class, copied from this one','?Clone@CCreatureAction_PlayAnimationWithLookTurning@@UBEPAVCCreatureActionBase@@XZ','0084c4e0','47','slot 11 of the class table 0x012740F4')
# ---- A's drafts, text corrected
def dr(r,*ed):
    t=open(D+r+'.cpp').read()
    for a,b in ed:
        if isinstance(a,re.Pattern): t,n=a.subn(b,t); assert n>=1,(r,a.pattern)
        else: assert t.count(a)>=1,(r,a[:60]); t=t.replace(a,b)
    t=re.sub(r'\n[ \t]*\n([ \t]*\n)+','\n\n',t); t=re.sub(r'\n[ \t]*\n(\s*};)',r'\n\1',t); t=re.sub(r'\n[ \t]+\n(\s*};)',r'\n\1',t); t=re.sub(r'\n\npublic:\s*\n(\s*};)',r'\n\1',t); t=t.replace('namespace NUISystem { \n}namespace NUISystem {','namespace NUISystem {'); t=re.sub(r'\n\}namespace (\w+) \{\n',r'\n',t); t=re.sub(r'(namespace \w+ \{) \n',r'\1\n',t); S[r]=t.rstrip()+'\n'
CB=lambda r,what,leaf,size,where,more='':(re.compile(r'\A(//.*\n)+'),top(what,leaf,r,size,where,more).replace('\\','\\\\'))
dr('0055a5b0',('NUISystem::NUISystem::','NUISystem::'),(re.compile(r'// Label: CDraggable vtable[^\n]*\n// this retail override has no Ego_r symbol\)\. '),'// Slot 143 of the class tables of CDraggable 0x0124BA94 and CScrollBar 0x0124B7E4, overriding NUISystem::CClickable::OnHovered. Name: Ego_r.pdb\n// and FableWin.pdb; neither has an OnHovered of CScrollBar, under which this row stood. '))
drop=(re.compile(r'#ifndef _MSC_VER\n.*?(?=namespace NUISystem \{\n)',re.S),''),(re.compile(r'// Local models:.*?(?=// CMenuEntry \(vtable)',re.S),''),('. Retail offsets.','.'),(re.compile(r' public:\n unsigned char _pad18.*?LastEventTime;[^\n]*\n',re.S),''),('#include "fable_compiler.h"\n','')
for r in('0053d170','0053d150'): dr(r,*drop,('Name: Ego_r.pdb ?','Name: Ego_r.pdb and FableWin.pdb ?'))
dr('00540e10',('// Empty member hook. __fastcall this=ecx.\n',''),(re.compile(r'\A// Leaf[^\n]*\n'),top('NUISystem::CDynamicList::ProcessEvent(EEvent) -- does nothing','?ProcessEvent@CDynamicList@NUISystem@@UAEXW4EEvent@2@@Z','00540e10','3','slot 1 of the CObserver part\'s class table 0x01246E20')),('struct CDynamicList','class CDynamicList'),(' a0)',')'))
dr('0054e4f0',('#define FABLE_RETAIL_NUI','#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA\n#define FABLE_RETAIL_NUI'),(re.compile(r'\Z'),'\n// The inline functions of the pointer are templates: VC7.1 compiles their unused copies with the setting at the end of the file, and\n// Fable.exe has them size-optimised (ReleaseData 0x00429160, ShareData 0x0053CEAE).\n#pragma optimize("s", on)\n'),(re.compile(r'// Local model after.*?0x30 larger\.\)\n',re.S),'// Layout: PLeftClickAction +0x160, m_fLastInputTime +0x15C (0x30 below their PDB offsets, as in the landed rows 0x0054E4B0 / 0x0054E3D0).\n'),(re.compile(r'class CFrontEndManager \{.*?(?=class CFrontEndScreen :)',re.S),''),('namespace NUISystem {\n\nclass CAction;\n#include "engine/CCountedPointer.h"\n','namespace NUISystem {\n'))
for r,c,f,off,tab,sl,b in(('00543a90','CIconText','MakeUnavailableDynamically','16C','0x012470CC',93,'Its header engine/NUISystem_CIconText.h does not declare this one.'),('0054ff70','CText','MakeUnavailable','189','0x01249CCC',92,''),('0054ff80','CText','MakeUnavailableDynamically','189','0x01249CCC',93,'')):
    dr(r,CB(r,f'NUISystem::{c}::{f}() -- the text is not available any more',f'?{f}@{c}@NUISystem@@UAEXXZ','8',f'slot {sl} of the class table {tab}',' Member name Unavailable: Ego_r.pdb.'),('struct '+c,'class '+c),('m_flag','Unavailable'),(re.compile(r'\n[ \t]*\n    unsigned char _pad'),'\nprivate:\n    unsigned char _pad'),(re.compile(r'Unavailable;\s+// \+'),'Unavailable;                      // +'))
dr('006e2cb0',('CTCTalk::Persist(CPersistContext* context, bool flag)','CTCTalk::OnSerialise(CPersistContext& context, bool flag)'),(re.compile(r'\n// the TC persist hook[^\n]*'),'\n// CTCBase\'s OnSerialise slot. Name: Ego_r.pdb and FableWin.pdb.'),('Transfer<CCharString>(name, CCharString*)','Transfer<CCharString>(name, value)'),(re.compile(r'class CCharString; (class CPersistContext; enum)'),r'\1'),(re.compile(r' public:\n\s+// slot 1\n'),''))
for r,c,m in(('0077c480','CTCGraphicAppearanceSprite','0x0126AE94'),('0077b2d0','CTCGraphicAppearanceAnimatedMesh','0x0126ACDC')):
    dr(r,(re.compile(r'\A//[^\n]*\n//[^\n]*\n'),top(f'NGraphicAppearance::{c}::OnCreate() -- does nothing',f'?OnCreate@{c}@NGraphicAppearance@@UAEXXZ',r,'1',f'slot 4 of the class table {m}')),('struct '+c,'class '+c),('()\n{}','()\n{\n}'))
dr('007b6a80',('CTCCrateStack::vfunc_6()','CTCCrateStack::OnInitialActivate()'),('Vtable 0x0126DA14 (CTCCrateStack) slot 6.','Vtable 0x0126DA14 (CTCCrateStack) slot 6. Name: Ego_r.pdb and FableWin.pdb.'))
for r,c,v,w,der,nm,sz in(('004dce6f','CTCSoundAtmosphere','244','CTCSoundAtmosphere 0x01271DFC and CTCSoundAtmosphereVillage 0x0124111C','CTCSoundAtmosphereVillage','TCI_SOUND_ATMOSPHERE','6'),('004e48c3','CTCContainer','60','CTCContainer 0x012693AC, CTCSearchableContainer 0x012431F4, CTCContainerRewardHero 0x01269424 and CTCChest 0x0126957C','CTCSearchableContainer','TCI_CONTAINER','4')):
    dr(r,CB(r,f"{c}::GetInterfaceType() const -- the component's interface type, {v}",f'?GetInterfaceType@{c}@@UBE?AW4ETCInterfaceType@@XZ',sz,'slot 21 of the class tables of '+w,f' Was named after {der}, which has no function of this name in the PDBs.'),(re.compile(r'enum ETCInterfaceType \{ \};\n+'),'#include "engine/ETCInterfaceType.h"\n\n'),(re.compile(r'\(ETCInterfaceType\)0x\w+'),nm),(' enum ETCInterfaceType;',''))
dr('00578797',('CTCInventoryExperience::Transfer(CPersistContext& context, long)','CTCInventoryExperience::OnSerialise(CPersistContext&, bool)'),('"TutorialsPlayed" byte array','"TutorialsPlayed" vector'),(re.compile(r'\n// The chunk label "CEngineLocal[^\n]*'),'\n// Slot 1 of the class table 0x0124F11C. Name: Ego_r.pdb and FableWin.pdb. Was a class named after the address.'),('m_openedExperienceSpending','OpenedExperienceSpending'),('m_tutorialsPlayed','TutorialsPlayed'),('context, bool version)','context, bool)'),('struct CTCInv','class CTCInv'),('CPersistContext::Transfer<signed char> @','CPersistContext::TransferVector<CCharString> @'))
dr('006a0ef0',('class CCreatureActionBase;\nclass CCreatureActionBase;\n','class CCreatureActionBase;\n'))
top84=S.pop('0084c4e0')
dr('0084c4e0',(re.compile(r'\A(//.*\n)+'),top84+'''// Callees: operator new 0x00BFEA1A (0xB4 bytes) and the copy constructor of CCreatureAction_PlayAnimation 0x0084C340; the implicit copy
//   constructor of this class is expanded (its table store follows). engine/CCreatureAction_PlayAnimationWithLookTurning.h declares that
//   constructor, so with it Clone would call it; the class stays in the row.
'''),(re.compile(r'class CCreatureActionBase;\n'),''),(' public:\n',''))
S['006af740']=S['006af740'].replace('WORLDDEF','')
for r in '0054ff70 004d5482 004d5518 004e48c3 006b1070 006b1080 006b13c0 007c2ce0'.split():   # Ego_r.pdb has class and function, the symbol of another equal body
    assert S[r].count('Name: Ego_r.pdb and FableWin.pdb.')==1,r; S[r]=S[r].replace('Name: Ego_r.pdb and FableWin.pdb.','Name: FableWin.pdb; Ego_r.pdb has the class and the function too, its body folded with an equal one.')
for r,t in S.items(): open(f'{I}src/{r}.cpp','w').write(t)
# ---- a caller: its class gets the namespace, and the two functions their PDB spelling
t=head('007bdcfc')
for a,b in(('// Leaf: GetShotDamage\n','// Leaf: ?GetShotDamage@CTCShotDefinitionMultiArrow@NThingShot@@UBEMXZ\n'),('// CTCShotDefinitionMultiArrow::GetShotDamage() const','// NThingShot::CTCShotDefinitionMultiArrow::GetShotDamage() const'),('// CTCShotDefinitionBase::GetShotDamage() @ 0x007BEE10 (manifest "CTCPhysicsBase::GetAirResistance" is propagated).','// NThingShot::CTCShotDefinitionBase::GetShotDamage() const @ 0x007BEE10. Names: Ego_r.pdb and FableWin.pdb.'),
 ('struct CTCShotDefinitionBase {\n    void*                   __vftable;              // +0x00\n','namespace NThingShot {\nstruct CTCShotDefinitionBase {\n'),('    float GetShotDamage() const;                    // 0x007BEE10','    virtual float GetShotDamage() const;            // 0x007BEE10, slot 31 of the class table (the other slots are not modelled)'),
 ('    float GetShotDamage() const;\n};\n','    virtual float GetShotDamage() const;\n};\n}\n'),('float CTCShotDefinitionMultiArrow::Get','float NThingShot::CTCShotDefinitionMultiArrow::Get')): assert t.count(a)==1,a; t=t.replace(a,b)
t=t.rstrip()+'''
// The map's LowerBound is an inline template function: VC7.1 compiles the copy in this object with the setting at the end of the file, and
// Fable.exe's 0x004365B0 has the project's setting.
#pragma optimize("", on)
'''
S['007bdcfc']=t; open(I+'src/007bdcfc.cpp','w').write(t)
# ---- tests: names of the renamed rows, and a real test for two rows that only printed PASS
R={'004dda7f':[('CTCTargetingAI','CTCTargetingBase')],'004debff':[('CTCTargetingSpirit::vfunc_31','CTCTargetingBase::GetPBestCreatureForInteractionTypeWithinRangeLimit'),('CTCTargetingSpirit_Calls','CTCTargetingBase')],'004d5472':[('CTCShotDefinitionThrow','CTCShotDefinitionBase')],'004d5476':[('CTCShotDefinitionThrow','CTCShotDefinitionBase')],'007bee10':[('CTCShotDefinitionThrow','CTCShotDefinitionBase')],'004dce6f':[('CTCSoundAtmosphereVillage','CTCSoundAtmosphere')],'004e48c3':[('CTCSearchableContainer','CTCContainer')],'00641480':[('ApplyDefActiveState','OnInitialActivate')],'006af740':[('UpdateOldPosition','UpdateOldPos')],'006e2cb0':[('Persist(CPersistContext','OnSerialise(CPersistContext'),('CTCTalk::Persist','CTCTalk::OnSerialise'),('t.Persist','t.OnSerialise')],'007b6a80':[('vfunc_6','OnInitialActivate')],'0055a5b0':[('CScrollBar','CDraggable')],'00578797':[('CHeroStatsBlock_00578797','CTCInventoryExperience'),('b->Transfer(c','b->OnSerialise(c'),('void Transfer(CPersistContext','void OnSerialise(CPersistContext')]}
for r,ed in R.items():
    t=test(r)
    for a,b in ed: assert a in t,(r,a); t=t.replace(a,b)
    T[r]=t
T['007720c0']='''#include <stdio.h>
// CTCShop::OnCreate (0x007720C0): the shopkeeper flag is cleared, nothing else changes.
struct CTCShop { char Before; bool ShopKeeperAvailable; char After; void OnCreate() { ShopKeeperAvailable = false; } };
int main(void)
{
    CTCShop s; s.Before = 7; s.ShopKeeperAvailable = true; s.After = 9;
    s.OnCreate();
    if (s.ShopKeeperAvailable || s.Before != 7 || s.After != 9) { printf("007720c0_TEST FAIL\\n"); return 1; }
    printf("007720c0_TEST PASS\\n");
    return 0;
}
'''
T['005e9aa0']='''#include <stdio.h>
// CTCTavernGame::EndRound (0x005E9AA0): the game is not in session any more, nothing else changes.
struct CTCTavernGame { bool GameFinished; bool GameInSession; float Score; void EndRound() { GameInSession = false; } };
int main(void)
{
    CTCTavernGame g; g.GameFinished = true; g.GameInSession = true; g.Score = 3.0f;
    g.EndRound();
    if (g.GameInSession || !g.GameFinished || g.Score != 3.0f) { printf("005e9aa0_TEST FAIL\\n"); return 1; }
    printf("005e9aa0_TEST PASS\\n");
    return 0;
}
'''
for r,t in T.items(): open(f'{I}tests/{r}.cpp','w').write(t)
print(len(S),'sources',len(T),'tests')
