# NF565 notes (2026-12-01)

Pool: 24 rows (POOL.tsv):
- 0x00BABF70: census (F563-4).
- The four CEngineLandscapeMap rows: NF563-3 reissue and F563-5 debt.
- 0x00930A70 (F563-7).
- 18 NF554 slot-named rows.

HEAD history and bases are in DATUMS.md. Every gate below was run in full at **FullDecomp 5775df66ad** (after HP34) by tools/chain565d.sh, with the landing marker checked absent before each step:
- base5: agree_pdb 32,618, the coordinator's figure.
- REPO_STABLE d5b19127409e098ddfa01527b61257d2, the same before and after every tracker run.

## Verdicts (VERDICTS.tsv, 24 rows)
- **ported 15.**
  - Run L1: 0x00BEAA50, 0x00BFD390, 0x00BFDDB0, 0x00BF7F70.
  - Run F7: 0x00930A70.
  - Run S1: 0x008C8080, 0x008C80E0, 0x008C8130, 0x0091D7F0, 0x009500A0, 0x00954900, 0x00927EA0, 0x009635C0, 0x009292B0, 0x008BAC40.
- **header_lane 6.** Each one's exact header lines are in FOLLOWUPS.
  - 0x00BABF70: F565-1, plus RN565-1.
  - 0x00961790: F565-2.
  - 0x008C8F70: F565-3.
  - 0x008CD820 and 0x008CDA30: F565-4.
  - 0x008F47E0: F565-5.
- **held 3.**
  - 0x008492B0 and 0x00848DB0: RN565-2, the NF563-2 neighbour reading.
  - 0x008C8180: F565-9. Two compiled probes:
    - p8180_decl: leaf 506 -> 513.
    - p8180_scope: 506 -> 522.
    - Reducing the HEAD same-TU stand-in bodies to declarations, as any port must, changes the frame. Scoping the local does not fix it.

## Run dirs
Each batch is in `batches/<run>/`. Each run dir holds:
- rows/, orig/ and rows.txt;
- SELF_SYMBOLS.tsv, RESULTS.tsv and UNITS.tsv: one unit per row, no S kind;
- EMITTERS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv;
- head/payload.json;
- evidence/.

Run contents:
- **L1**, the CEngineLandscapeMap rows:
  - All four replace the row-local one-member CEngineLandscapeMap model with `#include "engine/_quarantine/CEngineLandscapeMap.h"` (NF563-3).
  - 0x00BEAA50 is NF563's S1 draft: the self goes onto engine/CWaterPatchMesh.h.
  - 0x00BFD390, 0x00BFDDB0 and 0x00BF7F70 are debt retires. Their objects are identical apart from relocation and .file aux path records (evidence/objeq_debt.txt).
  - HAND_TABLE_CHANGES has 3 slot adds (R495-2). Their emitter witnesses 0x00BEB490, 0x00BFD480 and 0x00BFDE20 are outside the run.
- **F7**, 0x00930A70:
  - The FindDeedStandIn / non-template FindMostRecentDeed stand-in is gone. The row now includes engine/CTCCreatureOpinionOfHero.h with three opt-ins and calls the template ?FindMostRecentDeed<COpinionDeedFilter_IsCrimeToRunAndFindAGuard> (0x006610C7).
  - `handle` is scoped to an inner block. That is what keeps the 0x10 frame: unscoped it grew to 0x14 (work/v1 / v2).
  - The object gains the compiler's /alternatename line. NF531-1's three conditions are checked in evidence/drectve_nf531.txt.
- **S1**, the 10 NF554 slot-named rows onto their engine headers (VIRTUAL_MODEL branches):
  - Respelled to the PDB members. Ego_r and FableWin twins agree at each slot, and both NF563-2 neighbours are agree_pdb (evidence/identity/slots_pool.txt).
  - R499-2 callee respells in the same unit:
    - 0x009635C0's base call: `_Methods` stand-in -> ?IsStillRunnable@CAIStateGroup_VersusEnemyBase@@MAE_NXZ. Table **replace**.
    - 0x008BAC40: ?GetAnimation@CTCAnimation@@.. -> the tabled ?GetAnimation@CTCAnimationComplex@@QAEAAVCAnimateThing@@XZ. Table **delete**.
    - 0x008BAC40: FinishAction QAEXXZ -> MAEXXZ.
    - 0x008BAC40: the UnsheatheItemFromInventory dtor QAE -> UAE.

