# C_CAMTAB_1: the class tables of the camera modes and camera script modules are whole

Account C link-first kit, from A's list of wrong and short class tables (group CAMERA). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

86 rows. 34 functions take another name; the others keep theirs and only call by better names. Shared headers: 16 edited, 15 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_CAMTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0056CF20 | `void dtor_0056cf20(TreeList *)` | `std::_List_base<std::pair<C3DVector, float>>::~_List_base<std::pair<C3DVector, float>>(void)` | STLport; the element type is that of CPhysicsState::Attractors in Ego_r.pdb and FableWin.pdb |
| 0x0056D6E0 | `void Pair::DestroyPairMembers_0056d6e0(void)` | `NCameraModes::CPhysicsState::~CPhysicsState(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0056E1F0 | `void * CBase::ScalarDeletingDestructor(unsigned int)` | `void * NCameraModes::CBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005ED0E0 | `bool CScriptModuleBase::IsFinished(void)` | `bool NCameraModes::CScriptModuleBase::IsFinished(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005ED420 | `void * CScriptModuleTavernGame_scalar_deleting_destructor(CScriptModuleTavernGame *, in...` | `void * NCameraModes::CScriptModuleTavernGame::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00637830 | `void * CMoveOnCylinder::ScalarDeletingDestructor(unsigned int)` | `void * NCameraModes::CMoveOnCylinder::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0069E060 | `float CScriptedControl::GetObservedThingCurrentMeshHeight(void)` | `float NCameraModes::CScriptedControl::GetObservedThingCurrentMeshHeight(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0069E6B0 | `void * CStringAndCageBase::`scalar deleting dtor'(unsigned int)` | `void * NCameraModes::CStringAndCage::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0069E700 | `void * CScriptedControl_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCameraModes::CScriptedControl::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00718810 | `void * CScriptModuleGoToLookAt_CompositeScalarDeletingDestructor(void *, int, unsigned ...` | `void * NCameraModes::CScriptModuleGoToLookAt::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007AB4B0 | `void * CScriptModuleCameraOnAStick_scalar_deleting_destructor(CScriptModuleCameraOnASti...` | `void * NCameraModes::CScriptModuleCameraOnAStick::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00850670 | `void * CPhysicsLeaf::`scalar deleting dtor'(unsigned int)` | `void * NCameraModes::CPhysicsLeaf<NCameraModes::CPhysicsTargetModelGoTo, NCameraModes::CPhysicsForceModelGotoOutsideSimple, NCameraModes::CPhysicsCoordCartesian>::`sca...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00851E50 | `bool CScriptModuleSelfTerminateBase_IsFinished(CScriptModuleSelfTerminateBase *)` | `bool NCameraModes::CScriptModuleSelfTerminateBase::IsFinished(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00851ED0 | `void CScriptModuleTransitionBetweenPoints::SetUpTransitionCamera(C3DVector const &, C3D...` | `void NCameraModes::CScriptModuleTransitionBetweenPoints::SetUpTransitionCamera(C3DVector const &, C3DVector const &, C3DVector const &, C3DVector const &, long, float)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00853260 | `unsigned char NCameraModes::CScriptModuleSpline::IsFinished(void) const` | `bool NCameraModes::CScriptModuleSpline::IsFinished(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00853580 | `void NCameraModes::CScriptModuleTransitionBetweenPoints::Update(void)` | `void NCameraModes::CScriptModuleTransitionBetweenPoints::Update(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008543B0 | `bool CClass_008543b0::vfunc_5(void **)` | `bool NCameraModes::CScriptModuleSpline::GetModuleFOV(float &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00854450 | `void * CScriptModuleTransitionBetweenPoints_CompositeScalarDeletingDestructor(void *, i...` | `void * NCameraModes::CScriptModuleTransitionBetweenPoints::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008544C0 | `void * CScriptModuleFOVZoomStayRelative_CompositeScalarDeletingDestructor(void *, int, ...` | `void * NCameraModes::CScriptModuleFOVZoomStayRelative::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00854580 | `void * CScriptModuleOpenGate_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCameraModes::CScriptModuleOpenGate::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008545B0 | `void * CScriptModuleFullTransition_scalar_deleting_destructor(CScriptModuleFullTransiti...` | `void * NCameraModes::CScriptModuleFullTransition::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008545D0 | `void * CScriptModuleSpline_scalar_deleting_destructor(CScriptModuleSpline *, int, unsig...` | `void * NCameraModes::CScriptModuleSpline::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0085CA40 | `void * CPhysicsLeaf_0085ca40::`scalar deleting dtor'(unsigned int)` | `void * NCameraModes::CPhysicsLeaf<NCameraModes::CPhysicsTargetModelGoTo, NCameraModes::CPhysicsForceModelRigid, NCameraModes::CPhysicsCoordRigid>::`scalar deleting dto...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00873490 | `void * CZTargetNew_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCameraModes::CZTargetNew::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008734C0 | `void * CStringAndCageBase::`scalar deleting dtor'(unsigned int)` | `void * NCameraModes::CSACCombat::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00873B20 | `void * CSimplePointBase_scalar_deleting_destructor(CSimplePointBase *, int, unsigned int)` | `void * NCameraModes::CSimplePointBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00873B40 | `void * CFirstPerson_scalar_deleting_destructor(CFirstPerson *, int, unsigned int)` | `void * NCameraModes::CFirstPerson::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00874CC0 | `void dtor_00874cc0(TreeList *)` | `std::_List_base<C2DVector>::~_List_base<C2DVector>(void)` | STLport; the element type is that of CPCMouseLook::MouseInputs in Ego_r.pdb and FableWin.pdb |
| 0x00874E70 | `void * CPCMouseLook_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCameraModes::CPCMouseLook::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0087B640 | `void * CProjectileWeapon_scalar_deleting_destructor(CProjectileWeapon *, int, unsigned ...` | `void * NCameraModes::CProjectileWeapon::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008AAE80 | `NCameraModes::CScriptModuleDolly::CScriptModuleDolly(C3DVector const &, C3DVector const...` | `NCameraModes::CScriptModuleDolly::CScriptModuleDolly(C3DVector const &, C3DVector const &, float &)` | FableWin.pdb, Ego_d.pdb |
| 0x008AAED0 | `void * CScriptModuleDolly_scalar_deleting_destructor(CScriptModuleDolly *, int, unsigne...` | `void * NCameraModes::CScriptModuleDolly::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008AAEF0 | `NCameraModes::CScriptModuleDollyThing::CScriptModuleDollyThing(void *, C3DVector const ...` | `NCameraModes::CScriptModuleDollyThing::CScriptModuleDollyThing(CThing *, C3DVector const &, float &)` | FableWin.pdb, Ego_d.pdb |
| 0x008AAF30 | `void * CScriptModuleDollyThing::ScalarDeletingDestructor(unsigned int)` | `void * NCameraModes::CScriptModuleDollyThing::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0056E0E0 | `NCameraModes::CBase::~CBase(void)` | 0x0056E1F0, 0x00637830, 0x0069E6B0, 0x008734C0, 0x00873B20, 0x00873B40 |
| 0x005ED120 | `NCameraModes::CScriptModuleBase::~CScriptModuleBase(void)` | 0x007AB4B0, 0x008545B0, 0x008545D0, 0x008AAED0, 0x008AAF30 |
| 0x005ED210 | `NCameraModes::CScriptModuleGoToLookInDirection::~CScriptModuleGoToLookInDirection(void)` | 0x005ED420 |
| 0x0084E420 | `NCameraModes::CBase::CBase(CGameCameraManager &, CDefPointer<CCameraModeDef const> const &)` | 0x00636E90, 0x00873A10, 0x00879620 |
| 0x0087B660 | `NCameraModes::CProjectileWeapon::~CProjectileWeapon(void)` | 0x0087B640 |
| 0x01237F1C | `const CIntelligentPointer<CThing const>::`vftable'` | 0x005ED070, 0x007187C0, 0x00852D10, 0x00852D90, 0x008530B0, 0x00853120, 0x00853190 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 0x005ED070 |
| 0x0125C37C | `const NCameraModes::CStringAndCageBase::`vftable'` | 0x0069E6B0, 0x008734C0 |
| 0x01275974 | `const NCameraModes::CPhysicsLeaf<NCameraModes::CPhysicsTargetModelGoTo, NCameraModes::CPhysicsForceModelGotoOutsideSi...` | 0x00850670 |
| 0x01276AEC | `const NCameraModes::CPhysicsLeaf<NCameraModes::CPhysicsTargetModelGoTo, NCameraModes::CPhysicsForceModelRigid, NCamer...` | 0x0085CA40 |

**Not a plain rename.** The rows wrote the class tables of the camera code too short, or with a wrong name in a slot: each row had its own small copy of a class, mostly with one virtual function. A call through a missing slot would read the bytes behind the table. The classes now come from the shared headers, with every virtual function in the order of the PDBs.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. All 39 tables now have Fable.exe's length and Fable.exe's function in every slot:

| Table | Class | Slots in Fable.exe | Slots at HEAD | Slots now | Rows that write it now |
|---|---|---|---|---|---|
| 0x0124DD74 | CBase | 24 | 1 | 24 | 0x0056CF20 0x0056D6E0 0x0056E0E0 0x0056E1F0 |
| 0x0124DDDC | CCameraPointModeBase | 30 | 1 | 30 | 0x0056E2D0 0x0056E2F0 |
| 0x0124DE5C | CSnapToPoint | 30 | 1 | 30 | 0x0056E3E0 |
| 0x01255F74 | CScriptModuleBase | 9 | 1 | 9 | 41 rows |
| 0x01255F9C | CScriptModuleGoToLookInDirection | 9 | 1 | 9 | 0x005ED190 0x005ED210 0x005ED3E0 |
| 0x01255FC4 | CScriptModuleTavernGame | 9 | 1 | 9 | 0x005ED240 0x005ED420 |
| 0x0125A064 | CMoveOnCylinder | 24 | 1 | 24 | 0x00636E90 0x00637830 |
| 0x0125C37C | CStringAndCageBase | 32 | 1, 2 | 32 | 0x0069DE00 0x0069DE30 0x0069E6B0 0x008733D0 0x008734C0 |
| 0x0125C404 | CStringAndCage | 32 | 1 | 32 | 0x0069DE00 0x0069DE30 0x0069E6B0 |
| 0x0125C48C | CFixedDolly | 30 | 1 | 30 | 0x0069DF50 |
| 0x0125C58C | CScriptedControl | 24 | 1 | 24 | 0x00699B00 0x0069DFE0 0x0069E700 |
| 0x012657D8 | CScriptModuleGoToLookAt | 9 | 1 | 9 | 0x00715A70 0x007187C0 0x00718810 0x00852D10 |
| 0x0126CF04 | CScriptModuleCameraOnAStick | 9 | 1 | 9 | 0x007AB450 0x007AB4B0 |
| 0x012758F4 | CSubComponentBase | 4 | 1, 2, 4 | 4 | 0x0084FC20 0x0084FCF0 0x008500B0 0x00850580 0x00850670 0x0085C950 0x0085CA40 |
| 0x01275908 | CPhysicsCoordModelBase | 1 | 1 | 1 | 0x0084FC20 0x0084FCF0 0x008500B0 0x00850580 0x00850670 0x0085C950 0x0085CA40 |
| 0x01275910 | CPhysicsCoordCartesian | 1 | 1 | 1 | 0x0084FC20 0x0084FCF0 0x008500B0 0x00850580 0x00850670 |
| 0x01275918 | CPhysicsTargetModelGoTo | 4 | 4 | 4 | 0x0084FC20 0x0084FCF0 0x008500B0 0x00850580 0x00850670 0x0085C950 0x0085CA40 |
| 0x01275950 | CPhysicsForceModelGotoOutsideSimple | 8 | 1 | 8 | 0x0084FC20 0x0084FCF0 0x008500B0 0x00850580 0x00850670 |
| 0x01275974 | CPhysicsLeaf&lt;.., CPhysicsForceModelGotoOutsideSimple, CPhysicsCoordCartesian&gt; | 4 | 2 | 4 | 0x0084FC20 0x0084FCF0 0x008500B0 0x00850580 0x00850670 |
| 0x012759CC | CScriptModuleSelfTerminateBase | 9 | 1, 2 | 9 | 0x00852490 0x008530B0 0x00853120 0x00853190 0x00854310 0x00854410 0x00854500 0x00854540 0x00854580 |
| 0x012759F4 | CScriptModuleTransitionBetweenPoints | 9 | 1 | 9 | 0x008524C0 0x00852510 0x00852D90 0x00854450 |
| 0x01275A1C | CScriptModuleFOVZoom | 9 | 1 | 9 | 0x00852560 0x00854380 0x00854480 |
| 0x01275A44 | CScriptModuleFullTransition | 9 | 1 | 9 | 0x008525F0 0x008545B0 |
| 0x01275A6C | CScriptModuleSpline | 9 | 1 | 9 | 0x00852710 0x008545D0 |
| 0x01275A94 | CScriptModuleFOVZoomStayRelative | 9 | 9 | 9 | 0x00852E10 |
| 0x01275ABC | CScriptModuleOpenChest | 9 | 1, 4 | 9 | 0x00852490 0x008530B0 0x00853120 0x00853190 0x00854310 0x00854410 0x00854500 0x00854540 0x00854580 |
| 0x01275AE4 | CScriptModuleUseLamp | 9 | 1, 4 | 9 | 0x00852490 0x008530B0 0x00853120 0x00853190 0x00854310 0x00854410 0x00854500 0x00854540 0x00854580 |
| 0x01275B0C | CScriptModuleOpenGate | 9 | 1 | 9 | 0x00852490 0x008530B0 0x00853120 0x00853190 0x00854310 0x00854410 0x00854500 0x00854540 0x00854580 |
| 0x01276AC0 | CPhysicsCoordRigid | 1 | 1 | 1 | 0x0085C950 0x0085CA40 |
| 0x01276AC8 | CPhysicsForceModelRigid | 8 | 1 | 8 | 0x0085C950 0x0085CA40 |
| 0x01276AEC | CPhysicsLeaf&lt;.., CPhysicsForceModelRigid, CPhysicsCoordRigid&gt; | 4 | 2 | 4 | 0x0085C950 0x0085CA40 |
| 0x0127754C | CZTargetNew | 25 | 1 | 25 | 0x00873200 0x00873490 |
| 0x012775B4 | CSACCombat | 32 | 1 | 32 | 0x008733D0 0x008734C0 |
| 0x01277644 | CSimplePointBase | 24 | 1 | 24 | 0x00873A10 0x00873B20 |
| 0x012776AC | CFirstPerson | 24 | 1 | 24 | 0x008738F0 0x00873B40 |
| 0x01277784 | CPCMouseLook | 24 | 1 | 24 | 0x00874CC0 0x00874E00 0x00874E70 |
| 0x01277804 | CProjectileWeapon | 24 | 1 | 24 | 0x00879620 0x0087B640 0x0087B660 |
| 0x01278160 | CScriptModuleDolly | 9 | 1 | 9 | 0x00892C20 0x008AAE80 0x008AAED0 |
| 0x01278188 | CScriptModuleDollyThing | 9 | 1 | 9 | 0x00892B50 0x008AAEF0 0x008AAF30 |

The one-slot tables 0x01237F1C and 0x01238C6C of CIntelligentPointer&lt;const CThing&gt; and CIntelligentPointer&lt;CThing&gt; are right too. No wrong table line of HEAD stays in any row. 0x007187C0 wrote 0x01237F1C at HEAD under the name `??_7CIntelligentPointer@@6B@`, which HEAD binds to eleven addresses; it writes the same table now under its own name, with the one slot that Fable.exe has.

**Tables that a row no longer writes** (VT_GONE.tsv). Each is written whole by a row of this kit, or by the landed row 0x00A01C50:

| Row | Table at HEAD | Row that writes it now | Its table there |
|---|---|---|---|
| 0x0056E2F0 | `??_7CIntelligentPointer@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` |
| 0x005ED3E0 | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` |
| 0x005ED3E0 | `??_7?$CIntelligentPointer@VCThing@@@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x005ED070 | `??_7CIntelligentPointer_CThing@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x005ED070 | `??_7CIntelligentPointer_CThingConst@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` |
| 0x0069DE00 | `??_7CBase@NCameraModes@@6B@` | 0x0056E0E0 | `??_7CBase@NCameraModes@@6B@` |
| 0x0069E6B0 | `??_7CBase_0056e0e0@@6B@` | 0x0056E0E0 | `??_7CBase@NCameraModes@@6B@` |
| 0x0069E6B0 | `??_7CStringAndCageBase@@6B@` | 0x0069DE30 | `??_7CStringAndCageBase@NCameraModes@@6B@` |
| 0x00850670 | `??_7CPhysicsLeaf@@6B@` | 0x00850580 | `??_7?$CPhysicsLeaf@VCPhysicsTargetModelGoTo@NCameraModes@@VCPhysicsForceModelGotoOutsideSimple@2@VCPhysicsCoordCartesian@2@@NCameraModes@@6B@` |
| 0x00852D10 | `??_7CIntelligentPointer_CThingConst@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` |
| 0x00852D90 | `??_7CIntelligentPointer_CThingConst@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` |
| 0x008530B0 | `??_7CIntelligentPointer_CThingConst@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` |
| 0x00853120 | `??_7CIntelligentPointer_CThingConst@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` |
| 0x00853190 | `??_7CIntelligentPointer_CThingConst@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` |
| 0x00854410 | `??_7?$CIntelligentPointer@VCThing@@@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x00854480 | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` |
| 0x00854480 | `??_7?$CIntelligentPointer@VCThing@@@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x00854500 | `??_7?$CIntelligentPointer@VCThing@@@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x00854500 | `??_7CBaseIntelligentPointer@@6B@` | 0x00A01C50 | `??_7CBaseIntelligentPointer@@6B@` |
| 0x00854540 | `??_7?$CIntelligentPointer@VCThing@@@@6B@` | 0x005ED070 | `??_7?$CIntelligentPointer@VCThing@@@@6B@` |
| 0x00854540 | `??_7CBaseIntelligentPointer@@6B@` | 0x00A01C50 | `??_7CBaseIntelligentPointer@@6B@` |
| 0x0085CA40 | `??_7CPhysicsLeaf_0085ca40@@6B@` | 0x0085C950 | `??_7?$CPhysicsLeaf@VCPhysicsTargetModelGoTo@NCameraModes@@VCPhysicsForceModelRigid@2@VCPhysicsCoordRigid@2@@NCameraModes@@6B@` |
| 0x008734C0 | `??_7CBase_0056e0e0@@6B@` | 0x0056E0E0 | `??_7CBase@NCameraModes@@6B@` |
| 0x008734C0 | `??_7CStringAndCageBase@@6B@` | 0x0069DE30 | `??_7CStringAndCageBase@NCameraModes@@6B@` |

**0x0056E2F0 has a line in VT_ACCEPT.tsv.** At HEAD its object also held the table `??_7CIntelligentPointer@@6B@`, a name that HEAD binds to eleven addresses, so the table check cannot say which one was meant. A read the case (2026-12-25 14:11 UTC): "**I read it:** in HEAD's object only the scaffold NewCameraPointModeBase and the constructors that it draws in use ??_7CIntelligentPointer@@6B@. The deleting destructor uses the table of CCameraPointModeBase alone, in the object as in Fable.exe (0x0056E2F9). So the table belongs to no function of this row, and I accept that it goes." VTBETTER_0056e2f0.txt has this one STOP line and no other, and no table line of the row stays wrong.

**Renamed homes.** 34 functions take another name. For 32 of them it is the name in the PDBs. The other two, 0x0056CF20 and 0x00874CC0, are list destructors of STLport that no PDB name set lists; their element type is that of the class member in both PDBs. Before, namespace, access, parameter types or the kind of function were wrong or made up:

| Row | Name before | Name now |
|---|---|---|
| 0x0056CF20 | `?dtor_0056cf20@@YIXPAUTreeList@@@Z` | `??1?$_List_base@U?$pair@VC3DVector@@M@std@@V?$allocator@U?$pair@VC3DVector@@M@std@@@2@@std@@QAE@XZ` |
| 0x0056D6E0 | `?DestroyPairMembers_0056d6e0@Pair@@QAEXXZ` | `??1CPhysicsState@NCameraModes@@QAE@XZ` |
| 0x0056E1F0 | `?ScalarDeletingDestructor@CBase@@QAEPAXI@Z` | `??_GCBase@NCameraModes@@UAEPAXI@Z` |
| 0x005ED0E0 | `?IsFinished@CScriptModuleBase@@QAE_NXZ` | `?IsFinished@CScriptModuleBase@NCameraModes@@UBE_NXZ` |
| 0x005ED420 | `?CScriptModuleTavernGame_scalar_deleting_destructor@@YIPAXPAUCScriptModuleTavernGame@@HI@Z` | `??_GCScriptModuleTavernGame@NCameraModes@@UAEPAXI@Z` |
| 0x00637830 | `?ScalarDeletingDestructor@CMoveOnCylinder@@QAEPAXI@Z` | `??_GCMoveOnCylinder@NCameraModes@@UAEPAXI@Z` |
| 0x0069E060 | `?GetObservedThingCurrentMeshHeight@CScriptedControl@@QAEMXZ` | `?GetObservedThingCurrentMeshHeight@CScriptedControl@NCameraModes@@UBEMXZ` |
| 0x0069E6B0 | `??_GCStringAndCageBase@@UAEPAXI@Z` | `??_GCStringAndCage@NCameraModes@@UAEPAXI@Z` |
| 0x0069E700 | `?CScriptedControl_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCScriptedControl@NCameraModes@@UAEPAXI@Z` |
| 0x00718810 | `?CScriptModuleGoToLookAt_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCScriptModuleGoToLookAt@NCameraModes@@UAEPAXI@Z` |
| 0x007AB4B0 | `?CScriptModuleCameraOnAStick_scalar_deleting_destructor@@YIPAXPAUCScriptModuleCameraOnAStick@@HI@Z` | `??_GCScriptModuleCameraOnAStick@NCameraModes@@UAEPAXI@Z` |
| 0x00850670 | `??_GCPhysicsLeaf@@UAEPAXI@Z` | `??_G?$CPhysicsLeaf@VCPhysicsTargetModelGoTo@NCameraModes@@VCPhysicsForceModelGotoOutsideSimple@2@VCPhysicsCoordCartesian@2@@NCameraModes@@UAEPAXI@Z` |
| 0x00851E50 | `?CScriptModuleSelfTerminateBase_IsFinished@@YI_NPAUCScriptModuleSelfTerminateBase@@@Z` | `?IsFinished@CScriptModuleSelfTerminateBase@NCameraModes@@UBE_NXZ` |
| 0x00851ED0 | `?SetUpTransitionCamera@CScriptModuleTransitionBetweenPoints@@QAEXABVC3DVector@@000JM@Z` | `?SetUpTransitionCamera@CScriptModuleTransitionBetweenPoints@NCameraModes@@AAEXABVC3DVector@@000JM@Z` |
| 0x00853260 | `?IsFinished@CScriptModuleSpline@NCameraModes@@QBEEXZ` | `?IsFinished@CScriptModuleSpline@NCameraModes@@UBE_NXZ` |
| 0x00853580 | `?Update@CScriptModuleTransitionBetweenPoints@NCameraModes@@QAEXXZ` | `?Update@CScriptModuleTransitionBetweenPoints@NCameraModes@@UAEXXZ` |
| 0x008543B0 | `?vfunc_5@CClass_008543b0@@QAE_NPAPAX@Z` | `?GetModuleFOV@CScriptModuleSpline@NCameraModes@@UBE_NAAM@Z` |
| 0x00854450 | `?CScriptModuleTransitionBetweenPoints_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCScriptModuleTransitionBetweenPoints@NCameraModes@@UAEPAXI@Z` |
| 0x00854580 | `?CScriptModuleOpenGate_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCScriptModuleOpenGate@NCameraModes@@UAEPAXI@Z` |
| 0x008545B0 | `?CScriptModuleFullTransition_scalar_deleting_destructor@@YIPAXPAUCScriptModuleFullTransition@@HI@Z` | `??_GCScriptModuleFullTransition@NCameraModes@@UAEPAXI@Z` |
| 0x008545D0 | `?CScriptModuleSpline_scalar_deleting_destructor@@YIPAXPAUCScriptModuleSpline@@HI@Z` | `??_GCScriptModuleSpline@NCameraModes@@UAEPAXI@Z` |
| 0x0085CA40 | `??_GCPhysicsLeaf_0085ca40@@UAEPAXI@Z` | `??_G?$CPhysicsLeaf@VCPhysicsTargetModelGoTo@NCameraModes@@VCPhysicsForceModelRigid@2@VCPhysicsCoordRigid@2@@NCameraModes@@UAEPAXI@Z` |
| 0x00873490 | `?CZTargetNew_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCZTargetNew@NCameraModes@@UAEPAXI@Z` |
| 0x008734C0 | `??_GCStringAndCageBase@@UAEPAXI@Z` | `??_GCSACCombat@NCameraModes@@UAEPAXI@Z` |
| 0x00873B20 | `?CSimplePointBase_scalar_deleting_destructor@@YIPAXPAUCSimplePointBase@@HI@Z` | `??_GCSimplePointBase@NCameraModes@@UAEPAXI@Z` |
| 0x00873B40 | `?CFirstPerson_scalar_deleting_destructor@@YIPAXPAUCFirstPerson@@HI@Z` | `??_GCFirstPerson@NCameraModes@@UAEPAXI@Z` |
| 0x00874CC0 | `?dtor_00874cc0@@YIXPAUTreeList@@@Z` | `??1?$_List_base@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE@XZ` |
| 0x00874E70 | `?CPCMouseLook_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCPCMouseLook@NCameraModes@@UAEPAXI@Z` |
| 0x0087B640 | `?CProjectileWeapon_scalar_deleting_destructor@@YIPAXPAUCProjectileWeapon@@HI@Z` | `??_GCProjectileWeapon@NCameraModes@@UAEPAXI@Z` |
| 0x008AAE80 | `??0CScriptModuleDolly@NCameraModes@@QAE@ABVC3DVector@@0ABM@Z` | `??0CScriptModuleDolly@NCameraModes@@QAE@ABVC3DVector@@0AAM@Z` |
| 0x008AAED0 | `?CScriptModuleDolly_scalar_deleting_destructor@@YIPAXPAUCScriptModuleDolly@@HI@Z` | `??_GCScriptModuleDolly@NCameraModes@@UAEPAXI@Z` |
| 0x008AAEF0 | `??0CScriptModuleDollyThing@NCameraModes@@QAE@PAXABVC3DVector@@ABUSHandle_008aaef0@@@Z` | `??0CScriptModuleDollyThing@NCameraModes@@QAE@PAVCThing@@ABVC3DVector@@AAM@Z` |
| 0x008AAF30 | `?ScalarDeletingDestructor@CScriptModuleDollyThing@@QAEPAXI@Z` | `??_GCScriptModuleDollyThing@NCameraModes@@UAEPAXI@Z` |
| 0x008544C0 | `?CScriptModuleFOVZoomStayRelative_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCScriptModuleFOVZoomStayRelative@NCameraModes@@UAEPAXI@Z` |

- 0x0056D6E0 is not the destructor of a pair of CMusicManager, as HEAD says. It destroys two lists at +0x24 and +0x28, where Ego_r.pdb and FableWin.pdb have the members Attractors and IncidentalAttractors of NCameraModes::CPhysicsState. Both class records hold ~CPhysicsState, marked as written by the compiler, and ~CBase (0x0056E0E0) expands the body twice.
- 0x0056CF20 had three names at HEAD: dtor_0056cf20 at its home, Release_0056cf20 in 0x0056D6E0 and ~CAttractorList in 0x0056E0E0. Home and callers now have the one name of the destructor of list&lt;pair&lt;C3DVector, float&gt; &gt;.
- 0x008AAE80 and 0x008AAEF0: the third value is a `float&` in FableWin.pdb, HEAD had a const one, and 0x008AAEF0 takes a CThing* first, not a void*.
- 0x00851ED0 writes no table. It is here because three constructors of the kit call it: they use the PDB name now, with the namespace and private access, and the home must have the same name. Its parameters, and those of the three constructors, have the names that the two PDBs hold in the records of these four functions' parameters: start_look_at, end_look_at, start_pos, end_pos, world_frames, fov. The code of 0x00851ED0 agrees: it stores the first argument in LookAtPos (+0x6C) and the third in StartPos (+0x78).

**One line of the catalogue changes** (ORACLE_EDITS.tsv, rebuild/oracles/auto-re-candidates.tsv): the entry of 0x0085CA40 had the made-up name CPhysicsLeaf_0085ca40. The right one is NCameraModes::CPhysicsLeaf&lt;CPhysicsTargetModelGoTo, CPhysicsForceModelRigid, CPhysicsCoordRigid&gt;: the RTTI name of the class table 0x01276AEC, which this function writes, and the name of the deleting destructor in Ego_r.pdb and FableWin.pdb.

**Homes that go from strong to pick-any** (HOME_CHANGE.tsv; all six are on A's list): 0x007187C0, 0x008AAE80, 0x008AAEF0, 0x0056D6E0, 0x0084FCF0 and 0x0056E2D0. The first three are constructors written in the class: FableWin.pdb has them in the objects of their users, tc_scripted_control.obj and game_script_interface_actions.obj, while the other functions of these classes stand in cm_scripting_controls.obj, and the user has the constructor expanded (0x007165C7 in 0x00715A70, 0x00892C50 in 0x00892C20, 0x00892B8B in 0x00892B50). The fourth is the destructor that the compiler makes. 0x0084FCF0, the constructor of CPhysicsTargetModelGoTo with the two references, is written in the class: the leaf constructors of two source files have it expanded, 0x00850580 (cm_camera_point_base.obj in both PDBs) and 0x0085C950 (cm_move_on_cylinder.obj, where FableWin.pdb has 0x0084FCF0 too). Fable.exe's RTTI has CPhysicsTargetModelGoTo as a base of the classes of the tables 0x01275974 and 0x01276AEC, and the two constructors set the members at +4 and +8 themselves and call no base constructor. The table 0x01275918 is stored in 0x0084FCF0 only, since the store in the leaves is overwritten and dropped. 0x0056E2D0, the destructor of CCameraPointModeBase, is written in the class: FableWin.pdb has it in game_camera_manager.obj, but the class's functions Update, OnInit and OnDie in cm_camera_point_base.obj. Ego_r.pdb has no entry for it; there the class table, GetDefaultFOV and GetLookDirection come from tc_boast_ui.obj and the deleting destructor from game_camera_manager.obj. So two builds took the inline functions of the class from two users, and neither from cm_camera_point_base.obj. The deleting destructor 0x0056E2F0 has it expanded. 0x0056CF20 and 0x00874CC0 become pick-any too: they are destructors of the list template, which the compiler makes in every object that uses them.

**The constructor 0x0069DFE0 stays strong.** FableWin.pdb has CScriptedControl's constructor in game_camera_manager.obj, the object of its user CGameCameraManager::PreloadScriptedCamera (0x00699B00), and no expansion of it exists in Fable.exe. So it is declared in the class and written in the file of 0x00699B00; the rows 0x0069DFE0 and 0x0069E700 include that file and add no code.

**Local classes replaced by shared headers.** 0x00636E90 keeps CAInputProcess and CPlayerGui, and 0x00715A70 keeps CActionTalkBase, CCameraTag, CSubtitledMessage; 0x00851ED0 keeps CWorld, which only declares CWorld::GetFrame 0x0049D870 there. All other local classes go:

| Row | Local classes at HEAD that are gone |
|---|---|
| 0x0056CF20 | TreeList TreeNode |
| 0x0056D6E0 | Pair Part |
| 0x0056E0E0 | C2DVector CAttractorList CBase CCameraModeDef CDefPointer CPhysicsState CSubComponentVector SNonscalarPtrIteratorTag __false_type |
| 0x0056E1F0 | CBase |
| 0x0056E2D0 | CBase CCameraPointModeBase |
| 0x0056E2F0 | CBase CBaseIntelligentPointer CCameraPointModeBase CIntelligentPointer |
| 0x0056E3E0 | CCameraPointModeBase CSnapToPoint |
| 0x005ED070 | CIntelligentPointer_CThing CIntelligentPointer_CThingConst CRightHandedSet CScriptModuleBase |
| 0x005ED0E0 | CScriptModuleBase |
| 0x005ED120 | CRightHandedSet CScriptModuleBase |
| 0x005ED150 | CRightHandedSet CScriptModuleBase |
| 0x005ED190 | C3DVector CScriptModuleBase CScriptModuleGoToLookInDirection |
| 0x005ED210 | CRightHandedSet CScriptModuleBase CScriptModuleGoToLookInDirection |
| 0x005ED240 | CScriptModuleBase CScriptModuleGoToLookInDirection CScriptModuleTavernGame |
| 0x005ED3E0 | CRightHandedSet CScriptModuleBase CScriptModuleGoToLookInDirection |
| 0x005ED420 | CScriptModuleTavernGame |
| 0x00636E90 | CBase CCameraManagerSource CGameCameraManager CMoveOnCylinder CWorld |
| 0x00637830 | CMoveOnCylinder |
| 0x00699B00 | CBase CCamera CDisplayEngine CGameCameraManager CIEngine CInitBaseClass CMainGameComponent CRightHandedSet CScriptModuleBase CScriptedControl scoped_ptr |
| 0x0069DE00 | CBase CStringAndCageBase |
| 0x0069DE30 | CBase CStringAndCage CStringAndCageBase |
| 0x0069DF50 | CCameraPointModeBase CFixedDolly |
| 0x0069DFE0 | CBase CCamera CDefPointer CRightHandedSet CScriptedControl |
| 0x0069E060 | CScriptedControl |
| 0x0069E6B0 | CBase_0056e0e0 CStringAndCageBase |
| 0x0069E700 | CBase |
| 0x00715A70 | CScriptModuleBase CScriptModuleFullTransition CScriptModuleGoToLookAt |
| 0x007187C0 | CBaseIntelligentPointer CIntelligentPointer CScriptModuleBase CScriptModuleGoToLookAt |
| 0x00718810 | CScriptModuleBase CScriptModuleSelfTerminateBase |
| 0x007AB450 | CScriptModuleBase CScriptModuleCameraOnAStick |
| 0x007AB4B0 | CScriptModuleCameraOnAStick |
| 0x0084FC20 | CSubComponentBase |
| 0x00850580 | CBase CPhysicsCoordCartesian CPhysicsCoordModelBase CPhysicsForceModelBase CPhysicsForceModelGotoOutsideSimple CPhysicsLeaf CPhysicsState CSubComponentBase scoped_ptr |
| 0x00850670 | CPhysicsLeaf CSubComponentBase |
| 0x00851E50 | CScriptModuleSelfTerminateBase CWorld |
| 0x00851ED0 | CScriptModuleTransitionBetweenPoints |
| 0x00852490 | CScriptModuleBase CScriptModuleSelfTerminateBase CWorld |
| 0x008524C0 | CScriptModuleBase CScriptModuleTransitionBetweenPoints |
| 0x00852510 | CScriptModuleBase CScriptModuleTransitionBetweenPoints |
| 0x00852560 | CScriptModuleBase CScriptModuleFOVZoom CWorld |
| 0x008525F0 | CScriptModuleBase CScriptModuleFullTransition CWorld |
| 0x00852710 | CScriptModuleBase CScriptModuleSpline |
| 0x00852D10 | CIntelligentPointer_CThingConst CScriptModuleBase CScriptModuleGoToLookAt CTCGraphicAppearance |
| 0x00852D90 | CIntelligentPointer_CThingConst CScriptModuleBase CScriptModuleTransitionBetweenPoints CTCGraphicAppearance |
| 0x008530B0 | CIntelligentPointer_CThingConst CScriptModuleBase CScriptModuleOpenChest CScriptModuleSelfTerminateBase CWorld |
| 0x00853120 | CIntelligentPointer_CThingConst CScriptModuleBase CScriptModuleSelfTerminateBase CScriptModuleUseLamp CWorld |
| 0x00853190 | CIntelligentPointer_CThingConst CScriptModuleBase CScriptModuleOpenGate CScriptModuleSelfTerminateBase CWorld |
| 0x00853260 | CBaseIntelligentPointer CIntelligentPointer CRightHandedSet CScriptModuleBase CScriptModuleSpline CThing_Retail |
| 0x00853580 | CCameraState CScriptModuleTransitionBetweenPoints CTCGraphicAppearance CThing CWorld |
| 0x00854310 | CRightHandedSet CScriptModuleBase CScriptModuleSelfTerminateBase |
| 0x00854380 | CRightHandedSet CScriptModuleBase CScriptModuleFOVZoom |
| 0x008543B0 | CClass_008543b0 |
| 0x00854410 | CRightHandedSet CScriptModuleBase CScriptModuleSelfTerminateBase |
| 0x00854450 | CScriptModuleBase CScriptModuleSelfTerminateBase |
| 0x00854480 | CRightHandedSet CScriptModuleBase CScriptModuleFOVZoom |
| 0x008544C0 | CScriptModuleBase CScriptModuleFOVZoom |
| 0x00854500 | CScriptModuleBase CScriptModuleOpenChest CScriptModuleSelfTerminateBase |
| 0x00854540 | CScriptModuleBase CScriptModuleSelfTerminateBase CScriptModuleUseLamp |
| 0x00854580 | CScriptModuleBase CScriptModuleSelfTerminateBase |
| 0x008545B0 | CScriptModuleFullTransition |
| 0x008545D0 | CScriptModuleSpline |
| 0x0085C950 | CBase CPhysicsCoordModelBase CPhysicsCoordRigid CPhysicsForceModelBase CPhysicsForceModelRigid CPhysicsLeaf CPhysicsState CSubComponentBase scoped_ptr |
| 0x0085CA40 | CPhysicsLeaf_0085ca40 CSubComponentBase |
| 0x00873200 | CBase CZTargetNew CZTargetNewInit |
| 0x008733D0 | CBase CSACCombat CStringAndCageBase |
| 0x00873490 | CBase |
| 0x008734C0 | CBase_0056e0e0 CStringAndCageBase |
| 0x008738F0 | CBase CFirstPerson CFirstPersonInit |
| 0x00873A10 | CBase CSimplePointBase |
| 0x00873B20 | CSimplePointBase |
| 0x00873B40 | CFirstPerson |
| 0x00874CC0 | TreeList TreeNode |
| 0x00874E00 | C2DVector CBase CPCMouseLook CRandomPacketOfVariablesDefiningTheCameraState CRetailList SListNode |
| 0x00874E70 | CBase |
| 0x00879620 | C3DVectorVector CCameraModeBase CDefPointer CProjectileWeapon |
| 0x0087B640 | CProjectileWeapon |
| 0x0087B660 | CBase CProjectileWeapon _STLP_alloc_proxy _Vector_base __true_type __type_traits allocator vector |
| 0x00892B50 | CAIGameCameraBase CCPPointerInfo CCountedPointer CGameCameraManager CScriptModuleBase CScriptModuleDollyThing CScriptThing CWorld |
| 0x00892C20 | CAIGameCameraBase CCPPointerInfo CCountedPointer CGameCameraManager CScriptModuleBase CScriptModuleDolly CWorld |
| 0x008AAE80 | CScriptModuleBase CScriptModuleDolly |
| 0x008AAED0 | CScriptModuleDolly |
| 0x008AAEF0 | CScriptModuleBase CScriptModuleDollyThing SHandle_008aaef0 |
| 0x008AAF30 | CScriptModuleDollyThing |

**Headers.** 15 new ones: engine/NCameraModes_CCameraPointModeBase.h, engine/NCameraModes_CFixedDolly.h, engine/NCameraModes_CPhysicsCoordCartesian.h, engine/NCameraModes_CPhysicsForceModelGotoOutsideSimple.h, engine/NCameraModes_CPhysicsForceModelRigid.h, engine/NCameraModes_CSACCombat.h, engine/NCameraModes_CScriptModuleCameraOnAStick.h, engine/NCameraModes_CScriptModuleDolly.h, engine/NCameraModes_CScriptModuleDollyThing.h, engine/NCameraModes_CScriptModuleFullTransition.h, engine/NCameraModes_CScriptModuleGoToLookAt.h, engine/NCameraModes_CScriptModuleGoToLookInDirection.h, engine/NCameraModes_CScriptModuleTavernGame.h, engine/NCameraModes_CScriptModuleTransitionBetweenPoints.h, engine/NCameraModes_CSnapToPoint.h. 16 edited ones. Every edit stands behind a new switch that is off by default, so no other row changes:

| Switch | Headers | What it does |
|---|---|---|
| FABLE_RETAIL_NCAMERAMODES_CCAMERAPOINTMODEBASE_DTOR_INLINE | engine/NCameraModes_CCameraPointModeBase.h | the destructor with its body in the class, for the deleting destructor 0x0056E2F0 that has it expanded |
| FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR | engine/NCameraModes_CBase.h, engine/NCameraModes_CPhysicsCoordRigid.h, engine/NCameraModes_CPhysicsLeaf.h | the constructors of the leaf class and its parts |
| FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS | engine/NCameraModes_CScriptModuleBase.h, engine/NCameraModes_CScriptModuleOpenChest.h, engine/NCameraModes_CScriptModuleOpenGate.h, engine/NCameraModes_CScriptModuleUseLamp.h | the constructors of the script modules |
| FABLE_RETAIL_NCAMERAMODES_CSIMPLEPOINTBASE_CTOR_INLINE | engine/NCameraModes_CSimplePointBase.h | the constructor with its body in the class, for its own row 0x00873A10 |
| FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL | engine/NCameraModes_CFirstPerson.h, engine/NCameraModes_CMoveOnCylinder.h, engine/NCameraModes_CPCMouseLook.h, engine/NCameraModes_CProjectileWeapon.h, engine/NCameraModes_CScriptedControl.h, engine/NCameraModes_CSimplePointBase.h, engine/NCameraModes_CStringAndCage.h, engine/NCameraModes_CStringAndCageBase.h, engine/NCameraModes_CZTargetNew.h | the whole virtual list of the camera modes |

**Tests.** Two tests change. 0x0056E2D0 now gives empty bodies to the functions that the whole table names, or it could not be linked. The test of 0x00852E10 names three more functions of the table of CScriptModuleBase that must never be called, for the same reason. Both check the same as before. Every row's test was run with the new text and passes.

**Scaffold classes** (`local_models.py` has one REVIEW line, CReference). CReference in 0x0056E2F0 is there because the destructor it has to call is protected, and CSimplePoint in 0x00873A10 because CSimplePointBase is abstract. Both derive from the shared class, stand in the file's unnamed namespace, stand for no class of Fable.exe, carry the mark `// Fidelity: scaffolding, not retail` and are never called. CSimplePoint is `__declspec(novtable)`: without that, its constructor would write a class table that Fable.exe does not have.

**0x00852E10** (the constructor of CScriptModuleFOVZoomStayRelative) has one more switch of the shared header. Its object holds a copy of ~CScriptModuleFOVZoom that nothing uses; at HEAD the copy calls ~CScriptModuleBase, while the home 0x00854380 has it expanded. The home gets that name here, so the copy has to be the same, and with the switch it is. The row also stores the class table 0x01275A94, whose slot 0 is 0x008544C0, the deleting destructor of the class. That home was landed as a free function under the made-up name CScriptModuleFOVZoomStayRelative_CompositeScalarDeletingDestructor. It joins the kit as a thin row of 0x00852E10 and gets its own name; the compiler writes it with the table, with the same bytes as Fable.exe.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0056E0E0, 0x0056E2D0, 0x0056E2F0, 0x0056E3E0, 0x005ED070, 0x005ED120, 0x005ED150, 0x005ED190, 0x005ED210, 0x005ED240, 0x005ED3E0, 0x00636E90, 0x00699B00, 0x0069DE00, 0x0069DE30, 0x0069DF50, 0x0069DFE0, 0x0069E6B0, 0x00715A70, 0x007187C0, 0x007AB450, 0x0084FC20, 0x00850580, 0x00850670, 0x00852490, 0x008524C0, 0x00852510, 0x00852560, 0x008525F0, 0x00852710, 0x00852D10, 0x00852D90, 0x00852E10, 0x008530B0, 0x00853120, 0x00853190, 0x00854310, 0x00854380, 0x00854410, 0x00854480, 0x00854500, 0x00854540, 0x0085C950, 0x0085CA40, 0x00873200, 0x008733D0, 0x008734C0, 0x008738F0, 0x00873A10, 0x00874E00, 0x00879620, 0x0087B660, 0x00892B50, 0x00892C20, 0x008AAE80, 0x008AAEF0.
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00715A70: `??$GetAllThingsInRoughArea@VCThingCreatureBase@@V?$vector@PAVCThingCreatureBase@@V?$allocator@PAVCThingCreatureBase@@@std@@@std@@VCThingFilt` (home 0x007197C0, 725 bytes)

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0056E0E0: 0x0069E750, 0x0069E770, 0x00873B60; 0x01237F1C: 34 rows; 0x01238C6C: 43 rows.
- 0x00636E90 and 0x00715A70 keep the local classes named above, as at HEAD.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 90.
- Behaviour tests (`logs/kit_tests.log`): 90 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 89 rows pass, and the one line that A accepted stands in VT_ACCEPT.tsv.
- Call targets (step 4c): C_CAMTAB_1: 485 references, 0 BAD, 0 BAD VALUE, 3 stand-in, 1 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_CAMTAB_1: 90 rows read, 99 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 90 row objects, 0 clashes; 60 new self names, 106 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 5. The five lines are calls of the two list destructors 0x0056CF20 and 0x00874CC0 by the names this kit gives them; the compared head still has their old names.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_CAMTAB_1 renamed homes 58 call sites 49 groups to look at 6. The six: three call sites are 0x0069E750, 0x0069E770 and 0x00873B60, deleting destructors whose texts call ~CBase 0x0056E0E0 as CRotateAround_dtor, COrbitGame_dtor and Dtor of CLookAtFront, as before this kit; they hold no table and are name work for later (named in the list above). The other three groups are four call sites in small functions that have no row, so no text of ours names them: 0x0069DDF0 (stores the table 0x0125C37C and jumps to 0x0056E0E0: ~CStringAndCageBase) and 0x00873A90 (a jump to 0x0056E0E0), 0x0056D280 (a jump to 0x0056CF20) and 0x00874D70 (a jump to 0x00874CC0); the tool prints the row before each of them (0x0069DDE0, 0x00873A80, 0x0056D230, 0x00874D30), which itself has no such call.
- Comments corrected with the kit, no code changed by it (`objcmp.py`: all 86 objects have the same sections before and after): 19 rows whose text said that no shared header or no PDB layout exists, that the class is local, or named the class or function by an old stand-in.
- Local classes (`local_models.py`): 86 sources, 1 new models, OK.
- Access letters against the PDBs (`access.py`): 621 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 26 homes, 0x0056CF20, 0x0056D6E0, 0x0056E1F0, 0x0056E2D0, 0x005ED420, 0x00637830, 0x0069E700, 0x007187C0, 0x00718810, 0x007AB4B0, 0x0084FCF0, 0x00854450, 0x008544C0, 0x00854580, 0x008545B0, 0x008545D0, 0x00873490, 0x00873B20, 0x00873B40, 0x00874CC0, 0x00874E70, 0x0087B640, 0x008AAE80, 0x008AAED0, 0x008AAEF0, 0x008AAF30, go from strong to pick-any: 18 deleting destructors, 2 members of class templates (0x0056CF20, 0x00874CC0), 6 with the reason in HOME_CHANGE.tsv (0x0056D6E0, 0x0056E2D0, 0x007187C0, 0x0084FCF0, 0x008AAE80, 0x008AAEF0).
- Full gate, all steps, on this stage: GATES_PASS on 10890224b8 (`logs/land_check.log`).

## Landing

- Queue subject: land: the camera modes and the camera script modules have whole class tables
- Body: Most of the 86 rows wrote or used the tables of the camera classes with their own small copies of these classes, so that the tables were short. The classes now come from the shared headers, and all 39 tables have Fable.exe's length and functions. 34 functions get their right names. No function changes.
