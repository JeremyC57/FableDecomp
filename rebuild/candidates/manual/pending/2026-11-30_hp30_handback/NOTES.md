# HP30 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP30 (A below). Lock owner HP30.
Tools: HP29's tools/ copied (agentHP29 -> agentHP30, HP30_TOKEN_, W501_OWNER=HP30) + hl_screen.py / hl_final.py (item 1), job_i2p.sh /
job_i2g.sh / job_trk30.sh (item 2).

## HEAD
The brief said fe6059dcc9. At orientation the ref read 90e484cbf4. Later moves:
- ad0345b2c6: NF523 landed. The item 1 screen ran on it (started 08:55).
- b9c6fda60f, then 5f2ef71edc: HP29 landed.
- 0b668bb5c9, then 52361dc093 at the end (the last tracker run, base30c / u30c, ran there; REPO_STABLE).

I read HEAD from .git/HEAD and the ref file only, and ran no git. Item 2's compiles ran on ad0345b2c6 / b9c6fda60f. At 0b668bb5c9:
- 12 of 12 orig files equal the repo;
- NPlayerGui_CCrimeStatBar.h equals the HEADERS base;
- the four table lines TABLE_CHANGES names are present;
- apply_table --dry was rerun: misses 0;
- the tracker was rerun on that tree (base30b v u30b).

## Item 1: header_lane pairs with generated_header n (240). HEADER_LANE_SCREEN.tsv, evidence/i1/SCREEN_COUNTS.txt
- **Method:** a clang MS-ABI object, not text (tools/hl_screen.py).
  - For each (header, config), one TU defines the config's macros, includes the header, then makes a qualified non-virtual reference:
    `p->T::~T()` for ??_E / ??_G, `p->T::M(args)` for a member.
  - Flags: --target=i686-pc-windows-msvc, -fms-compatibility, `-Xclang -fno-access-control`, so access stays in the mangling.
  - llvm-nm reads the result:
    - deleting dtor: reproduced iff `??1<scope>@@<acc>@XZ` maps to the slot's `??_E<scope>@@<acc>PAXI@Z` (virtual, access and convention all
      checked);
    - member: the exact slot symbol must be present.
  - Configs, in order:
    - none;
    - each macro the header tests, alone;
    - the header's macros together;
    - each closure macro, alone;
    - each landed includer's #define set together with its preceding #includes.
  - Every config is closed over `#error` prerequisites, with an STLport prelude fallback. A hit is minimised greedily.
  - 14,242 compiles.
  - Controls reproduced known answers:
    - HP29's 15 CIntelligentPointer pairs = yes (implicit virtual dtor);
    - HP28's CFrontEndDef GetSizeofClass = opt-in _HP28_DECLS;
    - HP29's CObjectFamilyDef GetSizeofClass = opt-in _HP29_DECLS, once landed.
