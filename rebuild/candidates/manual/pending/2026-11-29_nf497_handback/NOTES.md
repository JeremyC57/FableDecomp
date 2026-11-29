# NF497 notes (2026-11-29): the 0x00557960 Option S unit, the Invoke stand-in thunks, the access-only rows, the R496-3 pilot, sal_round

## Setup and conduct
- **Tools.** NF496's tools were copied to tools/, with agentNF496 -> agentNF497 and NF496 -> NF497 in every .py / .sh. vtrun496.py and
  wpilot2_496.sh came from agentNF496/tools (read only). setup489.sh built work/rsroot (catalog and oracles copied from the tree at
  10:32).
- **New tools:**
  - mkroot_s497.sh: work/root_s. Its include, src, compiled and shard directories are real dirs of symlinks, so `../src/compiled/...`
    resolves inside the sandbox. The batch's owner and thin rows are real copies.
  - srun497.sh: the Option S grade pair. HEAD runs from rsroot and new from root_s, plus a STRICT_LEAF run and the strict-header pair.
  - ref_scan497.py: ref_scan491 plus `--no-hdr-waive`.
  - slotrule497.py: the R496-3 rule, its control and the pilot.
  - trk497.sh: tracker dry run against a control, per batch.
  - fin497.py: the batch files.
- **Conduct:**
  - one heavy job at a time; every PID was mine and nothing was killed;
  - no sleep, no git, no `__asm`, no header edit; nothing was written under the repo;
  - removals went through clean.py only;
  - reading the SDK library: llvm-nm and llvm-objdump `-t -h` only (symbol names and section sizes);
  - all four batches graded against HEAD as of about 10:30 to 11:40.
- **Locks.**
  - Kept as NF497 for the landing: b1 (00557960, 00557eb0), b2 (01228930, 0122a9f0) and b3 (00e15830, 00ecd390, 00ef49a0, 00ef5cb0).
  - Released: b4 (00d80cc0, 00d83470, 00e5d1f0), which is held.
- **Stay-off list.** None of my rows is on it, under another lock, or in T3_PORT_QUEUE, except 0x00557960 in nf415 (R497-3).

## b1 (2 rows, 1 Option S unit; ready subject to R497-1 and R497-3): 0x00557960 under owner 0x00557EB0
- **The brief's condition 3 fails.** `?CanRedefineAction@CKeyRedefiner@NUISystem@@QAE_NJ@Z` is in no PDB name set.
- **The PDB name is IsRedefinableKey.** Both Ego_r and FableWin spell
  `?IsRedefinableKey@CKeyRedefiner@NUISystem@@ABE_NW4EInputKey@@@Z` (private, const, `EInputKey`).
  - Ego_r lists it in `release\ui_key_redefiner.obj`, the object that holds ProcessEvent, index 7.
  - Its code size there is 175, the landed body's size.
  - It sits between IsUndefined and UpdateKeyText, retail's neighbour order.
  - The address deltas match too. Ego_r OnUnhovered -> IsRedefinableKey -> UpdateKeyText -> OnLeftUnclicked is 0xE0 / 0xB0 / 0xE0;
    retail 0x00557880 -> 0x00557960 -> 0x00557A10 -> 0x00557AF0 is the same.
  - So the unit takes that name (advisor). It is a NAME_FIX from research in its own gated batch. **b1 is conditional on R497-1 and
    on the nf415 hand edit (R497-3).**
- **Owner 0x00557EB0** (edits in the owner only):
  - `#include "engine/CInputEvent.h"` for the Ego_r.pdb enum `EInputKey`. The two candidate headers both gave OTHER_SAME objects;
    CInputEvent.h preprocesses to 158 lines against 272 for CActionInputControl.h, and it defines the enum.
  - The member is `private: bool IsRedefinableKey(EInputKey key) const;`, its definition is the same body, and the call becomes
    `IsRedefinableKey((EInputKey)key)`.
  - `// Leaf: ProcessEvent` becomes the full self, as s_unit_check needs (comment only). The Shape / Callees comment lines were updated.
- **Thin row 0x00557960:** the S text and its Leaf, plus `#include "../src/compiled/00/55/NUISystemCKeyRedefiner_ProcessEvent_00557eb0.cpp"`.
  The landed file names are kept. Both tests are standalone behaviour models and unchanged (tests/ is empty).
