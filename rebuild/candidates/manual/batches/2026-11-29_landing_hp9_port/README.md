# HP9 landing (2026-11-29): 8 gen_port rows and the MsgIsKilledBy unit (15 rows), no header changes

The hand-back is in `pending/2026-11-29_hp9_handback/`. Rulings RHP9-1..7 in BRIEF_NF_BATCH.md. `2026-11-29_landing_hp9_cst_killedby/`
points here.

## Item 1: does header health pay?
- HP9 ran gen_port over the whole local-model pool at HEAD with HP8's 41 headers in: 362 rows (HP6's 258 and HP7's 104 declaration
  rows).
- **The pool's total is now 53 of 252 (21%)**, against a ceiling of about 30 before HP8. Every generator-OK row was already a known
  HP7 / HP8 hold, and 8 of them land here.
- What blocks rows now:
  - ROW_CLANG_FAIL, 51 rows;
  - FIELD_NO_EXACT_MAP, 61 rows;
  - headers that fail alone, only 38.
- Header-alone work stops as a stream (RHP9-1).

## Landed (land_scripted, both units, 0 held)
- **hp9_port (8 rows, one unit per row):** 0x004DEC1C, 0x004DDB66, 0x00AAF590, 0x0049D910, 0x00929E80, 0x00633400, 0x007E33A0, 0x009F8B10.
  - Ported onto their class headers. The only UND change is `__fltused` on 0x009F8B10, a toolchain symbol.
  - Catalog: 3 relabels (0x00AAF590 C3DAnimFileSequenceChunk::SetParentIndex, 0x007E33A0 CTCFlashOnHit::SetLifeTime,
    0x009F8B10 CRoughFrameCounter::CRoughFrameCounter).
- **hp9_cst_killedby (7 rows, one unit):** 0x00E04F10 and 0x00DBE4E0 ported onto engine/CScriptThing.h; HP7's census respells
  0x00EDC980, 0x00EDCB80, 0x00E6AD20 and 0x00E9DC80; the self 0x004AAAF0 `?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z` in
  pick-any form.
- **T3 (RHP9-5):** 7 queue lines name the census rows (nf291 190 / 191, nf308 1166, nf326 2796-2798, nf374 3200). One script saved
  them, pulled them for the run, and restored them, and the queue ends byte-identical. Each line is about a stand-in class or
  parameter binder that the wrapper respell does not touch, so none is answered.

## Gates
**HP9's:**
- vland HEAD and new; strict no worse;
- leaf raw-equal; DEF only the old self replaced by the PDB self;
- `??_7` / `??_R` none, with a planted control;
- callee pairs: differential and absolute;
- old-spelling census: 38 exact plus 326 loose rows compiled, with planted controls;
- definer link, with a planted copy;
- the tracker dry run.

**The coordinator's:**
- rows.txt = ACCEPT, and `orig/` = HEAD for all 15.
- No row witnesses a reloc_bindings line or has a line in the three hash-keyed lists.
- vland `--recheck-landed`: 15 / 15, plus the three namers HP9 could not compile under clang (0x00D408B0, 0x00D9C2B0, 0x00E0D210),
  compiled under VC7.1: RELOCATION_MATCH.
- **pk at 0x004AAAF0:** the 6 unit rows that carry the member each hold an EQ copy; the 3 namers hold none.
- **Other NEQ copies** in those objects:
  - `CScriptThing::IsAlive` at 0x004AB130;
  - `??8CScriptThing` at 0x008AAE20 (NEQ at HEAD too);
  - `??1CIsThingConscious` at 0x00EF7AB0.
  - None is leaf-referenced (R502-2 met); all are existing debt.
- **Tracker** against the pre-landing status, with the catalog applied: 9 -> agree_pdb (5 split_fixable, 4 rtti_identified), 0
  narrowed, 0 new splits. That is HP9's dry run, address for address.

## Not landed
- **Held:** HP9's 8 holds (in `pending/2026-11-29_research/HOLDS.tsv`), plus 0x00A63140, 0x0042D9D0 and 0x00AC41D0 on their HP7 holds.
- **Headers:** C3DAnimFileSequenceChunk.h and CParticleEmitter.h land in their own commit (RHP9-2 / RHP9-7). CTCStealth.h and
  CTCTavernGameCardBase.h wait with their rows (RHP9-2, HP10 item 2).

## Headers (own commit, after the rows)
- **C3DAnimFileSequenceChunk.h:** the contract-default gate gains `&& !defined(FABLE_ENGINE_CARRAY_H)`. HP9's RHP8-2 control found this
  pair compiling with CArray.h included first and unconfigured. With the guard, all 44 of 44 control pairs stop at the `#error`.
- **CParticleEmitter.h:** the R503-5 opt-in `FABLE_RETAIL_CPARTICLEEMITTER_NPARTICLEENGINE_SCOPE`, which declares the class in
  NParticleEngine with a using-declaration (RHP9-7). NF503's 6 rows are NF504's last item.
- **equiv_check** over the 64-row closure of the two headers: 0 differ. A token planted in both flags 64 of 64.