- **Counts (240):**
  - yes: 56
    - 15 are HP29's CIntelligentPointer unit, now landed;
    - so 41 are new, all deleting dtors.
  - opt-in: 161. By macro kind:
    - own: 10;
    - base+own: 51;
    - base only: 100, mostly FABLE_RETAIL_CTCBASE (23) and FABLE_RETAIL_DEF_CLASS_BASE (21): the implicit virtual dtor comes through the
      base's retail branch.
    - 3 opt-in lines are HP28 / HP29 GetSizeofClass / Transfer, already landed.
  - no: 12, plus 1 `no@screen` (CThingBaseDef GetSizeofClass: HP29's _HP29_DECLS landed after the screen read it).
  - inconclusive: 9. The class is never visible in a compiled config, either behind an unset PASS macro or because its implicit dtor needs
    member types the header leaves incomplete:
    - CAIStateGroup_VillageTaskSecuritySweep (PASS24);
    - COpinionReactionManagerDef (OPINION_STRENGTH_PASS26);
    - CTCCreatureTintEffect / CTCDRumble / NEntityEvents_CEventKilledCreature (PASS31; no landed row defines it);
    - NCameraModes_CSimplePointBase (LOOKATFRONT_PASS27);
    - CFactionDef (vector<CCharString> needs CCharString complete);
    - CGraphicBankManager (CGraphicDataBankInfo incomplete);
    - CMaterialDef (CBlendedParticleEffectSet incomplete).
  - nocompile: 1. CTCFlourishTarget: CCombatActionBase.h `CMeshDataBank` unknown plus a typedef redefinition in every config. Hand-read
    needed.
- **The 12 real "no" lines:**
  - C3DSkeletalMorph ??_E;
  - CCRCSymbolMap ??_E;
  - CCameraManagerDef ??_E: the dtor is non-virtual `??1CCameraManagerDef@@QAE@XZ`;
  - CCameraManagerDef Copy;
  - CCombatAction_WillForcePushInto IsToFaceTarget;
  - CCreatureAction_TrollGroundPound PerformAction;
  - CEnginePrimitiveSimulationInfo ??_E: non-virtual QAE dtor;
  - CMap DrawGetHeightMapSizeX / Y;
  - CSoundThemeDef Copy;
  - CUserProfileManager OnPostDeviceReset;
  - the false CThingPhysicalSwitchDef Transfer pair (below).

  These are item 4's input, in pair-count order: CCameraManagerDef (2) and CMap (2) first.
- **0x0045951B (HP29 hold): FALSE PAIR.** Full evidence in evidence/i1/0045951B_SLOT_ORDER.md.
  - Retail vftable 0x0123339C slot 0 = 0x0045951B, the deleting dtor (FableWin `??_GCThingPhysicalSwitchDef@@UAEPAXI@Z`, Ego_d `??_E`).
  - Transfer is slot 18 = 0x00454FC3.
  - The witness 0x00454F7C's row-local model has Transfer as its only virtual, so the emitted ??_7 slot 0 = Transfer.
  - Do not respell 0x0045951B to Transfer. The fix is 0x00454F7C onto engine/CThingPhysicalSwitchDef.h (R520-2). No table line names the
    false pair.
- **The other 11 non-dtor pairs:** each pair's slot index equals the retail slot index (rtti-vtables-full), and each self is a stand-in of the
  same member. No other slot-order artefact.

## Item 2: stat-bar binders and copies. GATED: UNITS/hp30_binders_unit (5 rows), UNITS/hp30_playergui_unit (0x0043B570), HEADERS.diff
- **Binders (rows/b, no header edit; NF523's landed opt-ins):**
  - 0x00443190 `??1CStatBar@NPlayerGui@@QAE@XZ`;
  - 0x004431F0 `??1CMultiStatBar..`;
  - 0x00443220 `??1CAutoPickupBar..`;
  - 0x00443C50 `??_GCMultiStatBar..QAEPAXI@Z`;
  - 0x00443CA0 `??_GCAutoPickupBar..`.

  Each is the header class plus an anonymous-namespace emission harness; the list-base dtors are declared only (RHP26-3). Names are in
  Ego_r and/or FableWin, character for character.
- **0x0043B570:**
  - the four row-local stat-bar pads are replaced by engine/NPlayerGui_C{CrimeStat,MultiStat,AutoPickup}Bar.h;
  - macros: CSTATBAR_CHANGE_TEXT_PASS23, CSTATBAR_IMPLICIT_DTOR, CMULTISTATBAR_PASS23 / _IMPLICIT_DTOR, and the NEW
    CCRIMESTATBAR_IMPLICIT_DTOR;
  - two declaration-only `_List_base<..>::~_List_base()` specializations (0x0043FD40 / 0x0043FD80).
- **Header:** engine/NPlayerGui_CCrimeStatBar.h `FABLE_RETAIL_NPLAYERGUI_CCRIMESTATBAR_IMPLICIT_DTOR`.
  - The default branch is HEAD's line unchanged; the #else branch has the ctor only.
  - pin_asserts pinned the size assert AT(18); that is the only `-` line. The diff has 8 `+` lines.
  - Ruling needed: HP30-1.
- **Gates:**
  - **grade_src:** RELOCATION_MATCH 38 / 46 / 46 / 67 / 67 and 3661, each side; **leaf raw-equal HEAD v new** (built sha1 equal, all 6).
  - **pk_all --leaf (addrs_i2.tsv):**
    - binders: 0 NEQ;
    - 0x0043B570 HEAD: 4 NEQ (the DeleteData copies, 8 B);
    - 0x0043B570 new: 0 NEQ, the four DeleteData EQ at 52 / 52 / 60 / 60, and 8 gained stat-bar copies EQ:
      - ??1CStatBar 0x00443190, ??1CCrimeStatBar 0x004431C0, ??1CMultiStatBar 0x004431F0, ??1CAutoPickupBar 0x00443220;
      - ??_GCStatBar 0x00443BD0, ??_GCCrimeStatBar 0x00443C10, ??_GCMultiStatBar 0x00443C50, ??_GCAutoPickupBar 0x00443CA0.

      This confirms NF523's FableWin-order names for the three siblings.
    - Every other copy is unchanged (evidence/i2/pkdiff_0043b570.txt: only stat-bar lines differ).
  - **Strict vland:**
    - binders PASS both sides; WARN 0/1/1/1/1 -> 0/0/1/1/1 (the new WARN is STANDIN_LEAF from the catalog label; CATALOG.tsv is expected to clear it (not run));
    - 0x0043B570 HEADER_POLICY both sides, WARN 17 -> 13: not worse.
  - **objcmp (full files read):** 0x0043B570 leaf raw-equal; BODY_DIFF only the four DeleteData (8 -> 52 / 52 / 60 / 60); DEF changes only the
    gained pick-any stat-bar / list COMDATs; UND gained by the new copies: ~_List_base<CAutoPickup> (0x0043FD80), ~_List_base<CStatUpdate>
    (0x0043FD40), ??1CStatBase (0x00442280), clear<CChangeText> (0x004407B0), plus the GUI_FONT_NAME ?A0x hash. **Absolute callee check:** each
    gained UND spelling equals its target's rec self (base30b). Binders: each drops its stand-in UNDs for exactly those PDB spellings.
  - **Gained-symbol census (RHP8-6, second clause):** every DEF the six new objects gain (stat-bar ??1 / ??_G, CChangeText / CStatUpdate /
    CAutoPickup list + allocator COMDATs, the harnesses) against base30b's rec names and self_leaf: 0 hits (evidence/i2/gained_census.txt),
    so no landed row defines one; no extra link needed.
  - **equiv (closure of NPlayerGui_CCrimeStatBar.h):** 3 rows (0x00439070, 0x0064619F, plus 0x0043B570).
    - real: 0 differ;
    - token: 2 of 3 flag. 0x0043B570 does not flag because its HEAD source does not include the header: it reaches it only through the new
      source.
  - **Slots / ??_7:** witness501s slots_obj HEAD v new are identical for all 6 objects; 0x0043B570's ??_7 slot pairs are unchanged. A
    RHP10-7 plant was not run, because no ??_7 changed.
  - **Definer link (stated first, evidence/i2/EXPECT_link.txt):**
    - set = siblings 0x004431C0 / 0x00443BD0 / 0x00443C10 + DeleteData rows + HEAD v new of the 6;
    - duplicates 2 -> 1: `?DestroyRecordWithEntryList` (0x00443190 v 0x004431C0) gone; the HEAD-debt `?DefineStatBarDestructor` stays;
    - added 0;
    - control (+ a byte copy of the new 0x00443190): exactly 1 added, the harness `?EmitCStatBarDestructor@?A0x7640de06@..`, as stated.
  - **Table:**
    - re-derived from the new grade pairs (evidence/i2/table_derive.txt); every new pair is present; GUI_FONT_NAME differs only by its
      ?A0x hash, which derive merges;
    - HAND_TABLE_CHANGES (binders): 1 rewitness, `?clear@?$_List_base@UCListEntry@@@std@@QAEXXZ` 0x004407B0 -> witness 0x004431C0 (R522-6/8,
      witnessed outside the run: the sibling's HEAD object still emits it as UND; its target is inferred from retail byte identity
      0x004431C0 = 0x00443190 plus the UND, not graded);
    - TABLE_CHANGES (binders):
    - 3 deletes: `?clear@CStringRecordList`, `??1CPodList@N_0043fd80`, `??1CPodListB`. Census: only the rows' own sources and their
      self-contained tests carry them;
    - apply_table --dry at 66049a7e76: TABLE_CHANGES {'delete': 3}, HAND {'rewitness': 1}, misses 0, multi 21 = 21;
    - 0x0043B570: no change.
  - **Hash-keyed lists:** rebuild/oracles/datum_witnesses.tsv / einit_anchors.tsv / einit_thunks.tsv exist; grep -ic of the 6 addresses = 0 each.
  - **Tracker:** expectation in evidence/i2/EXPECT_trk.txt, stated first; base30b v u30b on the same tree (REPO_STABLE b6e9a66); catalog
    lines first.
    - 0x00443190 / 0x00443220 standin -> agree_pdb;
    - 0x004431F0 agree_unverified -> agree_pdb;
    - 0x00443C50 / 0x00443CA0 agree_std -> agree_pdb;
    - 0x0043FD80 SPLIT_CLOSED (3 -> 1, agree_std);
    - 0x004407B0 SPLIT_NARROWED 4 -> 3 with the HAND rewitness modelled as a table add (trkdiff4, base30c v u30c at 52361dc093;
      4 -> 2 without it, trkdiff3);
    - 0x004431C0 standin -> agree_unverified. Its stand-in self is no longer shared with 0x00443190: a narrowing, not stated;
    - 0x013B8788: spelling hash only;
    - **0 NEW_SPLIT; agree_pdb 32,040 -> 32,045** (both runs).
    - The first run (trkdiff.tsv) wrongly closed 0x0043CB60 / 0x00444F20, because the spec carried leaf pairs only. That was fixed by adding
      0x0043B570's unchanged ??_E slot pairs (spec_all2.json). trkdiff2 mixed in a HEAD move; trkdiff3 is the valid one.
  - **T3:**
    - nf432 line 3552 names 0x0043B570 in column 4 only (T3_PULL.tsv);
    - no T3 line names a binder;
    - T1 lines 563 / 765 / 1328 / 1866 do not name any of the 6.
  - **Catalog:** CATALOG.tsv relabels the 5 binders (name + module).
  - **Landing shape:**
    - the binders land as their own rows; their HEAD tests are left (HP30-2);
    - 0x0043B570 lands with HEADERS.diff;
    - 0x004431C0 / 0x00443BD0 / 0x00443C10 are still stand-ins. Their EQ copies are proven, so they are the next binder batch, in the same
      form.

## Item 3 (0x00436560 onto FABLE_RETAIL_CFADEINFADEOUTBASE_HP29_INLINE_CTOR, R522-5): NOT STARTED (context). Resume here
- **Row:**
  - `#define FABLE_RETAIL_CFADEINFADEOUTBASE_OPEN` (typed ToColour) + `_HP29_INLINE_CTOR`, then `#include "engine/CFadeInFadeOutBase.h"`;
  - Leaf `??0CFadeInFadeOutBase@@QAE@XZ`;
  - a harness that makes VC7.1 emit the out-of-line COMDAT. The witnessed precedent is 0x0082A460 (HP29): its CMiniMapDisplay ctor builds
    MarkerFlashFade and its object carries the pick-any `??0CFadeInFadeOutBase@@QAE@XZ` EQ to 0x00436560. Otherwise try an anonymous-namespace
    local array `CFadeInFadeOutBase a[2];` (the vector ctor iterator takes the ctor's address). A plain `new T` may inline the body under /O2:
    check that the leaf is emitted.
- **Expected:** link duplicate `??0CFadeInFadeOutBase@@QAE@XZ` 1 -> 0, with 0x0082A460's pick-any copy against 0x00436560's new pick-any.
  State this before the run (coordinator: it is 1 at 5f2ef71edc).
- **T3:** nf295 line 376 names 0x00436560 in column 2: list it in T3_PULL.tsv when the unit is built (no unit yet, so not listed now).

## Item 4: NOT STARTED
Take the item 1 "no" lines in pair-count order: CCameraManagerDef (??_E + Copy), CMap (X / Y), then the singles; then hand-read the 9
inconclusive and 1 nocompile. HP29's notes cover the deleting-dtor rule: read the retail leaf first.

## Locks
0043b570, 00443190, 004431f0, 00443220, 00443c50, 00443ca0 were taken and are released at hand-back (LOCKS.txt).