- **Gates, all passing:**
  - **vland** (srun497: HEAD from rsroot, new from root_s): RELOCATION_MATCH PASS -> PASS for both rows. The S member grade
    (LANDVERIFY_STRICT_LEAF=1) is RELOCATION_MATCH on `?IsRedefinableKey...`.
  - **objgate** on the owner (vland objects, HEAD v new, under the one rename CanRedefineAction(NUISystem) -> IsRedefinableKey):
    OTHER_SAME, symdelta 0, `.drectve` equal. The thin object's sections equal the owner's (one TU).
  - **pk:** the owner's copy is EQ at 0x00557960 (source a, the grader's own mapping). HEAD's copy was EQ there too.
  - **s_unit_check** `--objdir` (root_s, wd_b1n): `OK owner 00557eb0 ... members 00557960 (objects: DEF checked)`. 209 units checked,
    0 failed; HEAD 208 / 0.
  - **/FORCE link**, one object per TU: duplicates 0 -> 0, both old names gone, the new name defined.
  - **name_gate** (NG_ROOT=root_s): 00557960 4 -> 1 FAIL, 00557eb0 9 -> 9. NO_WORSE. The owner's RELOC_NAME line is the catalog label
    (CATALOG.tsv clears it).
  - **Strict** (r449d): 00557960 RELOCATION_MATCH -> RELOCATION_MATCH, 00557eb0 HEADER_POLICY -> HEADER_POLICY (the same
    SHARED_HEADER_AVAILABLE warns).
  - **Census** of both old spellings: no landed row outside the unit names CanRedefineAction (sources, tests, include). The one table
    line has witness 0x00557EB0. ref_scan491: NONE / NONE. The new-name census is clean (no other definer; R491-6 not triggered).
  - **xrcheck:** the owner's line is OK (IsRedefinableKey -> 0x00557960). The thin row's line reads BAD because the tool resolves the
    largest function (FOLLOWUPS); the self is checked as the graded self.
  - **Tracker** (trk497, against the HEAD-source control): 0 new splits. 0x00557960 goes split_unknown -> agree_pdb.
- **TABLE_CHANGES:** 1 replace (`?CanRedefineAction@CKeyRedefiner@NUISystem@@QAE_NJ@Z -> ?IsRedefinableKey@...`, 0x00557960, witness
  0x00557EB0). apply_table --dry on a fresh copy: 0 misses.
- **SELF_SYMBOLS:** the 00557960 replace, and 00557eb0's leaf_given becomes the full symbol.
- **DESCRIPTIVE:** delete line 238 (the CanRedefineAction best guess).
- **CATALOG:** the Module and label.
- **nf415 (R497-3):** the unit leaves no code and no baked address in 0x00557960. The datum name stays the owner's existing extern
  stand-in `?g_KeyRedefinerFlag@@3EA`; the table already binds that (symbol, target) from 0x00408820, so no hand line is needed. The
  multi-address nf415 line needs a hand edit (drop 0x00557960) before land_scripted, or the row is held.

## b2 (2 rows, ONE unit 01228930, ready): the Invoke_0099a410 stand-in thunks
- **One unit.** The one `delete` line removes both Invoke hand lines, keyed by (symbol, target). If one row landed without the other,
  the table would lose a live binding or keep a stale one, so the two rows land together (UNITS.tsv: both under 01228930).
- **0x01228930** (`dynamic atexit destructor for 'GGame'`): `#define FABLE_RETAIL_CGAME_CORE_PASS23` + engine/CGame.h,
  `extern CGame GGame;`, `GGame.CInitBaseClass::~CInitBaseClass();`.
  - Datum: `?GGame@@3VCGame@@A` (Ego_d PUB32; the Ego_r / FableWin initializer and atexit names; RTTI CGame : CInitBaseClass).
  - The object names neither `??1CGame` nor `??_G`.
- **0x0122A9F0** (`'GScratchBuffer'`): engine/CInitBaseClass.h with a local CScratchBuffer model (RHP2-2; no header exists).
  - The base comes from retail RTTI `.?AVCScratchBuffer@@ : CInitBaseClass : CBaseClass` (rtti_bases.tsv). Ego_r.pdb gives sizeof 20
    and the fields; the initializer 0x01224270 models it the same way. The base is not taken from the thunk's own target.
  - Datum: `?GScratchBuffer@@3VCScratchBuffer@@A` (Ego_d PUB32; Ego_r / FableWin initializer and atexit names).
