# STATE NE4
2026-12-23 01:04 UTC: started. Base 7b8a205111. Reading; first task NUMBER_SYMBOL gate patch.
- Main, 2026-12-23: NE3_SAL_MIXER_1 (and 0x00C4C8B0) went to GEN6 with GEN_SDK_3; do not touch the GameCODA mixer rows; GEN6 says which rows of NE3.txt it takes.
  Order: number-symbol patch, NE3_PLAIN_ADDR_1 with 0x012240A0, AMBIENT_1, 0x00A68060 / 0x00A68250, EVENT_UPDATE_1, ITEM_TABLE_1 and 2.
- Number-symbol patch: DONE, number_symbol/number_symbol.patch, handed to main. 29 tests, 31 mutations caught, real row 0x00581995 accepted, step 7d run by hand on it.
- Found: FABLE_EXE has spaces in its path here; land_check 7d splits $LEQ at spaces, so --site would break. Fix: link own_leq/exe.
- Main read number_symbol.patch: good; the grade check in 7d is what was meant. It goes in after one whole gate run with it (after the census), together with B's lmap_goto patch.
- Class tables (0x00C1FEA0, 0x00C1FEF0): new acceptance, main asks the OWNER. May be prepared as its own small patch, NOT in use, no kits on it before main says so. Conditions: the symbol is a ??_7 the
  object defines; one address in reloc_bindings.tsv, equal to the number; every slot proven by vtgate2 with verdict OK for that table and address (no VT_ACCEPT line, no "vftable not found"); every byte
  outside the slots equals the exe's; the table ends where retail's ends; a failing test per condition.
- NE3_PLAIN_ADDR_1 goes on without these two rows. Claim CONFIRMED by main: 18 rows plus 0x00C1FEA0, 0x00C1FEF0 stand in p7_inflight/NE3.txt.
- Names: 0x0088FC40 / 0x0088FC50 are CGameScriptInterface slots 885 / 889, const map& getters (both PDBs, engine/CGameScriptInterface.h has the declarations).
- NE3_PLAIN_ADDR_1, 14 string getters: edits by PLAIN_ADDR_1/edit_getters.py, all 14 leafeq PASS (quick.sh); tests by tests.py.
- 0x00C1C220 = CAudioResources::Init (landed header libpk/CAudioResources.h). 0x012B3238 = LHA::CReverbParameters (Ego_r: 84 bytes, float[21]; the class table behind it starts at 0x012B328C).
  0x00C1C210 is the empty setter that gets it; second caller 0x00C12040 passes CSoundEventManager::ReverbParameters (+0x82C). Plan: CAudioResources::SetReverbParameters(const LHA::CReverbParameters&),
  descriptive; needs 0x00C1C210 and 0x00C12040 in the kit (claim to ask).
- Claim CONFIRMED: 0x00C1C210, 0x00C12040. Main: SetReverbParameters is fine as a descriptive name (descriptive line with basis); first check this = CAudioResources in both callers, no PDB name, list every
  caller. 0x00C12040 has two names (HeroWorksInBrothel@CV_BordelloScript is its self, 0x00C12880 calls Rebuild@CSoundEventManager): one name in this kit, both old spellings out of the tables;
  also out: Handle@CRequestHandler and Method@CClass_00c1c220 (0x00C1C210). Class-table question: with the owner, no answer yet.
- Data-only row 0x012240A0: prove by LEAFEQ line self -> self (identity HAND line for its constructor).
- NE3_PLAIN_ADDR_1: 17 rows edited, leafeq PASS, tests PASS: 14 getters, 0088fc40, 0088fc50, 012240a0. PLAIN_ADDR_1/edits.patch (worktree against 7b8a205111). Builder run as soon as the census is full;
  it LANDS only after the number-symbol patch has passed its whole gate run (main).
- Main: TWO kits. EVENT_UPDATE_1 = 00c1c220 00c1c210 00c12040 00c12000 00c12880 (all claimed, p7_inflight/NE3.txt). Before a descriptive name for 00c12040, 00c12000, 00c12880: search all three PDB
  name sets (CSoundEventManager methods and its Update path, by order and call pattern). Correct every old spelling in the tables in that same kit.