## Gates (per row; detail in VERDICTS.tsv column 4 and batches/<run>/evidence/)
- **vland strict, HEAD -> new.**
  - L1: 3 MATCH -> MATCH, and 0x00BF7F70 HEADER_POLICY -> HEADER_POLICY.
  - F7: HEADER_POLICY -> HEADER_POLICY.
  - S1: 10 HEADER_POLICY -> 8 RELOCATION_MATCH + 2 HEADER_POLICY. The two are 0x00927EA0 and 0x009292B0, which keep HEAD's row-local CTCShop / CTCVillage models (debt, F565-7).
  - Not worse anywhere.
- **objcmp:** leaf raw-equal on all 15 rows (bytes 18 / 18 ... 559 / 559).
- **.drectve:** EQUAL on 14 rows. 0x00930A70 differs only by the gained /alternatename line (NF531-1).
- **pk_all `--leaf --merge-anon`** (the repo's lane_tools/pk_all), run on every new object:
  - No new NEQ.
  - The only NEQ is in 0x00954900: ??_G CIntelligentPointer<CThingCreatureBase> at 0x004D6915. HEAD's object has it too, it is not leaf-referenced (reach n), so it is debt.
  - Every gained copy is EQ, or NOADDR with reach n (R524-1).
- **name_gate:** every new FAIL set is a subset of HEAD's.
  - L1: the CEngineLandscapeMap LOCAL_CLASS failure is retired.
  - 0x00BF7F70: LEAF_MISMATCH on both sides (F565-11).
- **Clang layout (R484-1),** in evidence/layout/:
  - layout541 on all 15 rows (LAYOUT490.tsv):
    - The L1 rows other than 0x00BEAA50, and F7: SAME_FIELDS.
    - S1: FIELD_MOVED on all 10. These are class moves from row-local stand-in models to engine headers: field paths and bases change, and the HEAD models stop short of the class's sizeof.
    - 0x00BEAA50: NO_DUMP, because its old self class CEngineLandscapePatch is not in the new TU.
  - For the class moves, the gate is read in laymove548's form (NF553's precedent), with tools/laymove565.py. That is laymove548 with one clang dump per (source, class), bitfield lines read at their byte offset, and both sizeofs printed.
    - S1: LAYMOVE.tsv + laymove_S1.spec, **50 / 50 SAME_OFFSET.** It covers every field each HEAD self model names, and every field of each dropped helper model, dumped in that row's own TU:
      - CAIBrain in 0x00927EA0, 0x009635C0, 0x009292B0, 0x00954900;
      - CBaseIntelligentPointer in 0x00954900, 0x00927EA0, 0x008BAC40;
      - in 0x008BAC40: CPlayer -> ZTargeting +0x20A; CThing -> UsingComponents / Components / the Dead bit at +0x91; CTCA7 -> CTCSpecialAbilities +0x0C / +0x10; CCharString; and the by-value temporary CCreatureAction_UnsheatheItemFromInventory, sizeof 184 = 184.
    - The renames are Name_PStringData -> Name and the `_pointers[0x30]` pad -> PEnemy. 0x0091D7F0's HEAD model names no field (vptr only).
    - L1: LAYMOVE.tsv, all SAME_OFFSET:
      - CEngineLandscapePatch::RelocationState +0x04 = CWaterPatchMesh::Map;
      - RelocationBlocked +0x5C = CEngineLandscapeMap::MemoryFreeingLocked;
      - the three debt rows' MemoryFreeingLocked +0x5C.
  - Basis, NF531-2: every header class's sizeof is asserted (S1 ASSERTS.txt), every touched member sits at its HEAD offset, and no body depends on sizeof.
  - tools/lay565.py (LAY565.tsv) is an earlier by-name reading of the same dumps and agrees.
- **??_7X / ??_GX definer sets:** tools/vtdef565.py compares the ??_7 / ??_G / ??_E / ??_R symbols each object defines, HEAD against new (batches/<run>/evidence/vtdef/).
  - Result: 0 gained and 0 lost on all 15 rows. 0x00BF7F70 and 0x00954900 define the same 1 and 2 symbols as HEAD.
  - Planted control: the HEAD object of emitter 0x00BEB490 as the new side for 0x00BEAA50. Expected 4, stated before the run (EXPECT_control.txt); read 4.
- **Kept row-local models** (evidence/keptmodels.txt): every class definition left in a handed-back row is character-for-character HEAD's: 30 IDENTICAL, 0 changed.
  - The gated texts of 0x00927EA0 and 0x008BAC40 had differed in CTCShopKeeper (a duplicate `public:` dropped) and in CTC9D (a comment). Both were restored to HEAD's exact text.
  - The gated and restored texts compile to identical objects: sections, relocations and symbols equal (work/kept/objeq.txt). So every gate result stands for the handed-back text.
