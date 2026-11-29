# HP8 (2026-11-29): header health, the named virtuals, CSurface::Unswizzle, the CScriptThing probe

## Setup
- **Sandbox trees.**
  - `work/inc_head` is a copy of the repo's rebuild/include at start (`work/inc_head.sha1`; rechecked at hand-back, see the end).
  - `work/inc_new` is the edited tree.
  - `work/root` and `work/root_head` symlink the repo, with rebuild/include pointing at inc_new and inc_head.
- **Tools.**
  - HP7's tools are copied into tools/ with agentHP7 changed to agentHP8. gen_port / _port_main / pick_pilot7's lock screen now
    accepts HP8.
  - New: `alone.py` (sweep), `health.py` (reasons), `tucheck.py` (HP7's probes, cl or clang), `contract.py` / `contract2.py`
    (branch contracts), `apply_contract.py` (the header edit), `hclosure.py` (includer closure), `mkpay8.py` (payloads) and
    `vtcheck.py` (item 2).
- **Rules kept.** No sleep and no git. Nothing was written in the repo. No `__asm` / `naked` / `_emit` was added (grep of the `+` lines
  of HEADERS.diff and of the unit rows: 0). One heavy compile job ran at a time, and every grade ran under `timeout 900`.

## Departures
- **Two hung sweeps.** Two sweep runs hung on a hit `#error` (GOTCHAS line 2). Both were stopped by the PIDs I started.
  alone.py and tucheck.py now run a clang `-E` pre-pass first.
- **Concurrent jobs.** contract2.py (clang) and the VC `ALONE_ITER` pass ran at the same time.

## Item 1: header health -> HEALTH.md, HEADERS/ (43 engine headers), UNITS/haf_port (18 rows)
- **Root cause.** HP7's 69 HEADER_ALONE_FAILS are not missing includes in the default branch. They are branch contracts:
  - A branch needs a macro (FABLE_RETAIL_DEF_CLASS_BASE, _CTCBASE, _CCHUNKEDFILECHUNK / _SUPERCHUNK, _CCHARSTRING, _CRESOURCELIST, ...)
    that every landed includer of that branch defines first. It is often stated only in a comment.
  - Or a branch needs a type header that every includer includes first (fable_string.h).
- **The fix (add-only, Q2).** One "contract default" block at the top of the header, gated on the branch macros:
  `#if defined(<branch>)` / `#ifndef M` / `#define M` / `#endif` / `#include "<prereq>"`.
  - The block's macros are the intersection over the branch's landed includers, minimised under clang (contract2.py).
  - An includer that already supplies them sees identical preprocessed text, because a re-included guarded header adds no tokens.
  - One manual edit: CCombatSequenceBase.h gains `#include "rebuild_abi.h"`, since it uses FABLE_STATIC_ASSERT_AT without it.
- **equiv_check** (copy v copy, S pointing into my folder):
  - closure of the 42 item-1 headers: 2,453 rows, 0 differ;
  - final run over all 43 headers (CSurface.h included): 2,676 rows, see `evidence/equiv/eq_final.tsv`;
  - planted `typedef` in CTCStealth.h flags 35 of 35.
  - pin_asserts pinned 60 asserts. The only removed lines in HEADERS.diff are those asserts.
- **gen_port rerun over the 69 rows (fixed tree):**
  - generator: OK 26 (was 0), still HEADER_ALONE_FAILS 19, ROW_CLANG_FAIL 18, FIELD_NO_EXACT_MAP 6;
  - object gates (`evidence/GATES_HAF.tsv`, gates_madeup): 22 PASS, 3 def_delta (STLport chain / vector copies), 1 DIFFER (0x00669390, 49 v 58);
  - census (`evidence/CENSUS_HAF.tsv`): 4 held. 0x0045C8C3 / 0x004DEC1C / 0x00AAF590 have their old spellings co-spelled by
    other landed rows, which needs a compiled census. 0x00B8FD90's new name is defined by landed row 0x00B8D0B0.
  - **18 ready**, in `UNITS/haf_port` (one unit name per row).
- **Gates for the 18:**
  - vland HEAD and new, non-strict: MATCH / RELOCATION_MATCH PASS.
  - Strict: no row worse (6 HEADER_POLICY both sides; listed as debt under RHP6-1).
  - Leaf raw-equal. The DEF delta is old self -> PDB self. UND delta empty. No other body differs.
  - `??_7` / `??_R` definers: none HEAD or new (`evidence/vtbl`). The planted 0x00E04F10 object (`??_7CScriptThing`) flags.
  - Callee checks:
    - differential: relocation pairs equal HEAD v new for all 18 (mkspec `pairs_same`);
    - absolute (`evidence/CALLEE_ABSOLUTE.tsv`): 16 pairs. 7 equal the target's self and 0 differ at a closed target. 5 sit at
      open targets (0x00662820 binds two HEAD stand-in spellings, booked in DEBT). 4 sit at unlanded targets.
  - Whole-set link of the 18 (`evidence/link`): 0 added. A planted renamed copy adds +1.
  - Tracker (`evidence/tracker/hp8a.*`, baseline and dry run back to back, REPO_STABLE):
    - 13 move to agree_pdb, 2 to catalog_standin (CATALOG.tsv lines), 4 narrowed;
    - **0 new splits**.
  - T3 (`evidence/T3_HAF.tsv`): one line, nf374 line 3193. It names 0x00662820 only in its reason text (address column 0x004C7AB0),
    so the row is not reserved.

## Item 2: the 77 virtuals -> evidence/VIRT77.tsv; counted, none generated
- **Method.** vtcheck probes every class body of the header with clang (`-fdump-vtable-layouts`) through a derived probe class:
  - each body is compiled in its branch, plus its stated contracts and DEF_CLASS_BASE / CCHARSTRING / CTCBASE;
  - the probe's destructor is kept in the class's destructor slot, and dropped when it was appended;
  - each slot up to k is then compared with the PDB name at that retail slot (full slot list).
- **Per address (best body):**
  - NOT_NAMED_GAP 58: the header has fewer slots than the target slot;
  - UNNAMED 12: no PDB name for an earlier retail slot;
  - SLOT_MISMATCH 2;
  - PROBE_FAIL 2;
  - **eligible 3:** OVERRIDE 0x00B6CA20 (CEngineLandscapeRenderer), APPEND 0x008CFDF0 (CGameScriptThing) and 0x00A87580 (CSBGoal).
- The 2 APPENDs compared only slot 0 (the header has 1 slot). The CGameScriptThing body that gives 1 slot is suspect, since
  CScriptThing has 79.
- RHP7-10 and the re-probe with a new macro were not run (context). **Not generated** (Q4).

## Item 3: CSurface::Unswizzle -> HEADERS/engine/CSurface.h (add-only)
- Line 191's `Unswizzle(unsigned long)` is the PDB signature of 0x009F4360. Both PDB sets carry both overloads, and the landed row
  0x009F4360 has Leaf `?Unswizzle@CSurface@@QAEXK@Z`. So that line stays, and HP7's NAME_FIXES claim is withdrawn (Q1).
- Added under `FABLE_RETAIL_CSURFACE_HP7_DECLS` (RHP7-6 form, in both class bodies):
  - `void Swizzle(class CSurfaceLockedRect &);` for 0x009F2E40;
  - `void Unswizzle(class CSurfaceLockedRect &);` for 0x009F2E50.
- clang mangles them to the PDB symbols. They are inside the final equiv closure.
- The row 0x009F2E50 itself is not generated. gen_port sees two same-arity overloads (AMBIGUOUS_DECL), so it is booked as debt.

## Item 4: the CScriptThing probe -> evidence/PK_ITEM4.tsv, HOLDS.tsv
- vland `--recheck-landed` at HEAD: 0x00E0D210 grades RELOCATION_MATCH PASS, so RHP7-2 is met. The other 7 rows also grade
  RELOCATION_MATCH PASS.
- Before grading:
  - 0x00E0D210 and 0x00DA7830 fail clang outside the toolchain headers. A gcc cpp pre-pass found no `#error`.
  - The other 6 rows and all 8 tests passed clang, except 0x00DA7830's test, which fails only in toolchain headers (D1).
- **pk of the copies in the HEAD objects:**
  - EQ: 0x00D16D00 and 0x00D16920 (`?MsgIsKilledBy@CScriptThing@@UBE...` at 0x004AAAF0).
  - NEQ under the selves' exact names: 0x00E04F10 and 0x00DBE4E0 (MsgIsKilledBy), 0x00DA7830 (MsgIsHitBy).
  - NEQ under other letters: 0x00E2E520 (`QBE` MsgIsHitBy) and 0x00E503D0 (`QAE` MsgIsKilledBy). These are not the selves' names.
  - 0x00E0D210's object has no named copy.
- So 0x004AAAF0 / 0x004AAB30 go to HOLDS.tsv, and HP7's cst_wrap_t3 is not completed.

## For the coordinator
1. Land HEADERS/ (43 headers; HEADERS.diff against HEAD) with UNITS/haf_port (18 rows), then apply CATALOG.tsv (2 rows x 2 fields).
2. NAME_FIXES.tsv, DESCRIPTIVE.tsv and TABLE_CHANGES.tsv are empty. DEBT.tsv has 53 lines by class. HOLDS.tsv has the 2 selves.
3. **Locks held by HP8** (LOCKS.txt):
   - the 26 gen_port-OK rows (the 18 unit rows plus 0045c8c3 004dec1c 00aaf590 00b8fd90 005ee146 005ee24b 00669390 00aaf800);
   - the 8 item-4 rows (00e0d210 00e04f10 00da7830 00d16d00 00d16920 00e2e520 00dbe4e0 00e503d0).
   Release them on your word.

## Also
- `work/pay1` and `work/pay4` hold oracle.tsv files (retail bytes). They are scratch and not part of the hand-back.
- The unit rows' provenance comment reads "Header port (HP7 ... item 2, gen_port.py)" because gen_port hard-codes it. The graded text
  was left as it is: changing it would need a regrade.
- **Tracker 0x01375550 (SPLIT_NARROWED, 3 -> 2 spellings, touched by 0x00907670 / 0x00908DA0).** The ports drop a stand-in spelling of
  the ConstantFPS datum. No new split. TABLE_CHANGES stays empty, and the datum_witnesses hash was not checked.
- The repo's rebuild/include sha1 at hand-back equals `work/inc_head.sha1` (676790ad...), so HEADERS.diff is against current HEAD.
