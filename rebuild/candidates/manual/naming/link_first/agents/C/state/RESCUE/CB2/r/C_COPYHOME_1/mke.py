# e/00804020.cpp was changed by hand after this (2026-12-28: one more switch); do not run this again for it
import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_COPYHOME_1/'
rd=lambda n:open(R+'v/'+n,encoding='latin-1',newline='').read().replace('\r\n','\n')
def wr(a,t): open(R+'e/%s.cpp'%a,'w',encoding='latin-1',newline='').write(t.rstrip('\n')+'\n')
def body(t): return t[re.search(r'(?m)^(?!//)',t).start():]
wr('0041e6d3',rd('a1.cpp').replace('_DTOR_DECL_PASS26   // the destructor is a call: 0x0053FD00','_DTOR_DECL_PASS26   // ~CAction is only declared here: 0x0053FD00'))
u=rd('n2.cpp')
def one(a,b):
    global u
    assert u.count(a)==1,a
    u=u.replace(a,b)
one('#define FABLE_RETAIL_TARGET_POINT_ENEMY_PREDICATE_PASS32\n','')
one('#define FABLE_RETAIL_TARGET_GETTC_LOOKUP_PASS33\n','')
one('// Flags: /d2inlT68\n','')
one([l for l in u.split('\n') if l.startswith('// Inline-budget:')][0],"""// Inline-budget: inline_depth(0) -- the two calls of vector<CTargetPoint>::erase(first, last) 0x00808520 at 0x00804726 and 0x00804798; in plain C++
//   VC7.1 expands both; with /d2inlT68 it calls them, but then the copy of __find_if 0x00807C30 in this object differs from its own row.
// Inline-budget: inline_depth(0) -- the two calls of the vector's copy constructor 0x00808470 at 0x00804B25 (old_targets) and 0x00804FAA (shuffle_list); the
//   copy to new_targets between them is expanded, 0x00804AD2..0x00804B14. The call of LowerBound 0x0040F020 at 0x00804373 stands in engine/CThing.h.""")
one('#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND\n',"""// The next four give the copies of the called templates (0x00807B70 0x00807F20 0x00809A70 0x00809D60 0x00809F80 0x0080A850 0x0080A910) the bytes of their own rows.
#define FABLE_RETAIL_TARGET_POINT_ENEMY_PREDICATE_PASS32
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
""")
one('TARGET_POINT_FOV_EXTERNAL_PASS32\n','TARGET_POINT_FOV_EXTERNAL_PASS32   // CThingFilter_IsInFOV::operator()(CTargetPoint) is only declared here: 0x006A7380\n')
i=u.index('#define'); u=u[:i]+'#define FABLE_RETAIL_TARGET_GETTC_LOOKUP_PASS33\n'+u[i:]
wr('00804020',u)
wr('006ac140','''// CThingPlayerCreature::ResetThingReactions() -- for every AI creature that thing scans see: forget which creature attacked it last
// Leaf: ?ResetThingReactions@CThingPlayerCreature@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AC140, length 182 bytes (192 with padding).
// Callees: malloc 0x00BFEA0E and free 0x00BFEA14 (the nodes of the STLport list), CThing::GetThingSearchTools 0x004C7A50,
//   CThingSearchTools::GetAllLeafThings<CThingAICreature, list<CThingAICreature*>, CThingFilter_None> 0x006AE830 (the spelling of FableWin.pdb),
//   CBaseIntelligentPointer: ctor 0x00A01B10, SetPItem 0x00A01B90, GetPItem 0x00A01B50, dtor 0x00A01C10.
// Shape: CThingCreatureBase::ClearAttackedByCreature (0x006691C0, expanded) per element: PLastAttackedByCreature (+0xF4) = 0 through a
//   CIntelligentPointer<CThingCreatureBase> temporary (vtable 0x0123E7D8); the list's inline clear and the free of its node at the end.
// The unused copy of the called template in this object has the bytes of 0x006AE830.
'''+body(rd('b1.cpp')).replace('\n\n#define FABLE_RETAIL_STLP_LIST','\n#define FABLE_RETAIL_STLP_LIST').replace('CThingPlayerCreature.h"\n\n','CThingPlayerCreature.h"\n'))
wr('008ccd70','''// CCreatureAction_BalverineCorneredJumpIntoSky::FinishAction() -- after the base: the balverine may be willed and pushed again and is fully visible; when the jump ran its full time, it is put down at EndPos facing its living target and enters an intangible mode that ends with the drop out of the sky
// Leaf: ?FinishAction@CCreatureAction_BalverineCorneredJumpIntoSky@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CCD70, 685 bytes (+ int3 padding), virtual FinishAction, plain `ret`.
// Callees: CCombatActionBase::FinishAction 0x00859A20 (direct), CBaseIntelligentPointer::GetPItem 0x00A01B50 (PCreature +0x08,
//   PTarget +0xA8), CTCWillResponse::SetThingAsNotBloodyWillableAtAll 0x007E4040, the physics component's slots 84 SetAsPushableByHero
//   (+0x150), 31 ResetPosition (+0x7C) and 75 SetRHSet (+0x12C), CTCGraphicAppearance::SetAlpha 0x004BFAC0, CThing::GetPos
//   0x004C73D0, C3DVector::AccurateNormalise 0x00A14440, CVectorMap::LowerBound 0x0040F020 (GetTC, expanded: the mode manager is
//   bit 17 of +0x24, the particle attacher bit 2 of +0x30), CDefClassBase::GetSubDef<CBalverineBattleDef> 0x008CD0D0, operator new
//   0x00BFEA1A, the two constructors of CCreatureAction_BalverineDropInFromSky 0x008CCC10 (owner, target) and 0x008CCBD0 (owner),
//   NCreatureMode::CModeIntangible 0x008E72D0, CCountedPointer<CModeBase>(CModeBase*) 0x00718A00, CTCCreatureModeManager::AddMode
//   0x0073ACC0, CTCParticleAttacher::DetachParticles 0x007F8860.
// Shape: the facing is `C3DVector(to.X - from.X, to.Y - from.Y, 0)`, normalised and copied into a CRightHandedSet temporary with Up (0,0,1);
//   the target is a named local, read before the creature's position. The mode's time is CBalverineBattleDef::TimeInTrees, 5 seconds
//   when the creature has no such def.
// The unused copy of GetSubDef in this object has the bytes of 0x008CD0D0.
'''+body(rd('c2.cpp')))
wr('0090ca60','''// CAIStateGroup_MinionGossip::OnReplace() -- withdraws the creature's own request for a gossip, clears the gossip partner, ends the gossip mode (0x1B) and notes the frame of the last gossip
// Leaf: ?OnReplace@CAIStateGroup_MinionGossip@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090CA60, length 287 bytes (+ int3 padding).
// Callees: CMessageEventFilter_IsOriginatedByThing ctor 0x006AF2B0, CAIStateGroupBase::GetWorld 0x008FCFC0 (twice),
//   CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<IsOfType, IsOriginatedByThing> > 0x0090DEE0 (the spelling of FableWin.pdb),
//   CMessageEventManager::RemoveMessage 0x00493B5B, CVectorMap::LowerBound 0x0040F020 (GetTC, expanded: CTCGossip is bit 1 of +0x38,
//   CTCCreatureModeManager bit 17 of +0x24), CBaseIntelligentPointer ctor / SetPItem / GetPItem / dtor (temporary, vtable 0x0123E7E0),
//   CTCCreatureModeManager::RemoveMode 0x0073ABA0, CWorld::GetFrame 0x0049D870.
// Shape: both components are used without a test; the gossip partner is cleared through a CIntelligentPointer temporary of null.
// The unused copy of the called template in this object has the bytes of 0x0090DEE0.
'''+body(rd('d5.cpp')))
wr('00ab1660',rd('e1.cpp').replace([l for l in rd('e1.cpp').split('\n') if 'CArray wave' in l][0]+'\n',''))
wr('009415b0','''// CAIStateGroup_KidPlayHopscotch::Cleanup() -- while the hopscotch board is alive: give the kid's place on it free and withdraw the kid's own "hopscotch playing" message (type 0x18)
// Leaf: ?Cleanup@CAIStateGroup_KidPlayHopscotch@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009415B0, length 222 bytes (+ int3 padding). Vtable slot 9.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (PHopscotchBoard +0x15, three times), CVectorMap::LowerBound 0x0040F020 (GetTC,
//   expanded: key 0x2D = CTCSingleUserActionPoints, bit 13 of +0x24), CTCUserActionPointBase::IsActionPointFree 0x007FEBF0 and
//   SetActionPointAsFree 0x007FEF40, CAIStateGroupBase::GetWorld 0x008FCFC0 (twice),
//   CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<IsOfType, IsOriginatedByThing> > 0x0090DEE0 (the spelling of FableWin.pdb),
//   CMessageEventManager::RemoveMessage 0x00493B5B.
// Shape: IS_THING_ALIVE on the pointer at an odd address (the bool at +0x14 stands before it); the component is used without a test; the
//   constructor of CMessageEventFilter_IsOriginatedByThing that takes the id is inline in the header and expanded here (two dword copies).
'''+body(rd('m2.cpp')))
wr('006ae830','''// CThingSearchTools::GetAllLeafThings<CThingAICreature, list<CThingAICreature*>, CThingFilter_None>(filter, things) const -- every AI creature that thing scans see goes to the end of the list
// Leaf: ??$GetAllLeafThings@VCThingAICreature@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@VCThingFilter_None@@@CThingSearchTools@@QBEXABVCThingFilter_None@@AAV?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AE830, length 115 bytes (`ret 8`).
// Identity: type list 1 = CThingAICreature, a list (nodes from malloc(0x0C)), a filter that leaves no call and no test; FableWin.pdb has this
//   spelling in the object of CThingPlayerCreature, whose ResetThingReactions 0x006AC140 is the only caller; the pointer goes into the list as it is.
// Callees: CThingSearchTools::PeekTypeList 0x0049C780, malloc 0x00BFEA0E (the list node).
// Shape: CThing::IsIncludedInThingScans is expanded (`not cl ; test cl,1`); the filter accepts every thing and leaves no code.
'''+rd('h1.cpp'))

