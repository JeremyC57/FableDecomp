# Check of C_NTEXT_8: faults

## 00658e09 (must_fix True)
The local struct CVillageTaskCarryCrateCalls gives wrong names and is not needed, and the comment above it is false. The comment (new in this kit) says 'engine/CVillageTaskCarryCrate.h names neither' of the two members read. The header names both: +0x18 is 'bool Pickup' (static assert offsetof == 0x18, read by IsPickup()), not 'Taken ... already accepted by a villager'. Slot 4 is IsTaskAvailable(), not 'IsPutDownTask'. The head comments ('an untaken put-down task', 'nobody has taken yet') carry the same mistake.
Evidence: in/C_NTEXT_8/src/00658e09.cpp, comment and struct after the includes. engine/CVillageTaskCarryCrate.h lines 13-46 and 50-63. Landed row 00658586 states IsTaskAvailable = slot 4 (+0x10) and AssignCreatureToTask = slot 8 (+0x20). Trial: struct and reinterpret_cast removed, switches FABLE_RETAIL_CVILLAGETASKCARRYCRATE and FABLE_RETAIL_WAREHOUSE_MOVE_CRATES_PASS29 set, condition '!task->IsPickup() && task->IsTaskAvailable()': own function EQUAL to the kit's object (chk_nt8/var2.py, chk_nt8/v/00658e09_0.cpp). Fable.exe 0x00658E09: cmp byte [ecx+18h],0 ; call [eax+10h].

## 00658561 (must_fix True)
The local struct CVillageTaskVirtuals with a reinterpret_cast uses the made-up names IsAvailable and SetAcceptedBy. The PDB names of these slots are in the shared header: IsTaskAvailable() const (slot 4) and AssignCreatureToTask(const CThing&) (slot 8). The class stands neither in hdrtry.log nor in the README table.
Evidence: in/C_NTEXT_8/src/00658561.cpp, struct after the includes. engine/CVillageTaskPickCrops.h lines 20-41, engine/CVillageTaskBase.h. Landed sibling 00658586 calls both by these names. My three quick trials with the shared header did not compile: C2440 CBaseObject* to CThingObject* twice, C2039 once without the CROP switch. So an equal object with the header is NOT shown. At the least the two names must be the real ones and the class must be listed with its reason.

## 00557940 (must_fix True)
A bare number is cast to an enum: 'Definition.ControllerType != (EControllerType)2'. The enumerator exists: CONTROLLER_KEYBOARD.
Evidence: in/C_NTEXT_8/src/00557940.cpp, first if. engine/CActionInputControl.h lines 18, 33 and 41: enum EControllerType { CONTROLLER_NONE, CONTROLLER_XBOX_PAD, CONTROLLER_KEYBOARD, CONTROLLER_MOUSE }. Trial with '#define FABLE_RETAIL_CONTROL_SCHEME_PASS32', engine/CActionInputControl.h and CONTROLLER_KEYBOARD: own function EQUAL (chk_nt8/var.py). Without that switch the enumerator is undeclared.

## 005edeeb (must_fix True)
A bare number is cast to an enum: 'return (EHeroExperienceStatCategory)2;'. The enumerator is HERO_STAT_WILL, and the enum header is already included through engine/CTCInventoryAbilities.h line 41.
Evidence: in/C_NTEXT_8/src/005edeeb.cpp, last return. engine/EHeroExperienceStatCategory.h line 3: HERO_STAT_WILL=2. Trial with 'return HERO_STAT_WILL;' and nothing else changed: own function EQUAL, the copies the same.

## 00593e10 00594706 00594946 (must_fix True)
The local CDefPointer, std::pair and CContextSensitivePriorityCompare stay, with the README reasons 'the header stops without its switch for def classes; not tried with it' and 'the header needs std before it'. Neither is a real try. The kit itself uses these headers with that switch in the sister rows 005949a5 and 00594c77.
Evidence: t8/loc.md.txt rows 0x00593E10, 0x00594706, 0x00594946; t8/hdrtry.log lines 68-69 and following (only 'plain' tried). Trial with the four lines of 00594c77.cpp (FABLE_RETAIL_DEF_CLASS_BASE, stlport/fable_containers.h, engine/CDefPointer.h, engine/CContextSensitivePriorityCompare.h): own function EQUAL in all three rows. In 00593e10 and 00594706 every new copy equals the one in the kit's object of 00594c77. In 00594946 four more copies appear (operator= of CDefPointer and of pair, two iterator tag constructors); I did not compare those with their homes.

## 00581a14 (must_fix True)
The local CTCInventory and CTCInventoryBase stay although the shared header works. The README reason 'CTCInventory of the header has no SetQuickAccessAssign' is false.
Evidence: engine/CTCInventory.h line 111: void SetQuickAccessAssign(bool p0); line 214: bool EnableQuickAccessAssign. Trial with the include block of the kit's own row 00581d2a in place of both local classes: own function EQUAL, no other function in the object. NInventory::CTCInventoryBase of this row stands neither in hdrtry.log nor in the table.