- **Both rows:** callee `?Invoke_0099a410@AutoTinyThunkTarget@@QAEXXZ -> ??1CInitBaseClass@@UAE@XZ`. With b2, no landed row spells
  Invoke_0099a410 any more (R496-8 closes).
- **Gates:**
  - vland PASS -> PASS 2/2; objgate ALL_EQ 2/2; strict RELOCATION_MATCH -> RELOCATION_MATCH; name_gate NO_WORSE 2; pk 0 copies.
  - **link:** duplicates 0 -> 0. linkgate438 reports FAIL only on its NEW_UNRESOLVED rule: GScratchBuffer has no definer (0x01224270
    defines the CUnproven spelling). That name renames a HEAD-unresolved stand-in, so linkv481 gives PASS (the NF302 Q2 allowance, as
    NF496 b1).
  - xrcheck 4/4 OK. Census of the three old spellings: NONE.
  - **Tracker:** 0 new splits. 0x013B83D0 split_fixable -> agree_pdb; 0x0099A410 narrowed 6 -> 5; 0x013CB498 split_unknown ->
    split_fixable (the PDB spelling joins two stand-ins; FOLLOWUPS).
  - **Disclosure.** Against the raw HEAD table, 0x013CB498 goes from 2 to 3 recorded spellings. The control re-records the unit
    sources, which hides that.
  - **Disclosure.** The tracker did not model the two first-time self_symbols lines (trk_sandbox only replaces existing lines, as
    NF496 noted). Both selves are unchanged stand-ins.
- **TABLE_CHANGES:** `delete ?Invoke_0099a410@AutoTinyThunkTarget@@QAEXXZ 0099a410` removes both hand lines. `add
  ?GScratchBuffer@@3VCScratchBuffer@@A 013cb498 0122a9f0`. The `??1CInitBaseClass@@UAE@XZ` and `?GGame` lines already exist, so
  nothing is added for them. Dry run: 0 misses. HAND_TABLE_CHANGES: empty.
- **SELF_SYMBOLS:** first lines for both rows, whose selves are unchanged.

## b3 (4 rows, 4 units, ready): the access-only virtual rows (R496-4)
- **The rows:** 0x00E15830, 0x00ECD390, 0x00EF49A0 and 0x00EF5CB0 go UAE -> EAE. Each EAE spelling is in Ego_r and FableWin at one
  address each, and no landed self or table line claims it.
- **The edit** is `private:` / `public:` around the declaration in the row's own model, plus a full Leaf line.
- **The headers agree.** The shared class headers already declare these members `private: virtual`. No table line binds an old
  spelling, so each row is a unit of one: no binder, nothing to census by witness.
- **Gates:**
  - vland PASS -> PASS 4/4; objgate ALL_EQ 4/4; strict HEADER_POLICY -> HEADER_POLICY; name_gate NO_WORSE 4; pk 0 NEQ.
  - link: duplicates 0 -> 0, 4/4 new names defined.
  - **Census:** ref_scan491 gave TOO_MANY. The scoped ref_scan497 `--no-hdr-waive` (R497-4) compiled 12 rows: NONE 4/4.
  - **Tracker:** 0 new splits; the 4 rows go agree_unverified -> agree_pdb.
- TABLE_CHANGES: none. SELF_SYMBOLS: 4 replace lines.
- **xrcheck** reads BAD on all four (`-> none`). These are self lines: the new symbol is the row's own leaf, not a relocation target.
  The self is checked as the graded self (vland), as for b1's thin row.
- **Tests unchanged (R490-3 not applied).** The four tests are standalone behaviour models that call the member from `main`, so
  making it private there would break them. Their symbols never reach the object gate.

## b4 (3 rows; HOLD pending R497-2, fully gated): the R496-3 pilot
- **The rule** was written in tools/slotrule497.py before the control ran:
  - R1: exactly one aligned retail dword equals the address;
  - R2: the table start is the nearest `.text`-imm32-referenced dword at or below the hit, inside the run of code pointers;
  - R3: every referencing site lies in a landed row whose measured self is a ctor, dtor or Alloc of one class scope.