f=[l.strip() for l in open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/files.txt') if '_00ab1660.cpp' in l][0]
wr('00ab3550',"""// C3DAnimationBuilder::`scalar deleting destructor'(unsigned int) -- destroys the prefixes, then the base, and frees the object when bit 0 of the flags is set
// Leaf: ??_GC3DAnimationBuilder@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB3550, slot 0 of the vftable 0x0129E9C8, which RTTI gives to C3DAnimationBuilder.
// Callees: ~vector<CCharString> 0x00414EF0 (AddedBonePrefixes +0x04), ~CBaseClassNonCopyable 0x0099A300, operator delete 0x00BFE9BC.
// Option S thin row: the landed constructor 0x00AB1660 stores the vftable and so emits this function as a pick-any COMDAT with retail's bytes.
#include "../src/compiled/"""+f.split('src/compiled/')[1]+'"')

wr('00414ef0',"""// CArray<CCharString>::~CArray<CCharString>() -- destroys the strings from first to last, then frees their block when there is one
// Leaf: ??1?$CArray@VCCharString@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00414EF0, length 49 bytes, plain `ret`. Its only caller is 0x00AB3556, in the scalar deleting destructor of C3DAnimationBuilder.
// Identity: Ego_r.pdb (00414E80) and FableWin.pdb (01912A20) have this name in command_line.obj; the elements are 4 bytes and each goes to ~CCharString.
// Callees: ~CCharString 0x0099EAE0, free 0x00BFEA14.
// Option S thin row: the landed constructor 0x00AB1660 holds the member AddedBonePrefixes and so emits this function as a pick-any COMDAT with retail's bytes.
#include "../src/compiled/"""+f.split('src/compiled/')[1]+'"')