## 005bc501 (must_fix True)
The local NInventory::CTCInventoryBase stays with the README reason 'the header needs CPersistContext before it'. The kit's own row 005bc58c includes the same header with a working set of switches.
Evidence: engine/NInventory_CTCInventoryBase.h line 383 (bool GetCanItemBeQuickAssigned();) and line 737 (bool CanItemBeQuickAssigned). Trial with the include block of 005bc58c.cpp in place of the local class: own function EQUAL, no other function in the object.

## README table of local classes (t8/loc.md.txt) (must_fix True)
Many of the reasons are false statements. 'X of the header has no Y' is written where the header does declare Y, only under a switch or outside the namespace; the script reports the compiler error of an include without the right switch as if the member were missing. Four entries even say 'not tried with it' for CDefPointer / CTCLightningOrb, one more for CEventTriggered. README section 3 nevertheless says that one try with the shared header did not give the same object.
Evidence: Search of the headers for every C2039 line of t8/hdrtry.log (chk_nt8/noh.py). Examples: 00438230 CPlayerGui 'has no ClearGui' - CPlayerGui.h line 541 void ClearGui(); 00439ab0 CPlayerGui 'has no GetButtonAlpha' - line 375; 00439ab0 CPlayer 'has no GetPPlayerCharacterThing' - CPlayer.h line 302; 00932990 and 00933310 CPlayer 'has no GetPControlledCreature' - CPlayer.h line 234; 00439ab0 CTCInventory 'has no GetContextSensitiveFadeAlpha', which row 00581d2a of this kit defines through that header; 005b6881 ConstructTitleString, 005d92d0 GetEngineGraphic, 005ec5c0 ClearBox, 0064401c IsScreenFullyFadedOut and IsDisplayingMiniMapOnRegionLoad, 0083c690 ContainsPoint, 00932990 IsHeroCriminal are declared too. 00438230 CSubtitleRenderer: the log has a second result 'switches: same length, other bytes or names', the table says 'has no Clear'. The six rows proven above show that the tries decide nothing.

## README section 3, local classes (must_fix True)
Wrong count and missing classes. The text says '114 stay, in 44 rows'; its own table holds 112 classes in 43 rows. Local classes with a shared header that stand neither in the table nor in hdrtry.log: 0058301a (CAction, CObserver, CComponent, CEditBox, CTCInventory), 004940ac (C2DVector, CSubtitleRenderer), 0049ffd0 (CThingFilter_In2DRange), 00581a14 (CTCInventoryBase).
Evidence: lanes/CD2/readme_ntext8.md section 3 against t8/loc.md.txt, counted by script: 112 classes, 43 rows. The preparer's own answer says 112 in 43. Missing classes: every class definition of in/C_NTEXT_8/src compared with rebuild/include/engine and hdrtry.log. 0058301a, 0049ffd0 and 004940ac carry other kits' texts; then the README has to say that they were not tried.

## 004d76b8 (must_fix True)
Two comments are false after the edit. Line 2 still names the function CCountedPointer<CUnprovenPointee_004d76b8>::~CCountedPointer(). A later line still says 'T unresolved: no typed caller with PDB evidence names the pointee, so a stand-in pointee class carries it'. The kit now gives T = NBBBMaths::CLinearSpline.
Evidence: in/C_NTEXT_8/src/004d76b8.cpp line 2 and line 10 against line 3 (Leaf ??1?$CCountedPointer@VCLinearSpline@NBBBMaths@@@@QAE@XZ) and lines 13-14.

## 0057fed6 (must_fix True)
The head comment is broken and untrue. Line 3 ends in the middle of a sentence ('the STLport name is'), because the lines after it were cut. Line 4 says 'Form: as row 0x005D8446 ..., shared headers', but the file includes only <stddef.h> and defines allocator, pair, less, _Select1st, _Rb_tree_node and _Rb_tree itself.
Evidence: in/C_NTEXT_8/src/0057fed6.cpp lines 3-6 and the namespace std block after them.

## 005f9e36 (must_fix True)
The parameter type contradicts the row's own comment, and a cast was added to make it fit. Line 1 says CVectorMap<long, EHeroAbility>::Add(const long& key, const EHeroAbility& value). The code declares 'const long& value' and writes '(EHeroAbility)value'. With the right parameter type the cast goes and the bytes stay.
Evidence: in/C_NTEXT_8/src/005f9e36.cpp lines 1, 21, 24, 26. Trial with 'const EHeroAbility& value' and no cast: the 42 bytes and the relocation place are identical (chk_nt8/cp.py prints both). The symbol becomes ?Add@CVectorMap_005f9e36@@QAEXABJABW4EHeroAbility@@@Z, so Leaf and the tables follow.