- EVENT_UPDATE_1 names: 10 PDB name lists searched, 0 hits for the libpk classes, so descriptive. Proposed to main: 00c12040 CSoundEventManager::UpdatePlaybacksAndReverb, 00c12000 CSoundEventManager::UpdatePlaybacks,
  00c25de0 CFader::IsTailOver, 00c25e00 CFader::FadeIn (landed self FreeBuffer(CBankFileAsyncData*) is wrong: one reference, the jump at 0x00C1208A). Claims for 00c25de0, 00c25e00 ASKED, not confirmed.
- CORRECTION: the "0 hits" search covered only extracted lists that omit namespace LHA. Main: the PDB type records hold about 35 LHA classes. Repeat ALL names on the type records before settling EVENT_UPDATE_1 names.
  Claims confirmed: 00c25de0 00c25e00. If nothing found, descriptive names approved; say in the lines that CFader is libpk's, not the PDB script class. FreeBuffer label leaves 00c25e00: look for the address that deserves it.
- Main: 00c62e60 00c4cab0 00c3df10 00c52980 00c1c230 go to GEN6: leave alone. Do NOT change libpk/CAudioResources.h without telling main first (00c1c230 and 00c1c700 are neighbours).
- FreeBuffer: 0x009D5410 has ?FreeBuffer@CBankFileAsyncData@@AAEXXZ already, so the label just leaves 00c25e00.
- PDB types: $S/pdb/debug tlc; llvm-pdbutil reads Ego_d only (Ego_r/FableWin: "too many directory blocks", use NR6/tools/tpi.py). Dump in $L/tpi/Ego_d.txt, reader keep/NE4/lha.py. libpk names (CSoundEventManager, CAudioResources, CSoundEventSet, CCodaPlayback, CSoundSystem): 0 raw hits in all three PDB files. 34 LHA classes.
- Name search repeated on the type records of all THREE PDBs (tpi.py for Ego_r, FableWin; lha.py for Ego_d): LHA::CEngine is a pure interface, 37 slots, equal in Ego_r and FableWin; non-virtual only ctor and operator=. No update member, no resources class. Descriptive names stand.
- Found: 0x00C11710 SetReverbTailWaitTimeMS calls 0x00C25E80, landed as CFader::SetMaxRate: +0x40 is the tail wait time (compared with silent time +0x3C in 0x00C25DE0). 0x00C25EA0 is the fade-out twin (self Update@CView_00c11860). Reported to main, not mine.
- Asked main: opt-in SetReverbParameters in CAudioResources.h (header unchanged until yes); 00c25e80/00c25ea0 wrong names, suggested a later kit. Census full near 04:00 UTC by its pace. Now: class-table patch in $L/ct (separate, not in use).
- Main: YES to the opt-in FABLE_RETAIL_CAUDIORESOURCES_SETREVERBPARAMETERS in libpk/CAudioResources.h as asked. GEN6 holds 00c1c230 and 00c1c700: both must compile UNCHANGED with the header; state that check in the README of EVENT_UPDATE_1.
- LATER KIT (names): 00c25e80 SetMaxRate -> tail wait time (also member m_maxRate), 00c25ea0 -> CFader::FadeOut, callers 00c11710 00c11860, ctor 00c26010. Exception (main): if a call of 00c11710 / 00c11860 leads to a name no landed object defines, it blocks the link -> into EVENT_UPDATE_1. Check and tell main.
- LINK CHECK done by compiling: 00c11710, 00c11780, 00c117f0 ask for CObservable::AddObserver* names no landed object defines -> BLOCK the link -> EVENT_UPDATE_1. Claims ASKED (not confirmed): 00c11710 00c11780 00c117f0 00c25e80 00c26010. 00c11860 -> 00c25ea0 links; later kit.
- NAMES CHANGED: UpdatePlaybacks is landed for 00c11f50. Now: 00c12040 CSoundEventManager::UpdateReverb, 00c12000 CSoundEventManager::UpdatePlaybackReverbLevels, 00c25e80 CFader::SetTailWaitTime.
- CLAIMS CONFIRMED for EVENT_UPDATE_1: 00c11710 00c11780 00c117f0 00c25e80 00c26010 (with 00c1c220 00c1c210 00c12040 00c12000 00c12880 00c25de0 00c25e00 = 12 rows). Names approved: UpdateReverb, UpdatePlaybackReverbLevels, SetTailWaitTime + member renamed.
  CFader.h changes: list all its users and show each compiles unchanged. CORRECTION: the lists DO hold these (LINK_BREAKING_OPEN.part2 group 4_unresolved_alias_fixes; probe/link_probe2/alias_table.part1.tsv); the trial build bridges them by address.
  Cure that group only where a kit touches the rows anyway; do not look for more before AMBIENT_1 and ITEM_TABLE_1/2. Class-table patch: $KEEP/number_symbol/ct_edit.py, tests running.
