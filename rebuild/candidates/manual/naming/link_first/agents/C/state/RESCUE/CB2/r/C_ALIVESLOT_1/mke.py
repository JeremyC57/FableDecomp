import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ALIVESLOT_1/'
rd=lambda n:open(R+'v/'+n,encoding='latin-1').read()
def wr(a,t):
    assert all(ord(c)<128 for c in t),a
    open(R+'e/%s.cpp'%a,'w').write(t.rstrip('\n')+'\n')
code=lambda t:t[re.search(r'(?m)^(?!//)',t).start():]
H={}
H['009226b0']=('26b0_r.cpp','''// CAIStateGroup_Drunk::IsStillValid() const -- the group goes on while the creature is drunk and no player interaction is aimed at it
// Leaf: ?IsStillValid@CAIStateGroup_Drunk@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009226B0, length 156 bytes (+ int3 padding). FableWin.pdb: ai_state_group_drunk.cpp, lines 86-95.
// Callees: CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing&) 0x006AF290, CAIStateGroupBase::PeekWorld 0x008FCFA0,
//   CMessageEventManager::FindMostRecentMessage with the bound pair of filters 0x008D46D0, the const LowerBound 0x004365B0 of the component map (interface 0xC3, drunkenness).
// Shape: the message is kept in edi over the look-up; the answer of PeekTC is not tested, so without the component the pointer is not set (`mov eax,[esp+8]`).
''')
H['00922600']=('2600_r.cpp','''// CAIStateGroup_Drunk::IsRunnable() -- the group can start when no player interaction is aimed at the creature, its brain runs no state group, and it is drunk
// Leaf: ?IsRunnable@CAIStateGroup_Drunk@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00922600, length 166 bytes (+ int3 padding), slot 11 of the class table. FableWin.pdb: ai_state_group_drunk.cpp, lines 70-82.
// Callees: CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing&) 0x006AF290, CAIStateGroupBase::PeekWorld 0x008FCFA0,
//   CMessageEventManager::FindMostRecentMessage with the bound pair of filters 0x008D46D0, CAIBrain::PeekCurrentStateGroupName 0x0088B7D0, the const LowerBound 0x004365B0
//   of the component map (interface 0xC3, drunkenness).
// Shape: a message gives `xor al,al`; the three other tests are one && chain that is returned through eax.
''')
H['0092c5a0']=('c5a0_r.cpp','''// CAIStateGroup_MinionSleep::IsStillValid() const -- sleep goes on until the creature is attacked (when it belongs to a village), lies away from its bed, dies, is hit, or the bed is gone
// Leaf: ?IsStillValid@CAIStateGroup_MinionSleep@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092C5A0, length 404 bytes (+ int3 padding). FableWin.pdb: ai_state_group_minion_sleep.cpp, lines 180-215.
// Callees: LowerBound 0x0040F020 of the component map (interfaces 0x23 village member and 0x31 creature modes) and the const one 0x004365B0 (interface 0x42 entity events),
//   CTCVillageMember::GetPVillage 0x007EE540, CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing&) 0x006AF290,
//   CAIStateGroupBase::PeekWorld 0x008FCFA0, CMessageEventManager::FindMostRecentMessage with the bound pair of filters 0x008D46D0,
//   CTCCreatureModeManager::GetCurrentMode 0x0073A6E0 (GetType is slot 1 of the mode), CThing::GetPos 0x004C73D0, CTCEntityEvents::HasEventOfType 0x00811340,
//   CBaseIntelligentPointer::GetPItem 0x00A01B50 (twice, IS_THING_ALIVE of the bed).
// Layout: the base CAIStateGroup_GoToBed has PBed +0x14 and BedPos +0x3C.
// Shape: the distance is taken in x and y only; the entity events are asked through a const thing, so their look-up is the const one.
''')
H['0091cdc0']=('cdc0_r.cpp','''// CAIStateGroup_MinionReactToNoise::IsRunnable() -- within two minutes of the last interaction: a thing heard inside the creature's home starts an investigation, unless another
//   creature has told the home already that it deals with a noise there; the group takes the position and sends that message itself, for two seconds
// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToNoise@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091CDC0, length 384 bytes, slot 11 of the class table 0x0128A104. FableWin.pdb: ai_state_group_minion_react_to_noise.cpp, lines 56-92.
// Callees: CWorld::GetFrame 0x0049D870, LowerBound 0x0040F020 of the component map (interface 0x34, perception), CTCPerceiveThing::GetPerceivedThing 0x007446A0,
//   CThing::GetPos 0x004C73D0, CBaseIntelligentPointer::GetPItem 0x00A01B50 (the creature's HomeBuilding, +0x168), CAIStateGroupBase::GetWorld 0x008FCFC0,
//   CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing&) 0x006AF290, CMessageEventManager::FindMostRecentMessage with the bound pair of
//   filters 0x008D46D0, CThingBuilding::IsPointInside 0x0082D000, CMessageEventManager::AddMessage 0x00687540, __ftol2 0x00BFEA70.
// Globals: CMainGameComponent::ConstantFPS 0x01375550; 120.0f 0x0128FF64.
// Layout: NoisePosition +0x14, InvestigatingNoise +0x20, FoundNoiseMaker +0x21, FrameOfLastInteraction +0x24.
''')
H['009683a0']=('83a0_r.cpp','''// CAIStateGroup_TavernKeeper::GetPaymentRequest() -- look once for a payment request aimed at the tavern keeper; when there is one, remember who asks (PPayee) and which jug slot is meant
// Leaf: ?GetPaymentRequest@CAIStateGroup_TavernKeeper@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009683A0, length 192 bytes (+ int3 padding). FableWin.pdb: ai_state_group_tavern_keeper.cpp, lines 432-446.
// Callees: CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing&) 0x006AF290, CAIStateGroupBase::AIAction_WaitForMessageCallback with the
//   bound pair of filters 0x00969760, CBaseIntelligentPointer: GetPItem 0x00A01B50, constructor 0x00A01B10, SetPItem 0x00A01B90, destructor 0x00A01C10.
// Data: class table of CIntelligentPointer<CThingAICreature> 0x0123E7E0.
// Layout: PPayee +0x2C, JugSlot +0x5C, PaymentRequestMessage +0x64.
// Shape: the sender counts only when it is an AI creature (all five low bits of its type flags +0x6C are set); PPayee is written through a temporary pointer.
''')
H['00969760']=('9760_r.cpp','''// CAIStateGroupBase::AIAction_WaitForMessageCallback<CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_IsTargettedAtThing> >(EAIActionRepeat, const TFilter&,
//   const CMessageEvent**) -- look for the newest message that the filter takes; without one the brain waits a frame, and the look is repeated only when asked for
// Leaf: ??$AIAction_WaitForMessageCallback@V?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsTargettedAtThing@@@@@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@ABV?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsTargettedAtThing@@@@PAPBVCMessageEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00969760, length 120 bytes, `ret 0Ch`. Name: Ego_r.pdb and FableWin.pdb. The only caller is 0x009683D8, CAIStateGroup_TavernKeeper::
//   GetPaymentRequest; 0x0091A670 is the same template with three filters.
// Callees: CAIStateGroupBase::IsStopping 0x008FD010 (twice), CAIStateGroupBase::PeekWorld 0x008FCFA0, CMessageEventManager::FindMostRecentMessage with the bound pair of filters
//   0x008D46D0, slot 2 of the brain's class table.
// Shape: the message is stored through the pointer before it is tested; 4 (in progress) is the answer after one look, unless the repeat is ACTION_REPEAT_UNTIL_FINISHED.
''')
for a,(f,h) in H.items(): wr(a,h+code(rd(f)))
f=rd('f290_r.cpp'); h=re.match(r'(?://.*\n)+',rd('f290.cpp'))[0]; wr('006af290',h+code(f))
P='''// Shape: the filter is a CIsThingAlive on Me, built and destroyed in a block of its own. The spawned function takes the thing by value: the copy of Me into the argument is
//   expanded, the copy into its member is a call.
'''
G={
'00da6d50':'''// NScript::CQ_MinionClifftopChaseScript::CBalverineFightingGuard::Main() -- the guard fighting the balverines: the script runs while the guard lives; the guard and the nearest
//   MinionAttackingGuard are set on each other; once: after the quest start screen the guard's health bar is shown, and when the hero comes near the guard speaks; when the attacker is
//   dead the hero is rewarded and thanked and the guard follows; then the parent's GuardChatter is started for the guard, who is removed when the mission ends
// Leaf: ?Main@CBalverineFightingGuard@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DA6D50, length 1168 bytes, plain `ret`. Slot 1 of the class table 0x012D7490, which Alloc 0x00DA4B80 stores; registered in 0x00DA34B0
//   under "BalverineFightingGuard". FableWin.pdb: q_minionclifftopchase.hpp, lines 644-683.
// Callees: CScriptThing: copy constructor 0x004ABE90, destructor 0x004AA840, constructor 0x006E7B40; CEntityScriptBase::SetPredicate 0x00F35B10 and IsActiveThreadTerminating
//   0x00F35B30, IsDistanceBetweenThingsUnder 0x00CBE2FF (`__fastcall`), CCharString 0x0099EBF0 / ~CCharString 0x0099EAE0 / operator+ 0x0099F570, operator new 0x00BFEA1A,
//   CSpawnedFuncBase constructor 0x00CDD450, CScriptBase::AddSpawnedFunction 0x00CB7E50; CQ_MinionClifftopChaseScript::GuardChatter 0x00DA71E0 is given by address.
// Data: class tables of CIsThingAlive 0x012C32F0 and of the spawned function 0x012D771C; pGlobalScriptDef 0x0143E90C (+0xD44 MCC_GuardTalkingDistance, +0xD50
//   MCC_SavedGuardMoralityGain).
// Layout: ParentClass +0x14, PMasterData +0x18, ExplainedAboutSummoning +0x1C, HealthBarID +0x20; of the parent MissionFailed +0x49, MissionSucceeded +0x4A, QuestStartScreened +0x4B.
'''+P+'''// Inline-budget: inline_depth(0) -- in engine/CIsThingAlive.h: the copy of Me into the filter is a call (0x00DA6D70 to 0x004ABE90); in engine/CQ_MinionClifftopChaseScript.h: the
//   copy into the spawned function's member (0x00DA710F to 0x004ABE90) and the destructor of its argument (0x00DA7118 to 0x004AA840) are calls, while the copy of Me into that
//   argument is expanded at 0x00DA70A9. Tried first: the plain text, and it with /d2inlT and /d2inlS; none is equal.
''',
'00da7830':'''// NScript::CQ_MinionClifftopChaseScript::CCorneredGuard::Main() -- the cornered guard: the script runs while the guard lives; the guard and the nearest MinionAttackingGuard are set on
//   each other; once: until the attacker is dead or the hero is within 15 units, whichever of the two is hit is healed; then the guard's health bar is shown and the guard calls for help
//   if the attacker still lives; when it is dead the hero is rewarded and thanked and the guard follows; then the parent's GuardChatter is started for the guard, who is removed when the
//   mission ends
// Leaf: ?Main@CCorneredGuard@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DA7830, length 1280 bytes, plain `ret`. Slot 1 of the class table 0x012D7580, which Alloc 0x00DA5C90 stores; registered in 0x00DA34B0
//   under "CorneredGuard". FableWin.pdb: q_minionclifftopchase.hpp, lines 875-932.
// Callees: as 0x00DA6D50, and IsDistanceBetweenThingsOver 0x00CBE3EA (`__fastcall`), CScriptThing::IsAlive 0x004AB130 (called for the attacker before the call for help, elsewhere
//   expanded).
// Data: class tables of CIsThingAlive 0x012C32F0 and of the spawned function 0x012D771C; pGlobalScriptDef 0x0143E90C (+0xD50 MCC_SavedGuardMoralityGain).
// Layout: ParentClass +0x14, PMasterData +0x18, AskedForHerosHelp +0x1C, HealthBarID +0x20; of the parent MissionFailed +0x49, MissionSucceeded +0x4A.
'''+P+'''// Inline-budget: inline_depth(0) -- in engine/CIsThingAlive.h: the copy of Me into the filter is a call (0x00DA7850 to 0x004ABE90); in engine/CQ_MinionClifftopChaseScript.h: the
//   copy into the spawned function's member (0x00DA7C5B to 0x004ABE90) and the destructor of its argument (0x00DA7C64 to 0x004AA840) are calls, while the copy of Me into that
//   argument is expanded at 0x00DA7BF9. Tried first: the plain text, and it with /d2inlT and /d2inlS; none is equal.
'''}
for n,a in (('6d50','00da6d50'),('7830','00da7830')):
    t=rd(n+'_w.cpp').split('\n'); d='\n'.join(l for l in t if not l.startswith('//')); wr(a,G[a]+d)
