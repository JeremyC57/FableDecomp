# NF525 landing (2026-11-30): I2 (CHoverable, CDrawHealth::Draw, the CPlayerGui singleton `??_G`), I3 (two CCharString callers), P1 (four CPersistContext_Transferable* slot selves)

The hand-back is in `pending/2026-11-30_nf525_handback/`, and rulings R525-1..3 are in BRIEF_NF_BATCH.md.
- **Batches:** `_i2/` (this one), `../2026-11-30_landing_nf525_i3/`, `../2026-11-30_landing_nf525_p1/`.
- **Result:** 11 rows. agree_pdb 32,045 -> 32,054.

## The units
- **I2** (5 rows; NF524's I2, finished by NF525):
  - 0x0055BAE0 / 0x0055BBF0 / 0x0055BDE0 `NUISystem::CHoverable` OnHovered (MAE), RemoveFromHoveredList (UAE) and OnDeactivate (MAE).
    These are access / virtual fixes on the self. All three names are in Ego_r and FableWin.
  - 0x00647AB4 `CDrawHealth::Draw`, rename-only: it now calls the PDB `?GetActionSpeedMultiplier@CTCHaste@@QBEMXZ`.
  - 0x0043CB60 moves onto `engine/CTBaseSingletonNoDefaultAlloc.h` with `FABLE_RETAIL_SINGLETON_INLINE_DTOR` and emits
    `??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z` (Ego_r only: one PDB, used as proven).
    - NF525 marked it `HOLD_PENDING_R525-1`. **R525-1 lands it**, so the coordinator set ACCEPT in the landing copy (EXCLUDED.md).
  - TABLE_CHANGES deletes `?GetActionSpeedMultiplier@CTCHaste@@QAEMXZ 007fffb0` and `??_7CTBaseSingletonNoDefaultAlloc@@6B@ 01231720`.
  - HAND adds 3 slot lines: RemoveFromHoveredList (emitter 0x0053E4E0), and OnHovered / OnDeactivate (emitter 0x00558EC0).
- **I3** (2 rows, rename-only): 0x008DB030 and 0x00991C10 now call the PDB CCharString / CWideString spellings.
  - TABLE_CHANGES deletes the non-const `??4CCharString` and `?ConvertToCharString`.
  - HAND rewitnesses `??0CCharString@@QAE@PBDH@Z 0099ebf0` from 008db030 to 006ac910.
- **P1** (4 rows): 0x00405A10 / 0x004CBE00 / 0x00403F90 `TransferOut` and 0x006C5080 `Size`, on the
  CPersistContext_Transferable* template headers in the landed explicit-instantiation form.
  - Four HAND slot adds, one per vftable emitter.
  - 0x006C5080 is relabelled `CPersistContext_TransferableVector<std::pair<long,COpinionDeed *> >::Size` (FableWin only).

## The coordinator's checks (`land_check.py`)
- **Names:** every new self is character-for-character in a PDB set. Ego_r + FableWin for 9; one set for 0x0043CB60 (Ego_r) and
  0x006C5080 (FableWin). 0x00991C10's self is unchanged.
- **Units:** no row's new object references another row's new self, so every unit is a single row.
- **Census of the `??_7CTBaseSingletonNoDefaultAlloc@@6B@ 01231720` delete:**
  - 213 landed sources mention the class, and 4 define it with a virtual member: 0x0043CB60 (the run row), 0x004B6AA0, 0x009A6B70
    and 0x004B4770.
  - The slot reader on fresh 0x004B4770 binds only the template spelling `??_7?$...@VCQuestManager@@@@6B@` -> 01239370.
  - NF525's reads of 0x004B6AA0 / 0x009A6B70 bind the stand-in to 01239370 / 0129AFEC, never 01231720.
  - So no landed object binds the pair, and it is deleted. Those two pairs are not added (R525-2), and the rows go to NF527.
- **I3 rewitness:** `witness501s one` on 0x006AC910 binds `??0CCharString@@QAE@PBDH@Z` -> 0x0099EBF0 (2 pairs).
- **pre:** the screen is clean on the run dirs and on the hand-back copy (`work/` and `rv/` excluded).
  - holds: none; RESULTS shape: OK; orig/ equals HEAD; the payloads are fresh; HEAD graded.
- **land:** I2 5, I3 2 and P1 4 landed, 0 held. Multi-target lines 21 -> 21.
- **HAND_TABLE_CHANGES applied by hand:** I2 3 adds, I3 1 rewitness, P1 4 adds. All `--dry` clean first, and multi-target stays 21.
- **Relabel:** 0x006C5080.
- **Tracker:** against HP30's post rec dump, with the moves written first. Exactly 11 moves, giving agree_pdb 32,054:
  - to agree_pdb: 0x0043CB60, 0x01231720, 0x0055BBF0, 0x007FFFB0, 0x0099B2C0, 0x00403F90, 0x00405A10, 0x004CBE00 and 0x006C5080;
  - split_unknown -> split_fixable: 0x0055BAE0 and 0x0055BDE0 (a PDB spelling now present).
- **pk_all `--leaf`:** 0 leaf-referenced NEQ in all 11 objects.
  - Reach-only NEQ that is also NEQ in HEAD: `??1?$CIntelligentPointer<CParticleEmitter>` in 0x00647AB4, and one in I3. Both are debt.
  - Gained NOADDR pick-any copies, `leafref n` / `reach n` (R524-1, may land): the singleton ctor in 0x0043CB60, and
    `vector<pair<long,COpinionDeed*>>::size` in 0x006C5080.
- **Rename-only stage:** I3 passes (3 map lines over 2 binders, objects equal under the map), and so does 0x00647AB4.
  - The I2 / P1 self respells fail it by design: their defined self changes. They carry NF525's full gates instead.
- **Re-witness (slot reader):** the outside witnesses are passed as extras, so the HAND lines are reproduced, not just checked present.
  - I2: 7 rows, 0 missing, control 94 of 94 (85 through a slot).
  - I3: 3 rows, 0 missing, control 9 of 9.
  - P1: 8 rows, 0 missing, control 22 of 22 (9 through a slot).

## Left
- **0x0043B570's `??_G<CPlayerGui>` copy** is NEQ (30 v 31 bytes, R525-1 debt). The fix is NF527 item 2.
  - HP30's post pk listed this copy as NOADDR (30 bytes): no row carried the name yet. It now resolves to 0x0043CB60, and NF525's pk
    with `--addrs` on the post-HP30 object reads it NEQ. It is the one newly visible NEQ in 0x0043B570, so HP30's "0 NEQ" was measured
    before the name existed.
- **F525-6:** the CHoverable_Retail table lines on 0x0055BAE0 / 0x0055BDE0 are stale. They go to HOLDS for a census of four sources.
- **Header queue:** CANavQuadTreeNode.h's 4 members, NUISystem_CComponent.h LoadAndReturnDef, and three destructor-access opt-ins.