- **Control** (207 landed NScript virtual selves that are PDB names in both sets): measured variant 10 AGREE / 0 DISAGREE / 197
  ABSTAIN; trusted-catalog variant 118 / 0 / 89.
  - **Circularity: provenance not established.** I did not trace how each control row was first named. Some sources and headers list
    entity vtable slots by address (for example CQ_WhiteBalverineKnotholeGladeScript.h, CV_BodyGuardScript.h), so part of the control
    may rest on the same table-to-class reasoning.
  - **Checks that use no vftable:**
    1. Object order. In Ego_r register_scripts.obj each pilot class's `??0` is immediately followed by `?Init@<C>`. Retail has the
       same order: 0x00D80C30 (135 bytes) then 0x00D80CC0, 0x00D83400 (103) then 0x00D83470, 0x00E5D140 (174) then 0x00E5D1F0, with no
       function between.
    2. Slot by member (evidence/task4/SLOT_BY_MEMBER.tsv). In the control's AGREE rows, top-level Init is always slot 3 (6 of 6),
       top-level Main slot 2 (36 of 36), nested Main slot 1 (69 of 69), nested Init slot 2 and nested OnPredicateFail slot 5. The pilot
       rows are top-level Init at slot 3. So the rule agrees on the member as well as the class.
- **Pilot:** 0x00D80CC0, 0x00D83470 and 0x00E5D1F0 are each slot 3 of one no-COL table, whose only reference is the landed ctor
  (0x00D80C30 / 0x00D83400 / 0x00E5D140, label_trust TRUSTED). The rule names the PDB class: AGREE.
- **The blocker:** those ctor selves are stand-in signatures, not PDB spellings, so R496-3's agree_pdb condition fails (R497-2).
- **The rows** are QAE -> UAE: `virtual void Init();`, the leading pad shrunk by 4, and the Leaf line.
- **Gates:**
  - vland PASS -> PASS 3/3 (regraded after a comment fix); objgate ALL_EQ 3/3; R484-1 layout: every named field at its HEAD offset,
    sizeof equal (evidence/layout).
  - strict unchanged per row; name_gate NO_WORSE 3; link PASS.
  - **Census:** the scoped census is NONE (14 compiled, 9 cached). The class headers declare `virtual void Init()`.
  - **xrcheck** reads BAD on the three self lines, as in b3.
  - **Census completeness:** every REFS file (b1, b2, b3 scoped, b4 scoped) has an empty locked_not_compiled column.
  - **Tracker:** 0 new splits (agree_unverified -> agree_pdb).
- **Hand-back:** RESULTS carries verdict HOLD, so nothing lands by accident. On a yes, flip it to ACCEPT and re-take the locks.
- **The other 35 rows:** evidence/task4/SCRIPT38_catalog.tsv and OWNERS35.tsv. The rule names the PDB class for all 35. Of the owner
  lines, 34 are nameable (one Alloc spelling in both sets) and 11 are FableWin-only ctors.

## Task 5: SAL_ROUND.md (research only)
- 0x00C6B240 is SalMath.h's file-static `?sal_round@@YAHM@Z` in SDK SalFrame.obj: 13 bytes, first in retail order.
- The unit: the static goes in the owner 0x00C6B490 (row-local LIBPK_FTOL, or SalMath.h's unused landed opt-in PASS29), and 0x00C6B240
  becomes an S thin row. That removes the strong `_FtoL` duplicate.
- 35 rows include libpk/FtoL.h directly and 6 more through SalMath.h. The header needs no byte edit; one wrong identity comment goes
  to HP3: FableWin's `?FtoL@@YAJM@Z` is an engine `Image.obj` function.

## For the coordinator
- **Batches are independent.** b1, b2 and b3 share no row, target or table line. b2 is one unit; b1 is one Option S unit.
- **Includers and tests:** no batch has an includer outside itself, and no test changed (every tests/ dir is empty).
- **No `; target` reason anywhere:** nothing here is a binder.
- **Each batch carries:** rows/, orig/, tests/, head/payload.json (HEAD sources only), RESULTS, SELF_SYMBOLS, UNITS (b1 with `kind` S),
  TABLE_CHANGES, HAND_TABLE_CHANGES (empty), renames.tsv / selfren.tsv and evidence/.
- **b1:** apply the nf415 hand edit (R497-3) first. Owner and thin row land together, and both regrade with STRICT_LEAF.
