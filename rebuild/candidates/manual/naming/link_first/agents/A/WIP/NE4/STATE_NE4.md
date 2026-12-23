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