- Class-table patch READY, not in use: $KEEP/number_symbol/class_table.patch (on top of number_symbol.patch), 39 tests, ct_mutate.py 25 of 25 caught. Builder does not pass --class-table yet. Waits for the owner's ruling via main; no kits on it.
- EVENT_UPDATE_1: asked main for 00c27540 (CCodaPlayback::UpdateReverbLevel; only caller 00c12000). Later kit: CPhysicalPlayer = CCodaPlayback (00c271e0, 00c271f0). Edits by $KEEP/EVENT_UPDATE_1/edit.py.
- 00c27540 CONFIRMED mine, name CCodaPlayback::UpdateReverbLevel approved (comment: CPhysicalPlayer = CCodaPlayback, table 0x012B4034, later kit merges); its generated descriptive line goes. 00c271f0 is GEN6's: leave alone. EVENT_UPDATE_1 = 13 rows.
- EVENT_UPDATE_1: 13 rows edited, leafeq PASS for all 13 (quick.sh, HEAD tree copy in $L/eu/h). Tests NOT written yet. Header users check: users.py, log $L/eu/users.log.
- EVENT_UPDATE_1: tests written (edit_tests.py), 13 of 13 PASS, 14 of 14 mutants fail. edits.patch saved for both kits (separate files, no overlap). Running: users.py. Next: KIT.tsv, HAND.tsv, descriptive lines, README drafts for both; builder runs after the census.
- 14 getters: the variables are in an anonymous namespace, so getter object (?A0x66d3ab07) and definer object (?A0x57c05803) differ in hash: right for retail, a plain link still needs the trial bridge. SAY SO in the README. B_REVERB_2 (account B) checked: no overlap.
- OWNER (relayed by main): "Allow class table if you are pretty sure retail did it that way" = per row, with proof from the exe. To do: class_table.patch gets a required evidence column (exe address of the deleting destructor / chain), checked by machine, with tests; builder connected to vtgate2;
  tried on 00c1fea0 and 00c1fef0 as real destructors; hand over; ONE WHOLE GATE RUN of its own before a kit uses it. Rows: own kit, or EVENT_UPDATE_1 if they share a header.
- KIT inputs drafted for both kits in $KEEP/EVENT_UPDATE_1 and $KEEP/PLAIN_ADDR_1 (KIT tsv, HAND.tsv, NUMBER_SYMBOL.tsv, DESCRIPTIVE.tsv).
- ORDER (main): NE3_PLAIN_ADDR_1, EVENT_UPDATE_1, then class_table.patch. Patch: ONLY the form "a deleting destructor calls the row" (the two rows are the only ones in the tree with a table number); refuse the rest.
- 00c1fea0 / 00c1fef0: destructors of DERIVED classes with two base destructors inlined (012b3420: own ~ at 00c1ed80; 012b3444 = CItemTable, own ~ at 00c1edb0; deleting dtors 00c1feb0 / 00c1fed0 in tables 012b3494 / 012b34b8). They belong to ITEM_TABLE. Do not require table class = row class.
- users.py: .sxdata compared by symbol name now (index moves with path length); the first run's two DIFFERS were this.
- CItem.h: CItem = 012b3420, CItemTable = 012b3444; 00c1feb0 = slot 8 of CHashedItem 012b3474, 00c1fed0 = slot 8 of CKeyedItem 012b3498, so 00c1fea0 = ~CHashedItem, 00c1fef0 = ~CKeyedItem.
- README (both kits): NAME EVERY flagged header user resolved by hand, with the reason. So far for EVENT_UPDATE_1 (all: .sxdata holds the handler's place in the symbol table, which moves with the path length of the HEAD copy; same handler name on both sides): 00c0af90 00c0b060 00c08b80 00c091a0 00c1c620 00c1c460; full list = DIFFERS lines of $L/eu/users.log.
- NE3_PLAIN_ADDR_1 may be BUILT now; lands after LK2's answer (bridge covers the 14 strings) and the gate run of number_symbol.patch. Census full about 02:10 UTC says main. Class-table edits: ct_edit.py then ct_edit2.py.