- **Definer link (RHP8-6):**
  - Unit sets: 0 added duplicates.
  - Planted control (a byte copy of one unit object): expected 1, stated before the run in EXPECT_link.txt. Read 1, in every run.
- **callee544, differential and absolute:** every callee is bound. The differential lists only the intended respells: 0x00962AF0, 0x0070B460, 0x00859A20 and 0x005CC091 in S1, and 0x006610C7 in F7.
- **Table:**
  - rederive547: every witnessed line reproduces except the two S1 lines that TABLE_CHANGES replaces or deletes.
  - apply_table `--dry` against the current table (md5 7aa8b571..., after 7bd7065200 and HP34): each file and the combined set have 0 misses; multi-target 21 -> 21, no new.
- **Old-spelling census (R522-6 / R522-8):** 36 compiled objects (evidence/oldspell.txt). Only 0x00BF3840 still emits an old spelling, and it is its own self. No emitter of the replaced or deleted table spellings remains. No census object defines a new self.
- **Tracker dry run** (tracker/out/trkdiff_{L1,F7,S1,ALL}.txt; t_ALL agree_pdb 32,618 -> 32,630). It matches EXPECTED_MOVES.tsv exactly:
  - 11 rows rtti_identified -> agree_pdb;
  - 0x00962AF0 split_fixable -> agree_pdb (SPLIT_CLOSED);
  - 0x0070B460 narrows 6 -> 5 (EXPECTED_NARROWINGS.txt);
  - 0x00BFD390 and 0x00BFDDB0 gain their slot witness (CHANGED within agree_pdb);
  - 0 new splits.

## T3 (T3_PULL.tsv: 33 lines)
- The grep: tools/t3scan565.py matches `0x<addr>` in any column of rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv against every unit row and every relocation target in the HEAD and new grade JSONs (rv/work/{h,g}_<run>). Output: work/t3scan_final.txt.
- Line 10 (nf285 0x00962AF0): **close**. Unit 0x009635C0 answers it: it binds the protected virtual, the `_Methods` line is replaced, and the split closes.
- The other 32 lines: **pull_and_restore**. This includes the three lines that name unit rows:
  - 268 nf290, row 0x00930A70: TestOrDoInteraction. Not touched by F7.
  - 403 nf296, row 0x00930A70: the local CTCVillage. Not touched.
  - 1146 nf310, row 0x00927EA0: HEAD's CTCShop model kept.

## Other files
- relabel.tsv is empty: every catalog name already matches.
- No DESCRIPTIVE or CATALOG lines: all 15 new selves are two-PDB names, Ego_r + FableWin.
- **Headers:** none edited. FABLE_HDR_OVERLAY was not used. The ported rows include only existing opt-ins.
  - HP34's three headers (CTCOpinionSource.h, CEngineLightingManager.h, CDriveManager.h): no ported row names them, and no top-level rebuild/include/engine/*.h names them. This is a one-level grep, not a closure. It does not matter: orig/ and every draft were regated in full at 5775df66ad.
  - hp34_spellings.tsv and nf564_spellings.tsv touch no table line or pool row of mine.
- **Debt kept, as HEAD's unchanged row-local models (RHP33-2):**
  - F565-6: 0x00BFDDB0 and 0x00BF7F70.
  - F565-7: the S1 component models.
  - F565-8: 0x008BAC40's CTC9D.
  - F565-12: 0x00930A70 also keeps HEAD's unchanged row-local models (CThing, CTCVillage, CPlayer, CWorld, CAIBrain, its own self class and others). The F7 change was the opinion component only.

## Departures and slips
- Layout gate form: layout541's verdict on the 10 S1 rows is FIELD_MOVED. The R484-1 SAME reading rests on laymove565, which is laymove548's per-field form, and on NF531-2's conditions. The coordinator will see FIELD_MOVED first in LAYOUT490.tsv.
- Two kept models (0x00927EA0 CTCShopKeeper, 0x008BAC40 CTC9D) were restored to HEAD's text after the gates. The objects are proven identical, so no gate was rerun.
- One early command tried to redirect output to /tmp/x1, outside my folder. The classifier denied it and nothing was written.
- Late in the run, one command named /dev/null as a `cp` argument, against the hard rule. The classifier denied the whole command and nothing ran. The clean that followed used clean.py only.
- Locks: the 22 lock lines were taken for 21 addresses (0x008BAC40 twice, after its probe). All are released at hand-back (LOCKS.txt).