## 0064401c (must_fix True)
The kit renames the callee to IsPerformingRegionLoad but leaves '// 0x0048DB13 (label unverified)' on the same line, and the head comment still calls 0x0048DB13 'a bool query on the world; the manifest label CPersistContext::IsBinary is propagated'. The name is proven and landed.
Evidence: in/C_NTEXT_8/src/0064401c.cpp line 61 and line 10. engine/CWorld.h lines 249-256: ?IsPerformingRegionLoad@CWorld@@QBE_NXZ at 0x0048DB13, landed.

## 00581d2a (must_fix False)
CFadeTimes is a new local class that exists only to steer the compiler; the shared vector member is reinterpret_cast to it. The rules forbid classes invented for that. HEAD had the same trick under the name CRetailVector, so it is carried over and not new in kind, and the README names it. Main has to decide whether it may stay.
Evidence: in/C_NTEXT_8/src/00581d2a.cpp: struct CFadeTimes and 'reinterpret_cast<const CFadeTimes&>(ContextSensitiveFadeTimes)', with the comment that the plain spelling makes VC7.1 take other registers (four spellings, 33 to 37 bytes against 36). I did not look for another spelling.

## 00548570 00548630 00548650 005486b0 005486d0 and CUserProfileManager.h (must_fix True)
The coordinator's conditions for the header are not met yet. (a) The five getters stand in one PDB only; neither the header comment, the row comments nor the README says so. (b) The new layout ends at +0x128 without the pad to 0x140 that the other layouts of the file have.
Evidence: swarm/yes/C_NTEXT_8.txt, coordinator lines 01:02 and 01:04. Search of the three PDB name sets: the five names are only in fablewin_pdb_names.tsv, GetEffectsDetail also in Ego_r. 'one PDB' occurs nowhere in readme_ntext8.md; the five sources name no PDB. swarm/hdr/C_NTEXT_8/CUserProfileManager.h.diff ends with 'float EffectsDetailNewProfile; // +0x124'. On main's question: the existing switches that lay out members (PCMOUSELOOK, CYLINDER_INPUT, TUTORIALSYSTEMENABLED) hold only pads at the offsets of the six getters, so none of these three carries them as it stands.

## 004936ec, README (must_fix True)
The README text on this row is out of date: 'home_change.py has no entry for it, account A has to decide'. The MAY entry is granted, and the coordinator wants the README to give the one call, in std::__copy of this class at 0x00493A5A. The README names only vector::erase 0x004940AC.
Evidence: swarm/yes/C_NTEXT_8.txt line 01:04; lanes/CD2/readme_ntext8.md, section 'On top'. t8/chkall.log shows the used copy called by ??$__copy@PAVCEmbeddedHighlight@CSubtitleRenderer@@....

## Checked
Read: the diff of all 115 sources against t8/head (4,002 lines; long lines cut at 180 to 260 characters). t8/head is identical to 09f1451f84 for all 115 rows. Also the six header diffs, README text, table, state file, yes file, and the kit's logs by their summary lines.

Fable.exe: I ran copiesonly.py --retail myself on the 115 objects found: 115 EQUAL, none DIFFERS or NAME_UNKNOWN (chk_nt8/retail.tsv). Kit sources equal the lane sources; no object is older than its source. Nine functions read by hand in the disassembly: 00434ad0 00449b40 004936ec 0051d2d0 00557940 005949a5 005edeeb 00658561 00658e09.

Names: every Leaf line looked up in the three PDB name sets. The new template names in no PDB have DESCRIPTIVE lines. No wrong function name found; the wrong names are the local members in 00658e09 and 00658561.

Tests: 10 rows run in my own folder. 9 PASS on the row's object. 005f9e36 does not link, as expected: it is a model test and is listed in MODEL_TESTS.tsv. I read six test sources, not all 83, and did not repeat the error controls; the 19 misses in the README fit the logs as far as I read them.

Compile trials (scripts and sources in chk_nt8): equal own function with the shared header or real enumerator in 00557940 005edeeb 00593e10 00594706 00594946 00581a14 005bc501 00658e09. The static_cast in 00933310 is needed. 00658561 did not compile with the header. For the replaced classes I compared the copies in the object only for 00593e10, 00594706 and 00594946.

Not run: 6b, the class table check, header readers, hdr_gate, build, pre-check, home_change.py. For the first three I read only the logs: 6b PASS with 0 clashes, VT6 PASS, readers 3,613 with only 004fb310 different. In chkall.log the last step, pdbname, ended in a traceback, as the preparer says. The four new unused copies are named in the README.

Base: lanes/HEAD4 now holds 64e5c4cee3, the kit stands on 09f1451f84. 282 files under rebuild/src/compiled and rebuild/include differ between them; I saw only the first 40 names, none a row of this kit. The rest must be compared when the lane moves.
