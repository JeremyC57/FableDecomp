# 2026-11-29 — naming round 4: NF484 (self-flip pool) and NF485 (call sites) landed (Account A)

Continues `2026-11-28_naming_resume_plan.md` (owner, 2026-11-28: "continue naming based on the latest naming audit. Use two agents opus 5.5
high").

| Batch | Rows | Table | agree_pdb after |
|---|---:|---|---:|
| `2026-11-29_landing_nf485_c1` / `_c2` (T1 call sites, R485-1 / 3 / 4) | 14 | 12 deletes + 1 add, 3 rewitness | 31,139 (T1 1,696) |
| `2026-11-29_landing_nf484_p1` / `_r1` (self flips: R483-1 pilot, R484-2 / 3 / 4) | 47 | none | 31,186 (T3 19,866) |
| `2026-11-29_landing_nf486_b1` / `_b2` / `_b3` (self flips: R484-1, R484-5, route B) | 29 | none | 31,215 (T3 19,865) |
| `2026-11-29_landing_nf487_d1` .. `_d4` (call sites, GetHDMusicDir fix, R485-2 pilot) | 15 | 20 deletes + 5 adds | 31,232 (T1 1,680) |
| `2026-11-29_landing_nf488_b1` / `_b2` (self flips: R486-1, R488-5) | 23 | none | 31,255 (T3 19,863) |
| `2026-11-29_landing_nf489_u1` / `_u2` / `_p1` / `_t1` (destructor name fixes, self-retype pilot, R487-2 deletes) | 16 | 2 replaces + 9 deletes | 31,267 (T3 19,855) |
| `2026-11-29_landing_nf490_b1` / `_b3` / `_b4` / `_b5` (empty models, access-only selves, inherited slots) | 75 | none | 31,336 (T3 19,838) |
| `2026-11-29_landing_nf491_b1` / `_b2` / `_b3` / `_c1` (self retypes: pointer -> reference, const, integer, one class pilot) | 87 | 7 replaces | 31,396 (T3 19,777, T1 1,702) |

Since the round started on 2026-11-28: agree_pdb 31,023 -> 31,186 (+163), T1 1,763 -> 1,696, T3 19,886 -> 19,866.

Yield per agent this round: NF484 47 rows (10 pilot + 37 after rulings), NF485 14 rows plus research (R481-3 cut closed, R481-7 destructor
lines confirmed, two proposed mislabels, GetDVDMusicDir / GetHDMusicDir). Rulings R484-1..6 and R485-1..4 are in BRIEF_NF_BATCH.md.

**Where the queue stands.** The no-header routes are nearly spent:
- self-flip pool: after NF484 about 400 rows open; the no-header remainder is the 14 (b) rows (R484-1: `access_fix.py --virtual`), the 22
  via-intermediate rows (R484-5) and 2 test ports. NF484's step 2 landed 0 of 76 header-chain rows: the usual blocker is row code using its
  stand-in's members, which the shared header lacks or makes private. Everything else needs add-only header opt-ins (equiv_check per batch).
- call sites: gen14 produced only 27 of NF481's 176 residue-next lines; the 159 left need generator extensions or ports.
- research name fixes (0x0042DED5; 0x004E0D7E / 0x004E424B) are their own gated batches.

**NF486 (round 5).** 29 self flips, no header change: NF486's blocker ranking (corrected by NF488: 48 of 159 rows are generator / layout limits, not 66 of 177) found no add-only header member that unblocks any row on its
own (5 eligible members, 0 rows unblocked); the blocker is row code written against stand-ins. Self-flip yield per agent: 43, 47, 29.
R484-6 recheck: namegate over the 49 earlier flips, all no worse. Coordinator inventory `pending/2026-11-29_self_edit_classes/`: 693
landed selves differ from a unique PDB name only in access / virtual / const letters (both name sets), and 1,540 only in parameter / return
types (one PDB overload, both sets): the largest single-edit classes left. Total since 2026-11-28: agree_pdb 31,023 -> 31,215 (+192).

**NF487.** 15 rows: a generator parse fix (fastcall `@x@4` stand-ins), the GetHDMusicDir research fix, a new parameterless-member shape and
the R485-2 pilot. The call-site lane is nearly spent: 23 extension lines and 123 ports left of NF481's 159. Signature class check: of the
1,540 signature-only selves, only 19 differ by wchar_t (`G` / `_W`) and 14 by class key or integer width; the rest are real stand-in
parameter / return types (a self retype route, self + callers as a unit). Total since 2026-11-28: agree_pdb 31,023 -> 31,232 (+209).

**NF488.** 23 self flips (20 rows that model their own class, 3 route-B rows with the base-callee drop). Self-flip yield per agent: 43, 47,
29, 23. The stand-in-member respell pilot found no fit (the stand-in fields are really the derived class's own PDB members: R488-4 route).
Access-only triage (337 rows): none is an ordinary self fix; 164 wait on R488-3 (slot instead of RTTI label), 23 are unit candidates for a
coordinator unit_fix wave, 32 have a PDB name another address claims (research). Total since 2026-11-28: agree_pdb 31,023 -> 31,255 (+232).

**NF489.** The two destructor selves (0x004E424B ~CHeroMorphDef, 0x004E0D7E ~CBossDef) with their catalog labels; their callers wait for
the class headers. The self-retype pilot was byte-equal on 14 of 14 rows (pointer -> reference, const, integer families). The 9 CInputProcess
stale lines went on a tightened census (NONE). Census-hole cross-check: of the 4,850 cached references the identifier rule cannot see, none
touches a spelling deleted on 2026-11-28 / 29 (current objects). Self-retype family ranking (NOTES): pointer -> reference same type 212
positions, reference to a stand-in -> PDB class 154, pointer -> reference other type 80, enum 69, pointer to another class 52, const ~60,
integer ~40. Total since 2026-11-28: agree_pdb 31,023 -> 31,267 (+244).

**NF490.** 75 rows, the best yield of the round: 68 access-only self fixes under R488-3 (own-class slot instead of an RTTI label), 5 empty-model rows, 2 inherited slots. Total since 2026-11-28: agree_pdb 31,023 -> 31,336 (+313).

**NF491.** 87 rows of self retypes (85 selves, 8 units with callers), the largest batch set of the round; 9 rows need a shared-header edit (T3), the class-type family is a port (R491-4). Total since 2026-11-28: agree_pdb 31,023 -> 31,396 (+373). Codex pass 31 is being verified (agent C31L) and lands next; no new row-editing naming agent until its headers are in.

**Codex pass 31 landing.** Agent C31L verified the 57 reserved rows in a sandbox; 8 land (7 by vland, 0x009BEF80 in the viewport unit, which
takes the landed asm_bake row to plain C++), with the weather-vane and stripifier units and Codex's common header patch (84 changed, 17 new;
SalFrame.h stays out). Coordinator checks: own equivalence run (4 rows change input, byte-identical; control 20 of 20), oracles re-cut
from Fable.exe, a regrade from the repo of the 18 changed rows (all MATCH / RELOCATION_MATCH, tests PASS), tracker 0 new splits,
bindings / funclets / S units / descriptive names clean. Catalog relabels 0x00A0AAC0 CRenderManagerCore::OnPostViewportChanged (its old
best-guess line removed) and 0x009C1220 boost::scoped_ptr<CRenderManager>::get (one-source FableWin, registered). 49 rows stay CODEX31:
17 differ, 11 LNK2005 against landed strong definers (19 c31 header-port lines booked in T3, one address each), 6 tracker splits needing Codex's ungranted
companions, 5 pk_all NEQ, 3 purity (incl. 0x00C6B260 under ASM_RULES), 3 bounds (owner: catalog entries at 0x009322B0, 0x00797740,
0x00797750, 0x00C724F0), 4 single holds. Total since 2026-11-28: agree_pdb 31,023 -> 31,402 (+379).

**NF492 (research).** A control for NF490's vote: 98.3% precision with 1-5 decoys, a coin flip with 6+, blind inside one object. New
discriminators under the same control (object extent, definition-order bracket, donor-caller match) gave 0 wrong. All 32 claimed-name rows
are decided (11 the row owns the name, 19 another address, 2 neither); R491-5 (0x006BC4D0 owns SetMiniMapRegionExitTextOffsetX) and
R491-7 (0x004C7580 owns CThing::SetCurrentMapNumber) proven; 37 PROVEN NAME_FIXES. R489-4: none of the 5 lines can take `self->Member`
before its own self retype; 0x009A73B0 can take a delete expression now. The 0x0095A3B0..0x0095A420 gap needs a four-way catalog split.

**p31b (coordinator, owner: fix the held rows not worked by an agent, easiest first; Codex rows unlocked).** The bounds row 0x00931390
landed at 3,863 B, with the 0x009322B0 catalog entry (FableWin operator!=<CThingBuilding>; uncalled in retail, not emitted by our TU,
row open), the 11 minion sort respells as one unit and a byte-identical PDB self retype of 0x0097DF60 that removed the one split the row
added. agree_pdb 31,402 -> 31,406. GOTCHA: apply_table writes nothing if any line misses (a duplicate add counts), so check land_scripted's
`misses` count.

**p31c.** The two purity rows landed as retail_asm after the coordinator wrote the missing `// Retail-asm:` evidence lines (each calls a
shared helper that already passes). 0x006E5A00 came with its 3 Codex companions. C31W's wave 2: 0x006E3B90 (talk unit, 4 rows) and
0x00B4D370 (shadow unit: owner rewrite + 2 binders) land, 8 held. agree_pdb 31,402 -> 31,411 since the p31 commit; 0 new splits throughout.
Lane gotcha from C31W: the first wine call after a fresh wineserver starts winedevice.exe, which holds vland's output pipe (that grade
times out as SRC_FAIL); warm wine first or regrade the first row.

**NF493.** 15 rows of NF492's 37 proven name fixes landed in 4 batches: the CConsole buffer pair, the CKeyboard / CMouse event-store pair,
ParserReadPastSeparator, HasCameraPhysicsMeshObject with HasEffect, GetMemoryFootprint, 2 best-guess losers. The coordinator then fixed
the caller 0x0081E7B0, which still bound the old spelling and which the census had missed. 22 lines are held (R491-6 header copies, T3,
class models, units waiting on a loser's name); rulings R493-1..6. agree_pdb 31,411 -> 31,423. Total since 2026-11-28: 31,023 -> 31,423 (+400).

**Catalog check (owner question).** I had flagged the bounds rows' catalog entries as an owner decision without reading the repo's own
boundary files: manifest-gaps.tsv, never_attempted/UNLISTED_STARTS.tsv and EXTENTS.tsv, BOUNDS_FIX.tsv, and boundary-starts.tsv (B's
catalogue of uncatalogued starts). They already held the splits. Catalogued 0x00797740, 0x00797750 and 0x00C724F0 the B way and
recorded 0x00795300 at 9268. Lesson for GOTCHAS: before calling a catalog gap an owner item, grep the address in rebuild/manifest/ and
pending/never_attempted/.

**p31d: 0x00C6B260 under ASM_RULES (coordinator; Codex unavailable).** The two SIMD loops of salFrameFloatToInt are now macros in a new
shared header, libpk/SalFrameFloatToInt.h, with a portable twin. The SDK debug object's inline-asm labels sse2FtoiLoop / sseFtoiLoop
prove the original was asm. The MXCSR frame around each loop stays plain C++ intrinsics: putting stmxcsr inside the macro DIFFERed,
because retail's frame registers are compiler-chosen. The owner 0x00C6B490 carries the body, and 0x00C6B260 is an Option S thin row:
RELOCATION_MATCH PASS, retail_asm.

Rule 4 attempts:
- 12 intrinsic spellings, all DIFFER. The first runs failed on the generator: the header's HasSSE needs a pass-29 define, and the bare
  __forceinline is not portable.
- Codex's 30 plain-C++ spellings, labelled with Codex's own grades.

Tools:
- purity.py: an Option S thin row that keeps its own Retail-asm line takes its owner TU's helper calls. 57,413 rows are unchanged; the
  3 RebuildGain thin rows, whose asm is in a different owner function, stay genuine.
- s_unit_check.py: accepts an extern "C" leaf.

The old name was in no source and no binding. The name is registered as one-source:gamecoda-sdk. The tracker shows 0 new splits.
Lead: the SDK name of 0x00C6B490 is salFrameFloatToIntInplace.

Rulings on NF494's questions (advisor, as the expert game RE):
- Q1: hold the libpk losers for the libpk wave.
- Q2: 0x00A63120 may land alone, given a b1 tracker dry run.
- Q3: hold 0x00850A80 and book its 3 definers as T3 port lines.
- Q4: IsValid@CRegionMinimap as a registered best guess.
- Q5: accept the QBE remangle, given 0 new splits.

**nf494 b1 landed.** 10 rows in 5 units (IsLoadMenuReceivingInput, ReleaseVolume / InitialiseFromVolumeTextureMipmap, DoUnlock EAE,
HasPhysicsMesh / IsValid, IsDegenerate); agree_pdb 31,428, 0 new splits.

**nf494 b2 + Codex 0x00A19430 landed.** The binder units 0x00A198C0 (the anonymous datum 0x01397130; the table and registry carry the
landing hash) and 0x008508B0 (ABE self), then the Codex row GetRandomNavigablePos (RELOCATION_MATCH, genuine): agree_pdb 31,430,
0 new splits. RESERVED.tsv of pass 31 now records 0x00A19430 and 0x00C6B260 as landed.

**HP1 landed (header ports).** 2 headers (3 FACTORY opt-in lines), 8 units (26 landed rows: the 19 R3 definers now emit their shared
header bodies pick-any, plus the missile unit, whose single ReleaseMissile owner is 0x008D5790), then 12 Codex pass 31 rows. The 12
include the 11 LNK2005 rows and 0x008D5AA0, all RELOCATION_MATCH PASS and genuine. agree_pdb 31,430 -> 31,447, 0 new splits, and the
0x007BED50 split closes.

Rulings on HP1's questions (advisor, as the expert game RE):
- The three scaffolding forms are accepted (0x008D5790 grades its own leaf under strict-leaf).
- The FACTORY line edits are accepted.
- The extra pick-any copies are accepted on pk_all 0 NEQ.
- T3: the 19 port lines were retagged c31p and released alone; the nf294 / nf303 / nf326 binder lines were restored.
- The 3 remaining duplicates go to HP2, and the 0x0042D9E0 AAE fix waits for a second source.
- Items 3 and 4 go to HP2.

**NF495 landed** (b2 0x00C6B490 salFrameFloatToIntInplace; b1 the 7 binder units of CInputManager::Update; b3 5 access-only units,
15 rows, plus two table repairs that surface hidden splits at 0x00557960 / 0x013CB2F8). The wchar_t family ruling (advisor): the PDBs
spell native wchar_t `_W` and the lane builds `G`. Such rows land the PDB name in the `G` spelling, registered
best-evidence:pdb-name-wchar-mangling; the exact spelling is one flag decision, not a T3 line per row.

NF495 rulings:
- Q1: hold 0x009F57A0 until 0x009E4850 is ported (HP2 did).
- Q2 / Q4: a binding a landed object already has, but the table never recorded, is a table repair.
- Q3: a friend line in a shared header is a header edit.

**HP2 landed:** CWorld.h (SetAsPaused out-of-line opt-in), 5 units / 13 rows (CSurface::Unlock, CVolume::Unlock, SetAsPaused IAE with
its 4 copiers, the GetDef owners, the CInputEvent copy ctor), then Codex 0x00850A80 (retail_asm) and 0x009F57A0. agree_pdb 31,457,
0 new splits. HP2 rulings are in batches/2026-11-29_landing_hp2/README.md.

**NF496 landed** (b1: 0x0122A9E0, 0x005565C0, 0x00556980; b2: the SDK names salFrameIntToFloat / salFrameIntToFloatInplace with the
caller 0x00C546E0): agree_pdb 31,461, 0 new splits, and five splits close (0x013CB2F8, 0x005580B0, 0x00556810, 0x005559D0,
0x00C6B5D0). 0x00557960 is held for an Option S unit owned by 0x00557EB0. The SDK's SalFrame.obj names 0x00C6B240 `?sal_round@@YAHM@Z`
(static), a lead for the `_FtoL` duplicate.

**wchar_t ruling and plan** (advisor; NF496 pilot in pending/2026-11-29_nf496_handback/WCHAR_PILOT.md):
- The pilot: `wchar_t` with `/Zc:wchar_t`, or `__wchar_t` without it, grades MATCH on 0x00A03CB0 and gives the PDB symbol.
- The retail check: Fable.exe's 2,558 RTTI type strings and its MSVCP71 imports (char only) show no wchar_t type code in either
  spelling. The bytes cannot tell the two apart, and nothing in retail says `G`, so the end state is the flag.
  **Correction (2026-12-23, found by account C): this plan does not stand.** The owner decided on 2026-10-29 (`docs/journal/FINDINGS_LOG.md`, "Owner decision REVERSED") that wide text stays `unsigned short`, mangled `G`, without `/Zc:wchar_t`. Only the owner can change that; the plan below was never carried out.
- The plan:
  - The flag lands as one wave, gated on a full-catalog run in which bytes stay equal and symbols differ only by `G` -> `_W`.
  - Until then R495-W stands, and no per-row `__wchar_t` (it would split against binders like 0x009F57A0).

NF496 rulings:
- R496-1: Option S unit for 0x00557960.
- R496-3: the no-RTTI script vftable route, piloted on the 3 measured owners with a control.
- R496-4: access-only virtual rows by the b3 route.
- R496-5: the 30 rows with no vftable pointer are research, recorded in the triage file, not as queue lines.
- R496-6: regenerate rtti-vtables.tsv from its generator first.
- R496-7 and R496-8: accepted.

**Naming-queue plan** (owner request; advisor): `docs/pipeline/NAMING_QUEUE_PLAN.md`. Phase 0 is NF498 (measure the queue); then
streams A-G in yield order, two agents at a time, with a re-plan after four passes. The coordinator scripts (apply_records, trkcmp,
cut_oracle) are now committed.

**HP3 landed:** 3 headers, 6 units, 16 rows. CUserProfileManager's header body was right all along (RHP3-1: a mode-only copy).
FreeBuffer moved into its header, plus IsShieldActive, the CWorldMap protected trio and UpdateFogColour. agree_pdb 31,473, 0 new
splits once 0x00507C30's three table lines were rewitnessed. bgtree_private is held: 0x00BF8810 has never matched (FINDINGS_LOG).

**NF497 landed** (8 rows, 5 addresses closed); b4, the R496-3 pilot, is held (R497-2). The plan was rewritten to cover the whole queue
(owner request): end states, packages, phases, lanes, stop rules, budget.

**NF498 (Phase 0) measured the queue** (pending/2026-11-29_nf498_handback/).
- **Partition:** twelve streams sum to the 21,499 open addresses. The plan's package table is now these streams.
- **Scripted-ready:** about 1,750 member renames (1,244 split_fixable, 508 RTTI), not 3,500.
- **T1:** only 60 are ready. The other T1 addresses sit behind T3 port lines or held binders.
- **Stale T3 lines:** 408.
- **The 485-address shared name** is `_$E1`, the per-TU dynamic initializer, and is correct.
- **Committed rtti-vtables.tsv:** byte-identical to its generator's output. The tracker does not read it. The full slot list (74,922
  slots) is what the slot checks need.
- **Landed:** one Leaf row, 0x00C6BE60. It is re-based as a one-source SDK name (R498-6). 0 new splits.
- **Rulings R498-1..10** (advisor; in BRIEF_NF_BATCH.md):
  - toolchain stubs get no Leaf lines; the tracker reads their claim line;
  - `_$E<n>` counts as done only when its datum is agree_pdb;
  - fold multi-PDB pairs only after compiling every pair;
  - close the 304 binder T3 lines after a mechanical check;
  - the stand-in pattern is anchored to the row's own address.
- **Coordinator to-do:** the four tracker rules go in one `tools:` commit with a per-rule trkcmp.
- **NF499** launched: the member-rename generator pilot, the T1-ready wave, and vftable-unit evidence for the 917 deleting destructors.

**R498 tracker rules landed** (`naming_status.py`, `NAMING_R498` selects them; default all). Each rule was run alone against an all-off
baseline at the same commit; 0 new splits each and combined.

| Rule | Movement |
|---|---|
| R498-2 `_$E<n>` with a proven datum | 78 standin -> agree_std. NF498's name-level count was 382; the datum-address gate keeps the rest open. Control: 0x01219EB0 (stand-in datum) and 0x01219E90 (no datum line) stay standin; 0x01219EC0 (datum 0x013B7D54 agree_pdb) closes |
| R498-3 toolchain claim symbols | unmeasured 102 -> 17: agree_pdb +3, agree_std +74, agree_unverified +6, standin +2 (the two `_timeSetEvent@20` thunks, which R498-4 clears) |
| R498-4 one-slot import thunks | 0 alone; with R498-3 it keeps 0x00CB0C10 / 0x00F3FE0A (one IAT slot, 0x014404A4) out of the shared-name rule |
| R498-9 address-anchored stand-ins | 45 -> standin: 42 agree_unverified and 3 agree_std. The 3 are `??_G` / `??1` names on classes named after an address (`CCountedDataOwner005e0de0`); the ruling expected only agree_unverified to move, but these are stand-ins too, so they move |

- **Combined:** agree_pdb 31,481, agree_std 5,223, agree_unverified 3,993, standin 8,557, unmeasured 17.
- **Done:** 57.17% (was 56.93%).
- **R498-8:** the 304 stale binder T3 lines are closed. Every address they name is absent from OPEN.tsv; the lines are kept in `naming/T3_CLOSED_R498.tsv`. The queue is now 3,636 lines. Tracker: 0 new splits.

**HP4 landed: 3 units, 6 rows.** The batch README is `batches/2026-11-29_landing_hp4/README.md`.
- **The units:**
  - 0x0042D9E0 is the private CDefClassBase ctor.
  - The CScriptGameResourceObjectBase trio moves MakeOne into an anonymous namespace.
  - 0x004FE2A0 goes protected via a new CWorldMap.h opt-in, and its binder table line was rewitnessed.
- **Tracker:** 0 new splits; agree_pdb 31,483.
- **NF491's header-edit lines:** 0x00540320 is closed by its R495-W registry line. The other 8 carry HP3's blockers.
- **Held:**
  - 0x00BF8810 (RHP4-1): a DIFFER row never replaces a landed row; it is byte-matching work, outside naming.
  - The CSurface pair and the friend units go to HP5.
- **CVolume.h** is landed separately, after the nine-row check (RHP4-4).
- **Correction to R498-10** (advisor): some landed rows genuinely lack retail code, so the README's landed total includes rows the lane
  has never matched (FINDINGS_LOG).
- **CVolume.h landed** (6 rows). The nine rows that model CVolume locally keep their land grade (vland before / after). Only strict flips them to HEADER_POLICY, and they are HP5's first item. The landed tree links clean: 20 objects, 0 duplicates. 0x00A67A20 is relabelled DrawBox. HP5 launched (CVolume rows, CSurface pair, made-up-class headers, friend units).

**NF499 landed: 42 rows** (9 T1 access binders, 33 `X::Alloc` rows); agree_pdb 31,525, 0 new splits.
- **The generator:** `pending/2026-11-29_nf499_handback/tools/gen499.py` (extends unit_fix). Its pilot landed 8%.
- **Measured projection:** about 63 of the 1,244 member renames, not 1,244 (R499-7).
- **Held at landing:** 30 alloc rows (R499-2). Each row's own constructor call is spelled with the stand-in parameter type, not the
  constructor's self. There is no table line for that call, so neither the census nor the tracker could see it. GOTCHAS line added.
- **VTABLE_UNIT evidence:** the deleting destructor grades MATCH as an Option S member of the constructor's TU; the R499-6 pilot goes to
  NF500.
- **Plan:** the budget is now measured, about 70 addresses a pass and about 280 passes, not 200.
- **Hygiene:** a stray, untracked, empty `D:\Documents\FableTLC` folder was removed, and `crawl/rtti.py` now defaults ROOT to the repo.
- **NF500** launched.

**HP5 landed: 3 units, 34 rows.**
- **The units:** CVolume.h's nine rows are ported, two selves respelled; the CSurface Lock pair is settled, its gap being the
  C2DExtentsI opt-in; and 22 CScriptThing slots are regenerated with no header edit.
- **Tracker:** agree_pdb 31,549; rtti_identified 2,280; 0 new splits.
- **New coordinator gates** (advisor), run on the landed tree:
  - the `??_7` definer set is the same HEAD v new;
  - the R499-2 callee check finds no bad spelling.
- **Correction to the plan:** the "755 made-up-class addresses" are 877 over 445 classes, under two per class. That is row regeneration,
  not header work (RHP5-7).
- **HP6** launched: the made-up-class rows by generator, then HP5's open rows and the friend units.
- **Variable-path `rm`:** HP4 and HP5 each ran one (HP5's executed on a nonexistent path), and I used a `find -exec rm -r` on
  `__pycache__` when filing NF499. Briefs now forbid it in bold.
- **R500-4, the `??_E` / `??_G` alias in pdb_names():** 46 `??_G` selves agree_std -> agree_pdb (their `??_E` twin is in a PDB set). Nothing else moves; SHARED_PDB.tsv is unchanged (202 lines); 0 new splits. agree_pdb 31,549 -> 31,595.

**NF500 landed: 38 rows.**
- **What landed:** 4 deleting-destructor units, each an Option S member of its constructor's TU (R499-6), and NF499's 30 held alloc
  rows with their constructor declaration respelled (R500-5).
- **Tracker:** exactly 34 to agree_pdb; 0 new splits; agree_pdb 31,629.
- **Measured routes:**
  - the vtunit route lands 4 of ~104 constructor-adjacent classes;
  - gen499 generates 0 of 275 stream-B renames.
- **Debt file:** `naming/DEBT_BY_CLASS.tsv` now holds the recorded debt by class (R499-4 casts, R500-1 / R500-2 copies, strict
  HEADER_POLICY rows). It is the header lane's backlog.
- **NF501** launched: the table-witness pass, the 0x00A01C10 fold pilot, and the vtunit follow-ups.

**HP6 landed: 18 rows and the CSurface guard.** agree_pdb 31,646; 0 new splits. HP6's made-up-class generator is exhausted at 15 of 855
(pilot 10%).

**Plan re-rank** (advisor; overdue: six passes since the plan, and its rule says four).
- **Four generators measured:** gen499 63 of 1,244; vtunit 4 of ~104; stream B 0 of 275; made-up-class 15 of 855. None passed 5%.
- **Where today's yield came from:** the R498 tracker rules put about 150 addresses in done with no row edited, and the R500-4 alias 46
  more.
- **Naming pass rate:** two naming passes closed 42 + 34, about 38 a pass.
- **The common blocker:** the hold reasons all point at rows' local class models:
  - NF499's 226 "retype, no route";
  - NF500's 144 base-clause / vptr declines;
  - HP6's 258 local models and 204 missing declarations.
- **Change:** the header lane's standing order becomes scripted local-model ports. HP7 launched on that.
- **New coordinator tool:** `coordinator/defcheck.py`, for `??_7` definers and the R499-2 callee check, with a planted control.
- **R501-3 fold list landed:** `rebuild/oracles/fold_list.tsv` (0x00A01C10). The two PDB-named bodies compile to the same 52 bytes and relocations and both grade at 0x00A01C10. Exactly one move: split_pdb_multi -> split_fixable (T1); the control (patch with no list) moves nothing.
- **R501-1 sidecar landed:** `rebuild/oracles/datum_witnesses.tsv` (28 lines, NF501 w2). The tracker reads each covered `_$E` row's datums from it and checks each row's hash. Exactly the 28 close (standin -> agree_std). Planted controls: a stand-in datum line (0x012245F0), a wrong symbol (0x01219F00) and a stale hash (0x01219FE0) each keep their row open, and nothing else moves.
- **NF501 table lines landed** (79 `add`, w1 + w3). 42 addresses change; agree_pdb falls by 17. These are splits the table hid. All
  34 split-surfacing pairs were reproduced by compiling their witness rows; the change list equals NF501's address for address.
  README: `batches/2026-11-29_landing_nf501_tables/`.
- **The done figure is overstated.** In a 1,000-row sample, 27 addresses counted as agreed are really split, 17 of them agree_pdb.
  Scaled, that is up to about 1,500 (an upper bound). No corrected percentage is published until the blind spot's predictors are read.

**HP7 landed: 74 rows and 8 add-only declaration blocks.**
- **Tracker:** 38 to agree_pdb and 4 narrowed; 0 new splits. It equals HP7's dry run, address for address, minus the held rows.
- **The landed set, re-measured:** vland 74 / 74; link 0 duplicates. The three census rows HP7 could not compile bind no HP7 target.
- **The port generator:** 12% on the pilot, a ceiling near 30 of 252. Declarations gave 10 of 204.

**Plan sections 4 and 5 rewritten** (advisor). The phases are no longer generator waves:
- A: tracker-side closes;
- B: header health (HP8);
- C: anchored identity routes (NF502);
- D: the witness pass;
- E: the global waves.

**Today's measured rate:** about 30 addresses a pass, so about 700 passes for the open queue. That is today's rate, not a forecast.

**HP8** launched: header health first.

**NF502 landed** (rulings R502-1..7; hand-back in `pending/2026-11-29_nf502_handback/`).
- **Scope route pilot:** 8 rows land (`batches/2026-11-29_landing_nf502_p1/`), exactly 8 split_fixable -> agree_pdb. 0x00AC85D0 is
  held because its NEQ pick-any copy (0x009D2A40) is leaf-referenced (R502-2). 8 Module relabels; 6 strict rows booked as debt.
- **The research holds file starts:** `pending/2026-11-29_research/HOLDS.tsv` holds 0x00AC85D0, the 3 flatten rows waiting on the
  object-order gate (R499-3a), and NF502's scope sub-shapes with their routes.
- **The initializer anchor** (`rebuild/oracles/einit_anchors.tsv`) closes exactly 15 file-static `_$E` rows. A wrong-object control stays
  open. New admission check `coordinator/anchor_witness.py`: each object defines exactly one file-static datum, and it is the line's
  `_X`; a second-datum control fails it.
- **The chain rule** (`rebuild/oracles/einit_thunks.tsv`) closes exactly 2. The list carries only the 2 re-derived rows; each further
  line needs its own re-derivation. A stand-in-thunk control stays open.
- **Records:** 120 registered best guesses (74 GameCODA SDK, 46 wchar_t `G` forms); exactly those move to agree_descriptive.
  0x0122ED70 `__real@0000000000000000` was left out: a compiler constant needs its own rule.
- **R501-6 count:** 626 agree_std names sit outside std scope: 236 `??_7`, 150 `??_G`, 7 `??_9`, and 233 others, mostly library-proven
  DirectShow base-class members.
- **Coordinator error, fixed:** a `mv` to /dev/null replaced the device with a plain file for about a minute. It was restored with
  mknod; GOTCHAS has the line.
- **Status:** done 57.45% (agree_pdb 31,675, agree_std 5,213 of 64,204); agree_descriptive 2,139.
- **Running:** NF503 (stand-in atexit thunks as `_$E<n>` selves, the fold tool, the 40 scope rows, letter-only names, the blind-spot
  read) and HP8.

**HP8 landed** (rulings RHP8-1..8; hand-back in `pending/2026-11-29_hp8_handback/`).
- **Header health:** 41 engine headers compile alone, through add-only "contract default" blocks gated on each header's branch macro. The
  sweep moves only 8 of 558 failures because most failures are branch contracts. On HP7's 69 HEADER_ALONE_FAILS rows, gen_port's own
  probe went from 0 to 50.
- **Rows:** 16 land (`batches/2026-11-29_landing_hp8_haf_port/`): 14 to agree_pdb, 3 narrowed, 0 new splits. One stale table line was
  deleted (0x00907670's old witness for 0x01375550).
- **Held under RHP8-3:** CTCStealth.h and CTCTavernGameCardBase.h, gated on a macro their own text never tests, and their rows
  0x00747020 / 0x008F09C0.
- **The coordinator's equiv:** a token planted in every one of the 41 headers flags 2,404 of the 2,643 closure rows. The other 239 take
  an edited header only on a branch they do not use, checked by preprocessing.
- **Q6 definer link:** 63 objects, 0 duplicates; a planted copy adds 1.
- **Item 2 (77 virtuals):** none generated. 58 classes lack slots in their header; the macro is `FABLE_RETAIL_<CLASS>_VIRTUALS` (RHP8-4).
- **Item 4:** 0x004AAAF0 / 0x004AAB30 stay held until the three rows with NEQ copies are ported.
- **NF503 told:** the chain list landed with 2 lines, and each new line needs its re-derivation; the R502-2 hold rule.
- **HP9 launched:** re-measure gen_port over the whole local-model pool first. That number decides whether header health continues.

**NF503 landed** (rulings R503-1..7; hand-back in `pending/2026-11-29_nf503_handback/`).
- **R503-6 first, in its own commit:** the three hash-keyed lists hash a thin row together with the files it includes
  (`naming_status.row_sha1`). At HEAD nothing moved.
- **t1 + t2:** 5 initializer / thunk pairs as Option S units.
  - 3 thunks, 3 initializers and 3 datums close, and 2 datums narrow. That is NF503's dry run, address for address.
  - With NF503's thin-only sidecar hashes (the control), the 6 rows stay open.
  - The datum census, compiled over 39 rows, found 0x00AEB6D0 and 0x00AEB8C0 binding the stand-in `g_ParticleEmitterDatabase` beside the
    0x00AEB850 NF503 named. They went to NF504.
- **s1:** 20 scope rows, exactly 20 to agree_pdb; 19 strict and 3 RHP6-4 lines booked as debt.
- **Fold tool:** 0 of 44, spent. The landed 0x00A01C10 line passes R503-4: neither name is claimed elsewhere.
- **Anchor read:** 0x0122A740 is GAP_IN_RUN (order-only), so the 15 landed anchors stand.
- **Witness pass started:** NF503's predictor group (restart-era source, 1-2 witness lines, stand-in text) is 4,092 of 57,422 landed
  rows (sample hit rate 39%). It runs in 9 chunks under COORD locks (`$S/r29/wpass/drive.sh`); the lines land by NF501's procedure.
- **Agents:** NF504 launched (letters pilot, 0x00E81A60 / 0x00AF0710, thunk follow-ups, the anchored file-static thunks). HP9 was sent
  the virtual-letter counts and the CParticleEmitter branch.

**HP9 landed** (rulings RHP9-1..7; hand-back in `pending/2026-11-29_hp9_handback/`).
- **The measurement:** with HP8's headers, the local-model pool's ceiling went from about 30 to 53 of 252. Every generator-OK row was a
  known hold. What blocks rows now is row-level clang failures (51) and field maps (61), not headers (38). Header-alone work stops as a
  stream.
- **Rows:** 15 land. hp9_port has 8; hp9_cst_killedby has 7, and every MsgIsKilledBy copy at 0x004AAAF0 is EQ, so the self lands.
  Exactly 9 move to agree_pdb, with 0 narrowed.
  - The three namers HP9 could not compile under clang were compiled under VC7.1 and hold no copy.
  - The unit's 7 T3 lines were pulled and restored byte-identical.
- **Headers:** C3DAnimFileSequenceChunk.h's gate fix and CParticleEmitter.h's NParticleEngine opt-in landed (equiv 0 of 64; planted
  token 64 of 64). CTCStealth.h and CTCTavernGameCardBase.h wait for RHP9-2's bare-include test (HP10).
- **Locks:** HP9 held 512, all released. None of the witness pass's finished chunks had skipped a row; the 10 group rows HP9 held fall in
  later chunks. New rule: a compile-only census takes no lock.
- **HP10 launched:** slot lists base first (0x00B6CA20, then five bases), the two RHP9-2 headers, one bounded gen_port item, small items.

**NF504 landed** (rulings R504-1..10; hand-back in `pending/2026-11-29_nf504_handback/`). The advisor timed out once and answered on
the retry. Per batch, each compared with the one before:
- **c1:** catalog only. 0x01224070 also gets a comment-only `// Leaf: _$E1` line, because recheck reads the leaf after the last `::`.
  Its einit_thunks hash is renewed. 0 moves.
- **tp:** 6 template-static thunk units; exactly -1, 0x013CA818, surfaced by the R504-10 hand line after its two binders were compiled.
  Each datum still has stand-in binders, so none of the units closes yet (NF505 item 2).
- **d1:** 0x009BD910 needed its edited test copied by hand, because land_scripted copies rows only. Exactly +6. nf298's conditional
  delete is answered (compiled), so that line closes.
- **hs:** gen502's scope route (the rows never include CParticleEmitter.h); +4.
- **i1:** identity CheckForRod / CheckForFish on object order plus body content; +2.
- **i2:** a registered best guess; 0 moves, because another instantiation folds at that address.
- **Letters:** the access route lands 0 of 64; 261 of the 305 virtual-only rows are respells (NF505 item 1).
- **Not landed:** NF504's tracker rule `anchor_thunk504.py` waits for its first rows (R504-7, NF505 item 3).

**HP10 landed** (`batches/2026-11-29_landing_hp10_{celr,rhp92,swizzle,5ee24b}/`, rulings RHP10-1..9): 7 rows, 4 headers.
- **Slot lists, base first:** the five top bases (and CScriptThing) already declare their whole retail list under an existing macro
  set. So "base first" was a proof, not an edit (RHP10-1), and the next work is derived-class headers, which are generated flat
  (RHP10-2, HP11).
- **0x00B6CA20:** lands on an override-list opt-in. I first asked for the class's own `??_7` table, but VC7.1 emits it only where the
  ctor or dtor is defined, so the instrument is a destructor-only probe class (RHP10-7). Rerun on today's tree:
  - with the header: 13 of 13 slots retail;
  - at HEAD: slots 1, 3, 4 and 9 DIFF;
  - control (one override dropped): only that slot DIFF.
- **0x00747020 / 0x008F09C0:** land on HP9's guard-gated blocks, and the rival binder 0x00664CB0 is respelled. Its table line is a
  delete, because the PDB spelling already holds the pair.
- **The Swizzle twins:** identical 3-byte bodies, so object order is the only source. The bracket is half-landed (0x009F2E70 is still
  a stand-in), so they are registered best guesses (RHP10-8).
- **Tracker:** exactly 4 to agree_pdb and 2 to agree_descriptive.
- **land_scripted:** it wants `head/payload.json`, and HP10's run dirs carry `orig/` instead. I built the payload from `orig/` after an
  equality check (RHP10-9).
- **Held:** 0x00DA7830 and 0x004AAB30 (R502-2; HP11 item 3).
- **The witness pass** finished all 9 chunks during the landing; next is its tenth chunk, then the stale reruns and one derive.

**Witness pass landed** (`batches/2026-11-29_landing_wpass_tables/`): 139 table lines.
- All 4,092 rows of NF503's predicted group were compiled, and 142 lines derived. They reproduce from a fresh compile of their 123
  witnesses.
- 3 lines are held: untracked non-RTTI targets under `??_7` names that RTTI does not know. The tracker would have counted them done on
  a borrowed name.
- agree_pdb goes 31,732 -> 31,707. All 77 movers are targets of the lines, and the 5 new tracked addresses are exactly the kept
  untracked targets.
- 20 symbols now bind two addresses. They are classified in MULTI_TARGET.tsv as the follow-up list (witness rows borrowing a name).
- The hit rate was 9.8% against the sample's 39%, so the predictor missed four-fold and the pass stops.
- The witness tool only compiles a row's default flags (0x005BC0D3 needs `["s"]`) and skips rows that fail clang (9).

**NF505 landed** (`batches/2026-11-29_landing_nf505_{s1,v1,v2,hs,b2,t3,e1,rewitness}/`, rulings R505-1..6): 98 tracker moves.
- **Virtual letters, S1 / V1 / V2 (46 rows):** agree_unverified -> agree_pdb. NF505's generator fixes reached 46 of 50 (92%), so the
  route scales (NF506 item 1).
- **HS (0x00AEE940):** split_fixable -> agree_pdb, plus its catalog relabel. land_scripted does not apply catalog lines.
- **Re-witness of the 47:** all 49 of their table lines reproduce. 4 bindings the table never had go in (NF505's F505-7 plus one),
  and they surface 2 splits.
- **B2 (0x00404440, 0x0042E3CE):** NF505's census was scoped to 22 sources, so the coordinator ran an unscoped one over 258 compiled
  rows. No other definer and no other old-spelling binder. 0x013CA818 -> agree_pdb; NF504 tp's 0x01224090 / 0x0122A740 -> agree_std.
  nf340 was pulled for the run and restored byte-identical.
- **T3:** 15 atexit thunks as Option S thin rows, plus the `anch_th` tracker rule, which closes a thunk through its owner's anchor.
  - The coordinator re-derived the 15 thunk addresses from the owners' compiled `push offset _$E2` relocations (15 of 15, the same as
    NF505).
  - Rule alone 0 moves; with the rows exactly 15; a removed anchor reverts exactly its owner and thunk.
  - 30 catalog labels go to their PDB proc names, through a tab-safe script, since the names carry quotes and backticks.
- **E1 (0x00B7F0F0):** the derived-rename proof (R505-2). The three static renames are exact substring swaps with storage, section and
  value unchanged. 1 move.
- **Held:**
  - F2 (R505-4, NF506 item 3);
  - 3 layout holds (F505-3);
  - 0x00852160 (F505-4);
  - all in HOLDS.tsv.
- **0x00AEDDC0 (HS2, R505-3):** an unscoped census of 61 compiled rows: no old-spelling binder outside the row and no second definer
  of the new spelling. Strict PASS, pk 0 NEQ at HEAD and new. Catalog relabel; 1 move. `IsEmitter2D` is booked as debt.

**HP11 landed** (`batches/2026-11-29_landing_hp11_{headers,cgst,msgishitby}/`, rulings RHP11-1..6): 3 headers, 30 rows, 28 moves.
- **Headers:** gen_virtuals.py wrote three derived-class override lists with no hand edit: CGameScriptThing 79 of 79 slots,
  CCombatSequenceGeneric 20 of 20, CScriptGameResourceObjectScriptedThing 31 of 31. The coordinator reran each probe on today's tree,
  and each dropped override flips its slot alone. equiv: 0 of 79 includers differ; the token flags 79 of 79.
- **CGST:** port_cgst.py moved 30 rows onto the list. HP11 had run no pk on the 10 strict-debt rows, so the coordinator ran it after
  landing. 3 objects carry leaf-referenced NEQ strong copies (GetEvent stubs, IS_THING_ALIVE): those rows were reverted and held
  (R502-2), and 0x008D0FB0's relabel was withdrawn. 27 land, exactly 27 moves.
- **MsgIsHitBy unit:** a census of all 257 namers, then 0x00DA7830 + 0x00F09950 + the self 0x004AAB30. The leaf-referenced IsAlive
  copy is now EQ, which clears HP10's R502-2 hold. 1 move.
- **Launched HP12:** the 8 CGST out-of-shape rows, CCombatSequenceGeneric's and the third class's rows, 0x009F2E70 as Option S on
  0x009F2E20, and CPlayerGui's MiniMap rows. Its 13 CPlayerGui rows do not overlap NF506's 20 binders of 0x013B8790.

**NF506 landed** (`batches/2026-11-29_landing_nf506_{v3,v4,d1,d2,f2,pkall,rewitness}/`, rulings R506-1..4): net 76 tracker moves.
- **V3 / V4 (84 virtual letters):** exactly 84 agree_unverified -> agree_pdb. The scale-up rate was 88 of 94 (94%).
- **pk retro-check (R506-4):** NF506 found that pkgate438 read the wrong HEAD function after a rename. So pk_all ran on all 133
  self-changed letter rows' landed objects (NF505 + NF506). 12 strict-debt rows carry leaf-referenced NEQ copies, all present at HEAD
  too: GetSubDef instantiations, `CPersistTraits<float>::TransferIn`, IS_THING_ALIVE, insert_unique, Rotate. They are reverted and
  held (R502-2): -12.
- I parked V3 / V4 out of the tree while pk ran. The advisor reversed that, because NF507 reads the tree. They went back in before
  the commit, and NF507 was told twice.
- **D1:** 0x00436FB0 closes 0x013BA854 and its template-static unit (+3). **D2:** 7 binders narrow two singleton datums (0). The T3
  lines were pulled and restored, and the datum_witnesses hashes rechecked.
- **Re-witness (85 rows):** 98 lines reproduce. F506-3's 3 lines go in, surfacing 3 splits and a GetHorizontalFOV name bound at two
  addresses (follow-up).
- **F2:** 0x00B7EEC0 lands as a thin row on its FORCEINLINE definer, with s_unit_check's inline-member rule. The rule leaves today's
  baseline unchanged, reports UNCHK without `--objdir`, and a planted Leaf fails (+1). 0x00B7F3B0 holds (R506-1b).
- **Held:** V5 (class-scoped census, NF507), F3 (storage class, NF507), the 4 CTCPhysicsBase rows (HP13 item 4).

**HP12 landed** (`batches/2026-11-29_landing_hp12_{cgst,csurface,celr_render}/`, rulings RHP12-1..5): 8 rows, 6 moves.
- 5 of HP11's out-of-shape CGameScriptThing rows land.
- The CSurface Option S unit: 0x009F2E20 owns 0x009F2E70's PDB `??4CSurface`. It stays split by its binder 0x0082CD00, so the Swizzle
  twins' descriptive lines stay (RHP12-1).
- 0x00B6B0B0's slot-4 Render override lands.
- The csurface plant's +1 instead of +2 is accepted, because HEAD's link output shows the duplicate already there (RHP12-5).
- s_unit_check: 241 units, as stated. pk on all 8 objects: 0 NEQ.
- **Held:** 3 CGST return-retype rows, which need the GetScriptThing unit (HP13 item 3).
- HP13 runs CCombatSequenceDef (its Ego_r layout exists, so the header is generated, RHP12-2), the MiniMap route, the GetScriptThing
  unit, CTCPhysicsBase's slot list and small items.

**HP13 landed** (`batches/2026-11-29_landing_hp13_{csd,b60,ccsg,minimap,small}/`, rulings RHP13-1 / RHP13-2): 21 rows, 14 moves.
- **Header commit:**
  - the new engine/CCombatSequenceDef.h, generated in a sandbox with a retail branch;
  - two add-only declaration blocks (CDrawMiniMap.h, CPlayerGui.h);
  - the 7 rows that modelled the class locally, whose objects are identical to HEAD.
  
  equiv_check: 0 of 200 rows differ, and the tokens flag 200 of 200. The strict scan shows 0 flips; 4 HEADER_POLICY rows gain one
  warning and go to debt (RHP13-1). 0x008B0B60 lands with its object identical (RHP13-2). 0 moves.
- **Units:** the 7 CCombatSequenceGeneric rows, two MiniMap units (CATALOG lines first), 0x0082CD00, and the celr `??_7` definers.
  With 0x0082CD00, the Swizzle twins' descriptive lines are removed and T3 nf303 closes. Exactly the 14 moves HP13's dump stated.
- **A sandbox symlink wrote into the repo** (`.github/.github`, HP14 building its root). It was removed and HP14 was told; nothing
  else was found.

**NF507 landed** (`batches/2026-11-29_landing_nf507_{q1,v5,p3,rewitness}/`, rulings R507-1..4): 7 rows, 9 moves.
- **Q1:** two Q -> U caller units, one of them carrying two selves (R507-1).
- **V5:** two letters, with their class census.
- **P3:** the CConsole PClass reader. 0x00414C90 is in its definer link.
- **Re-witness:** 1 table line added (F507-7). The GetPItem stand-in line is not added.
- agree_pdb is 31,868.

**self_symbols.tsv (F507-3):**
- land_scripted now writes each landed row's line from its own grade.
- The 28 batches since NF504 were backfilled from their recheck logs: 193 lines. Skipped: rows reverted after landing, and WINS lines
  that name a short Leaf (the first pass wrote those and moved 0x00664CB0 until fixed).
- Tracker with the backfill: 0 moves.

**pk_all leaf finding:**
- Without `--leaf`, pk_all grades the largest function in the object. 0x009BCF70 / 0x009BCFC0 read `Reset` and showed a false
  leaf-referenced copy.
- With each row's own leaf, the 18-row pass is clean. The 12 R506-4 reverts, HP11's 3 CGST holds and 0x008B0B60 were rechecked and
  all still hold.
- Both agents were told; GOTCHAS has the line.

**Agents:**
- NF508 runs the grouped census (R507-3), the tavern unit, V5_hold, P3-shape datums, a destructor pilot, `vorbis_ftoi` and 0x00B7F3B0.
- HP14 runs CTCPhysicsBase's slot list, the engine/CThing.h route for 0x004C7E50, the MiniMap rest and the 4 CCombatSequenceDef debt
  rows.
- agree_pdb is 31,882.

**HP14 landed** (`batches/2026-11-29_landing_hp14_{header,units}/`, rulings RHP14-1..5): 8 rows, 9 moves; agree_pdb 31,891.
- **Header:** `FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS` gives CTCPhysicsBase's flat view the retail slot list over the polymorphic CTCBase
  (97 of 97 slots retail). It is a body change, proven:
  - equiv 0 of 782 rows;
  - the token flags 756 rows directly, 11 through their tests, and 15 do not reach it because they define none of the retail branches;
  - the 80 declarations are character-identical to the retail branch's.
- **Units:** NF506's four V3_hold letters land, and with 0x00724F80 the split at 0x00724010 closes (T3 nf372). MiniMap unit 3 lands 4
  rows; one of its table adds was already in the table with another witness.
- **Not landed:** item 2 (GetScriptThing) is held. 0x008A7D60's own stand-in copy is NEQ and leaf-referenced; the other rows collide on
  local component-map models. Item 4 (the CCombatSequenceDef debt rows) is not done.
- **HP15 launched:**
  1. the 4 CCombatSequenceDef rows;
  2. the R502-2 copies grouped by shared stub (`batches/2026-11-29_research_r502_copies/`, with pk_all `--leaf` runs of the 16 held
     rows);
  3. the MiniMap rest;
  4. 0x007232E0's direct call to 0x006B0780.
- **For the next naming brief (NF509):** the held letter rows in LETTERS.md that derive from CTCPhysicsBase are now script work under
  the new opt-in.

**NF508 landed** (`batches/2026-11-29_landing_nf508_{tav,v6,p4}/`, rulings R508-1..5): 8 rows, 2 moves; agree_pdb 31,893.
- **Census:** the sound-list census (R508-2) cut the tavern class's 9,429-row census to 293 rows (about 15 minutes). The control on the
  246-row V5 set matched exactly.
- **TAV:** 0x005EA010 with its five callers. **V6:** 0x008EA220. **P4:** the CDriveManager PClass reader; its table line was
  re-witnessed and the datum stays split. T3 nf297 was pulled and restored.
- **Held:**
  - 0x007498E0: its own stand-in GetDef copy (R502-2; HP16).
  - The destructor pilot 0x009D5EE0: D-e, which becomes an Option S unit (R508-4; NF509 item 2).
  - 0x009A60D0: it needs a header-lane Reset body.
- **pk leaf audit (R508-5):** every saved pk TSV was checked. 6 landed rows had been judged on a wrong leaf; rerun with `--leaf`, all
  are clean (`batches/2026-11-29_research_r502_copies/leaf_audit/`).
- **NF509 launched:** 0x00B7F3B0 first, then the 0x009D5EE0 Option S destructor unit, the CTCPhysicsBase-derived held letters (if five
  or more), and the vorbis_ftoi static unit.

**HP15 landed** (`batches/2026-11-29_landing_hp15_{header,units}/`, rulings RHP15-1..6): 12 rows, 8 moves; agree_pdb 31,900.
- **Headers:** CPlayerGui.h's HP13_DECLS gains four declarations, and three drawer headers get new HP15_DECLS blocks. The equiv check
  shows exactly the two rows that define HP13_DECLS differing, and both are object-identical. Rule from now on: new declarations go in a
  new opt-in (RHP15-6).
- **CCombatSequenceDef:** the last four local-model rows are ported. No landed row carries a CCombatSequenceDef warning now, and that
  debt line is removed. 0x00461DA1's FableWin-only vector `operator=` gets its descriptive line (RHP15-1).
- **R502-2:** the IS_THING_ALIVE family (2 rows) is EQ and lands. The GetSubDef family (6) holds: a declaration-only stand-in turns the
  leaf DIFFER. Route 2 goes to HP16 as a one-row pilot.
- **Other units:** MiniMap unit 4 (5 rows), and 0x007232E0's qualified base call (0x006B0780 narrows to 2 spellings).
- **HP16 launched**, three items:
  1. 0x00724010's BaseOnCreate, which closes 0x006B0780;
  2. MiniMap 0x00437800 / 0x00437930;
  3. a GetSubDef route-2 pilot.

**NF509 landed** (`batches/2026-11-29_landing_nf509_os1/`, `_nf509_d8s/` points there; rulings R509-1..3): 4 rows in 2 Option S units, 0 held;
agree_pdb 31,900.
- **OS1:** 0x00B751F0's `vector<CPreTransposedBoneMatrix>::resize` copy goes NEQ -> EQ through the STLport out-of-line opt-in, and
  0x00B7F3B0 lands as its thin row.
- **D8S:** the CLoadingMemoryFailureHandler destructor unit (owner 0x009D5EE0, `??_G` thin row 0x009D8140), with the slot-1 completion.
  The ctor 0x009D5EB0 still emits a 1-slot stand-in `??_7` (R509-3; NF510 item 2).
- **Letters:** none are left. The four CTCPhysicsBase-derived held letters were already landed by HP14.
- **vorbis_ftoi:** the lsp.c side stays external. NF510 takes the vorbisfile half (R509-1).
- **0x00B7EEC0** (NF506's F2 thin row, which landed without `kind` S): regraded under strict leaf at HEAD, RELOCATION_MATCH, and
  s_unit_check now reads 243 / 0 failed / 0 unchecked. No other S member from 2026-11-28/29 lacks a strict grade.
- **One-set audit** (`audits/2026-11-29_oneset_agree_pdb/`): 9,514 agree_pdb selves have a spelling in one PDB set only, about 4,830 of
  them without a binding another row witnesses. Whether those need descriptive lines is the owner's call. Until then the per-landing rule
  (RHP15-1 / R509-2) is suspended and no lines are added in bulk.
- **NF510 launched** (beside HP16):
  1. 0x013CAA28's last three binders;
  2. the 0x009D5EB0 ctor port and a destructor prescreen;
  3. the vorbisfile half of vorbis_ftoi.

**HP16 landed** (`batches/2026-11-29_landing_hp16_{ctcps,minimap2}/`, rulings RHP16-1..4): 3 rows, agree_pdb 31,900 -> 31,902.
- **Headers:** three add-only HP16_DECLS opt-ins (CTCPhysicsBase, CPlayerGui, CDrawGuildSeal). No HEAD row defines them.
- **Rows:** 0x00724010 calls `CTCPhysicsBase::OnCreate()` qualified, so 0x006B0780 closes and so does its nf303 T3 line. MiniMap unit 2
  closes 0x00437930 and narrows 0x00437800 to 2 spellings.
- **Held:** the GetSubDef route-2 pilot (0x007275C0). The only difference is the Entries loop bound: the header's unsigned `size()`
  against HEAD's signed local one. RHP16-3 allows one retry with the signed accessors.
- **Rulings:**
  - RHP16-1: a slot call uses the slot's landed self name.
  - RHP16-2: CDrawStatUpdates goes on the retail-sized CDrawBase with pinned offsets, not hand-written offsets.
  - RHP16-4: the `??_7` gate's minimum.
- **HP17 launched** (beside NF510):
  1. the pilot retry;
  2. `CPersistTraits<float>::TransferIn`;
  3. the CDrawStatUpdates header.

**NF510 landed** (`batches/2026-11-29_landing_nf510_{p5,c3,f3v}/`, rulings R510-1..6): 9 rows, 0 held; agree_pdb stays 31,902.
- **P5:** 0x013CAA28's three g_pDriveManager binders read `PClass`, and the stand-in table line is deleted. The datum narrows 3 -> 2
  and does not close: 0x009A60D0 and the unrecorded binder 0x0049E740 still bind `g_DriveManager`.
- **C3:** the CLoadingMemoryFailureHandler ctor 0x009D5EB0 joins the D8S destructor unit as a second thin row. Its `??_7` is now retail.
  The owner's NOADDR CRetailArray ctor copy is booked as class debt.
- **F3V:** vorbisfile's vorbis_ftoi is static in ov_read / ov_read_float, and 0x00C89BE0 is ov_read's thin row (`_FtoL@8` is gone).
  The lsp.c copy stays external.
  - The coordinator restored the thin row's `// Retail-asm:` line, which purity needs.
  - The 00c89be0 row driver is retired (R510-2). portable_twins_check is otherwise unchanged; its one failure, 00b98e10, is the known
    one in FINDINGS_LOG.
- **Tools:** s_unit_check reads `extern "C" { }` blocks (0e4ec501ec). The file-statics tracker rule is filed in the F3V batch, not
  applied (R510-5).
- **F510-2:** NF509's chains set the header overlay on the HEAD compile too. A fresh HEAD compile of OS1's objects is equal, so no
  revert is needed (GOTCHAS).
- **NF511 launched** (beside HP17):
  1. 0x0049E740;
  2. one destructor class as a C3-shaped unit, with an object census first;
  3. the lsp.c vorbis_ftoi Option S unit.

**HP17 landed** (`batches/2026-11-29_landing_hp17_{getsubdef,dsu3}/`, rulings RHP17-1..3): 5 rows plus one new header; agree_pdb
31,902 -> 31,903.
- **GetSubDef pilot:** the retry with the header's signed accessors is raw-equal. 0x007275C0 lands on the retail def headers, and its
  owner 0x007086F0 closes (agree_pdb). nf291 closes too.
- **CDrawStatUpdates:** a new header `engine/NPlayerGui_CDrawStatUpdates.h`, with offsets pinned to retail code. Three rows are on it.
  0x0064E0A1's vtable slot 1 is now `CDrawBase::ClearPrimitives`.
- **Held: the TransferIn rows** 0x00816000 / 0x00816150 (RHP17-2). Their EQ copy needs row-local CPersistContext / CSymbolMap models
  while shared headers exist. HP18 ports them onto the headers, and HP17's units are the fallback.
- **Repo write:** HP17 wrote under the repo's work/ (env.sh `cd`s into the repo) and moved it out; the tree was clean (GOTCHAS).
- **HP18 launched** (beside NF511):
  1. TransferIn on the shared headers, with the owner's respell;
  2. the GetSubDef family rest and 0x007498E0;
  3. the CDrawStatUpdates rest plus 0x00437920, and an r449d mapping count.

**NF511 landed** (just after midnight, 2026-11-30; `batches/2026-11-29_landing_nf511_{l1,p6}/`, rulings R511-1..7): 6 rows, 0 held;
agree_pdb stays 31,903.
- **P6:** 0x0049E740 reads the CDriveManager datum through PClass. Only 0x009A60D0 still binds `g_DriveManager`.
- **L1:** the lsp.c Option S unit. The owner 0x00CA4570 takes the shared VORBIS_FTOI body, external, and four thin rows join it.
  - The owner now grades retail_asm, citing its own copy's addresses.
  - The 0x00CA3B10 row driver retires: it link-fails on the owner's lookup data. `test_vorbis_ftoi.cpp` is now the helper's only
    dual-path test.
- **Item 2:** the destructor census found no class that needs no header, so destructor letters are header-lane work. CENSUS_DTOR.tsv
  goes to the next header brief.
- **NF512 launched** (beside HP18):
  1. 0x0049E740's respell to CWorld;
  2. 0x00CA3EF0 as L1's fourth thin row;
  3. the 0x00693EF0 identity table.

**HP18 landed** (2026-11-30; `batches/2026-11-30_landing_hp18_{transferin,dsu,renown}/`, rulings RHP18-1..5): 6 rows plus two add-only
opt-ins; agree_pdb 31,903 -> 31,906.
- **TransferIn<float>:** it is on the shared headers. The owner 0x0040F7E0 is respelled to its PDB name and goes pick-any, and both
  rows close. It replaces HP17's held units.
  - RHP18-1 narrows RHP5-9 to pick-any NEQ copies. 0x00686240's strong NEQ copy is HEAD debt with its own HOLDS line (HP19 item 1).
- **CDrawStatUpdates:** 0x00439070 is on the header. 0x0064DD4D's slot 1 is `CDrawBase::ClearPrimitives`, so the made-up
  `EmptyVirtual_00442760` is gone.
- **0x00437920 AddRenownChange:** it narrows to split_fixable. Its binder 0x0057D8BE holds on a leaf-referenced NEQ LowerBound copy
  (RHP18-4).
- **Not taken:** the GetSubDef family rest. CCreatureDef's owner has 34 NEQ copies of its PDB name, so its rows port by size group
  first (RHP18-3).
- **r449d count only (RHP17-3):** mapping `NPlayerGui_<Class>.h` would give 221 landed rows a line, and flip 68 from clean to
  HEADER_POLICY. Next, count the leaf-referenced NEQ copies on those 68 before teaching it.
- **HP19 launched** (beside NF512):
  1. 0x00686240's copy;
  2. the 0x0057D8BE LowerBound copy and binder unit;
  3. 0x0043B570 with the implicit-destructor rows.

**NF512 landed** (2026-11-30; `batches/2026-11-30_landing_nf512_{s2,r1}/`, rulings R512-1..3): 2 rows; agree_pdb 31,906 -> 31,907.
- **S2:** 0x00CA3EF0 is the lsp.c unit's fifth thin row. s_unit_check reads 245 / 0 failed / 0 unchecked, and purity has 0 moves.
- **R1:** 0x0049E740's self is respelled to `?DeleteCheckPointSave@CWorld@@SIXXZ` (both PDB sets) under R512-1's scoped census with a
  recall control. 0x0049E740 closes.
- **Identity table:** 0x00693EF0 is `??1CCreatureActionBase@@UAE@XZ`, not a fold, and its 9 binders are base-destructor calls. The
  family is header-lane work, one destructor class per unit (R512-3).
- **F512-3:** the `@floor0_inverse2@16` link duplicate (0x00CA36E0 v 0x00CA39C0) predates NF511 and gets a HOLDS line.
- **NF513 launched** (beside HP19):
  1. the CCreatureAction family census (table);
  2. the r449d NEQ count on the 68 rows;
  3. 0x006AFDE0's GetAirResistance `QAE` -> `QBE` respell.

**HP19 landed** (2026-11-30; `batches/2026-11-30_landing_hp19_*`, rulings RHP19-1..3): 4 rows, no header; agree_pdb 31,907 -> 31,909.
- 0x00686240's TransferIn copy goes pick-any EQ, so the last TransferIn link duplicate and nf420 close.
- The 0x0057D8BE binder's LowerBound copy is EQ through the landed PASS26 opt-in, so 0x00437920 closes.
- The CDrawStatUpdates destructor pair 0x00441B90 / 0x00442CC0 lands on the retail CDrawBase branch. 0x00442CC0 becomes the FableWin
  `??_G`, under the owner's one-PDB ruling.
- **Held: 0x0043B570.** 11 sibling drawers' DeleteData copies flip NEQ on that branch; HP20 ports them.
- **HP20 launched** (beside NF513):
  1. the 11-drawer table;
  2. the first two drawers on their headers;
  3. 0x0056FAD7 by the PASS26 LowerBound route.

**Owner ruling, one-PDB names (2026-11-30): "One pdb, use the name but note that it is one".**
- **Tracker** (9da8a71898): every agree_pdb record names its PDB sets, and `naming/status/ONE_PDB.tsv` plus a SUMMARY line note the
  one-set rows. 0 class moves, and an independent recount gives the same numbers.
- **descriptive_names:** the 23 lines that only said "in one PDB set" are removed, so 23 rows move agree_descriptive -> agree_pdb
  (31,909 -> 31,932). Lines with an identity caveat stay: 2 split rows, the per-TU `?A0x` initializer lines, anonymous-namespace and
  local data.
- **Today:** 3 sets 193, 2 sets 22,201, 1 set 9,538 (FableWin 6,373, Ego_d 3,164, Ego_r 1); 4,845 one-set rows have no other-row witness.
- **Records:** CLAUDE.md, EXTRA_RULES.md and BRIEF_NF_BATCH.md carry the sentence. RHP15-1 / R509-2 are withdrawn, and the audit is
  closed.

**NF513 landed** (2026-11-30; `batches/2026-11-30_landing_nf513_g1/`, rulings R513-1..3): 3 rows; agree_pdb stays 31,932.
- **G1:** 0x006AFDE0's self and its binders 0x008E5670 / 0x008E5FB0 are respelled to the const PDB `GetAirResistance`, so 0x006AFDE0
  narrows to T1. 0x00724010 needs a CTCPhysicsBase.h opt-in (HP21).
- **CENSUS_CCA.tsv:** the CCreatureAction family's seven stand-in base slots come first (R513-3), and SitDown's class is settled by its
  construction link (R513-1).
- **R449D_NEQ.tsv:** teaching r449d the NPlayerGui mapping would make 10 of the 68 flipping rows R502-2 holds (24 leaf-referenced NEQ
  copies). It is filed; the tools commit waits for a gap between header agents.
- **NF514 launched** (beside HP20):
  1. the seven base slots;
  2. 0x004437C0's DeleteData self;
  3. the AddToRenderList identity table.

**HP20 landed** (2026-11-30; `batches/2026-11-30_landing_hp20_*`, rulings RHP20-1..3): 5 rows, no header; agree_pdb 31,932 -> 31,934.
- **Destructor pairs:** CDrawStamina 0x00441870 / 0x00442980 and CDrawSpiritTargetingCursor 0x00442190 / 0x00443080, on their headers
  plus the retail CDrawBase branch. Both `??_G` rows become their FableWin names (one PDB).
  - The re-witness found 1 missing table line (`??1CDrawStamina` -> 0x00441870), which is now added.
  - 0x00442190 stays split_fixable while 0x00443B00 binds its stand-in (NF515).
- **0x0056FAD7:** its LowerBound copy is EQ through PASS26, with no move. Its held letter respell goes to NF515.
- **DRAWERS.tsv:** the 11-drawer table is in the hand-back. The STC ctor opt-in waits for the 0x0043B570 unit (RHP20-2).
- **0x00444050:** its leaf-referenced DeleteData<CDrawHealth> copy is NEQ at HEAD. Its source is unchanged since 11-15, so this is not
  a revert. It is in HOLDS and DEBT, and HP21 fixes it with the Health pair.

**r449d NPlayerGui mapping live** (2026-11-30, tools commit): verify_and_land's shared-header check maps a local class X to
`engine/NPlayerGui_X.h` when no engine/X.h or libpk/X.h exists.
- **Gate, HEAD v HEAD:** 216 rows grow, 68 flip and 0 lose a line. The set is identical to HP18's count tool on the same tree, and the
  68 equal LIST68. HP18's 221 predates HP19/HP20: their five destructor rows now include their headers.
- **Records:** 10 HOLDS lines (24 distinct leaf-referenced NEQ copies) and 29 per-header DEBT lines. name_gate's count is unchanged.
  No agent-held row flips (0x004437C0 does not).
- **HP21 launched** (beside NF514):
  1. 0x00724010's GetAirResistance opt-in (F513-1);
  2. the CDrawHealth pair with 0x00444050's copy;
  3. the CDrawPerceivers pair on a new header. Rank 4 (2DText) waits on its `??1` respell. That respell goes to HP22, not NF515,
     because 2DText has no header (corrected at the NF514 landing).

**NF514 landed** (2026-11-30; `batches/2026-11-30_landing_nf514_{c1,d1}/`, ruling R514-1): 6 rows; agree_pdb 31,934 -> 31,939.
- **C1:** four CCreatureActionBase slot selves become their PDB members (SetHitDirection, SetHitPosition,
  GetActionStartRunningTimeSeconds, UpdateActionRunningTime). UpdateActionRunningTime's binder 0x008579D0 moves with it and is its own
  self. 9 T3 lines close.
- **D1:** 0x004437C0 becomes DeleteData<CDrawStatUpdates>. This is a narrowing: the address stays split until NF515 respells
  0x00444590's Reset binding. R514-1 replaces ALL_EQ for a move onto a landed explicit-instantiation form.
- **0x00692DB0 (F514-2):** its QAE copy is EQ and not leaf-referenced, so it gets a DEBT line. F514-6's two missing function starts get
  a HOLDS line.
- **IDENTITY_ADDTORENDERLIST.tsv:** the route for 0x008E5FB0 / 0x008E5F00 is FableWin names behind a new CTCPhysicsStandard.h opt-in.
  It goes to HP22, which needs two sources for which address gets which name.

**HP21 landed** (2026-11-30; `batches/2026-11-30_landing_hp21_*`, rulings HP21-1..4): 8 rows in 3 units, plus two headers; agree_pdb
31,939 -> 31,942.
- **0x00724010:** now binds `GetAirResistance` through a new CTCPhysicsBase.h opt-in, so 0x006AFDE0 closes (F513-1).
- **The CDrawHealth pair:** `??_GCDrawHealth` lands, and 0x00444050's DeleteData copy is EQ.
- **The CDrawPerceivers pair:** on a new header built from Ego_r. 0x004378F0 / 0x00437900 joined the unit, identical objects.
- **Coordinator checks:** a strict count after landing found exactly HP21's 8 debt rows and 0 flips. Re-witness 8 / 8, 0 missing
  pairs, control 9 / 9.
- **Held:** the Health ctor opt-in waits for 0x0043B570. The ClearEffects duplicate (0x00647AB4 / 0x00644644) has a HOLDS line.
- **Next agents:** HP22 gets 2DText, QuickAccessIcons and F514-5. AbilityButtons, GuildSeal and MiniMap go to HP23. NF516 gets HP21's
  NAME_FIXES (0x00443500, 0x00443820, 0x00444670).

**NF515 landed** (2026-11-30; `batches/2026-11-30_landing_nf515_e{1,2,2b,3,3b}/`, rulings R515-1..3): 13 rows; agree_pdb 31,942 ->
31,954, then 31,953 after a table repair.
- **E1:** the StatUpdates, Stamina and SpiritTargetingCursor DeleteData / Reset rows. 0x004437C0 and 0x00442190 close.
- **E2:** the CCreatureActionBase rest. 0x006627F0 closes, because GetTotalTimeSeconds now calls the PDB GetAnimDuration.
- **E3:** the F514-1 protected letters, plus 0x0056FAD7's OpenInventory.
- **The lander held 5 rows at first** (unchanged-self rows with `-` in RESULTS; two T3 lines naming rows in reason text). The rerun
  landed them, with those two lines pulled and restored.
- **R495-2:** 0x008C74F0 (held: a NEQ GetTrollBattle copy) binds two vftable slots the table never recorded. Both are added as hand
  lines from rtti-vtables-full, so 0x006923A0 shows split until NF516 lands 0x008C74F0's letters.
- **Re-witness:** 13 / 13, 0 missing pairs, control 19 / 19.

**HP22 landed** (2026-11-30; `batches/2026-11-30_landing_hp22_{2dtext,qai}_dtor/`, rulings RHP22-1..4): 6 rows plus a new
NPlayerGui_CDraw2DText.h; agree_pdb 31,953 -> 31,958.
- **The CDraw2DText pair:** with its DeleteData and ClearPrimitivesIfNecessary rows (a four-self unit).
- **The CDrawQuickAccessIcons pair:** on its existing header.
- **R495-2 repair:** the ctor 0x0064DA8A's vftable binds slot 0 through a made-up `?v00`, so 0x00646567 shows split until the ctor is
  ported.
- **UNITS.tsv:** HP22's form named the run in the `unit` column; this was fixed in the lander copies.
- **F514-5:** three sources settle which address gets which force-helper name. The port goes to HP23.

**NF516 landed** (2026-11-30; `batches/2026-11-30_landing_nf516_{f1,h1,i1}/`, rulings R516-1 / R516-2): 5 rows; agree_pdb 31,958 ->
31,961.
- **F1:** the Health and Perceivers DeleteData / Reset rows.
- **H1:** 0x00644644 ClearEffects is now on its header (the HEAD ClearEffects duplicate closes).
- **I1:** 0x00856240 takes the PDB InitialiseActionMovement, as a narrowing.
- **Held:** 0x008C74F0. Two copy spellings failed. Its letters stay held under RHP18-4, and route (b) goes to NF517.
- **New HOLDS lines:** F516-2 (0x0043E420's ClearGui copy), 0x00440770's std `clear` self, and 0x00856240.

**HP23 landed** (2026-11-30; `batches/2026-11-30_landing_hp23_{force_helpers,ab_dtor,gs_dtor}/`, rulings RHP23-1 / RHP23-2): 6 rows
plus three headers; agree_pdb 31,961 -> 31,964.
- **The force helpers:** both FableWin names land on a new CTCPhysicsStandard.h opt-in, and the AddToRenderList duplicate closes.
- **The AbilityButtons and GuildSeal pairs:** they land on `#ifndef ..._IMPLICIT_DTOR` header edits; the includer proof was redone on
  the landed tree. GuildSeal uses a row-local `~deque` declaration.
- **Re-witness:** found two DeleteData rows binding the drawer `??1` through local stand-ins the table never recorded. Both lines
  were added, so 0x00441EE0 and 0x00444ED0 show split until NF518.

**NF517 landed** (2026-11-30; `batches/2026-11-30_landing_nf517_{g1,k1,j1}/`, ruling R517-1): 6 rows; agree_pdb 31,964 -> 31,973.
- **G1:** 0x008C74F0's GetTrollBattle copy reads EQ 182 by route (b). Its letters land as an Option S unit with 0x008C7D30, which lifts
  RHP18-4. 0x006923A0 and 0x00856240 move to agree_pdb.
- **K1:** the CDraw2DText ctor 0x0064DA8A is now on its header. 0x00646567 and 0x0125A5D0 move to agree_pdb.
- **J1:** the 2DText and QuickAccessIcons DeleteData / Reset rows. 0x00443890, 0x00444750, 0x00444D70 and 0x00445120 move to agree_pdb.
- **Records:** research HOLDS lines 84, 85 and 87 are closed. DEBT line 431 is closed and line 429 narrowed, and R517-1's
  CDefinitionManager line is added.

**HP24 landed** (2026-11-30; `batches/2026-11-30_landing_hp24_{melee_dtor,minimap_dtor}/`, rulings RHP24-1 / RHP24-2): 4 rows plus one
add-only header opt-in; agree_pdb 31,973 -> 31,976.
- **Melee pair:** lands on a new HP24 opt-in (ctor declaration + `sizeof == 0x48`). The scratch-0x0043B570 `??1` NEQ is 0x0043B570's
  TU-wide COUNTREF define (debt).
- **MiniMap pair:** lands on CDrawMiniMap.h's existing `_TYPED_PASS26` class, not on a parallel new header. 0x00442610 closes.
- **R495-2:** two hand lines.
  - 0x0064E83F's `?v00@CDrawMiniMap` vftable slot: 0x00643DE5 -> split_unknown.
  - 0x00445350's `Cleanup_` stand-in: 0x00443CF0 split until NF519.
- **Census:** partial (1,200 of 3,551 rows). It shows the table never recorded vftable slots; a mechanical slot derive is now a plan item.
- **NF518 launched:** AB/GS DeleteData + Reset, the two std list self respells, and 0x0043E420.

**NF518 landed** (2026-11-30; `batches/2026-11-30_landing_nf518_{a1,b1,b2,c1}/`, rulings R518-1 / R518-2): 8 rows; agree_pdb 31,976 ->
31,982, agree_std +1.
- **A1:** the AbilityButtons and GuildSeal DeleteData / Reset rows. Both drawer `??1` rows close, and the two `Cleanup_` hand lines go.
- **B1:** 0x00440770's std self, as a narrowing (two unprovable `list_T_` binders keep it split, R518-2).
- **B2:** 0x00655B4E goes to agree_std.
- **C1:** 0x0043E420 becomes an Option S thin row of 0x00438230 (the ClearGui duplicate closes).
- **Lander:** the first run held B1, B2 and C1 on the open NF518 claim (GOTCHAS line added).
- **NF519 launched:** the Melee / MiniMap DeleteData and Reset rows, and the MiniMap ctor; then 0x006541D1 once B1 is committed.

**HP25 landed** (2026-11-30; `batches/2026-11-30_landing_hp25_{cplayergui_ctor,questinfo_dtor}/`, rulings RHP25-1..5): 3 rows plus
three add-only opt-ins; agree_pdb 31,982 -> 31,982 net.
- **0x0043B570:** CPlayerGui::CPlayerGui puts all twelve drawers on their headers, adds VSLOTS and drops COUNTREF.
  - Every drawer `??1` copy is EQ (32 NEQ -> EQ, 0 EQ -> NEQ). CDrawNPCName's vftable takes retail's slot order.
  - Thirteen DEBT lines close, and HOLDS line 68 (RHP19-3) closes.
- **QuestInfo pair:** 0x00444EB0 goes to agree_pdb. The re-witness adds 0x00445370's `Cleanup_` stand-in, so 0x00443D70 is split until
  NF520.
- **Slot-derive pilot (count only):** 4,135 candidate pairs over 1,400 objects. Applied blindly, they would take agree_pdb 31,982 ->
  30,752. RHP25-5: nothing is applied until the witness tool reads vftable slots.
- **NF519 item 2 (the MiniMap ctor)** moves to the header lane: the typed class lacks both virtual overrides.

**NF519 landed** (2026-11-30; `batches/2026-11-30_landing_nf519_{a1,b1}/`, no rulings): 5 rows; agree_pdb 31,982 -> 31,985.
- **A1:** the Melee and MiniMap DeleteData / Reset rows on the landed pair forms. 0x00443CF0's split closes, and T3 nf334 / 0x004420D0
  closes.
- **B1:** 0x006541D1 CDraw2DText::Draw is on its header. 0x00440770 goes to 3 spellings, leaving only the held `list_T_` binders.
- **Item 2** (the MiniMap ctor) moved to HP26. NF519's F519-1 found that 0x00643DE5's own self is a stand-in, so HP26 now ports
  0x00643DE5 / 0x00644660 with the ctor.

**HP26 landed** (2026-11-30; `batches/2026-11-30_landing_hp26_minimap_unit/`, rulings RHP26-1..4): 3 rows plus three add-only
opt-ins; agree_pdb 31,985 -> 31,988.
- **MiniMap unit:** the ctor 0x0064E83F and both vftable overrides (0x00643DE5 respelled from its `_Methods` stand-in). The v00 hand line
  goes, and T3 nf378 / nf303 close.
- **The witness501 slot reader is adopted** (`witness501s.py`), after the coordinator's own old / new / plant control. Its first landing
  run found two older unrecorded 0x0043B570 slots that expose made-up `??_G` selves (0x0043CB60, 0x00444F20). Both are now
  split_fixable and queued for the naming lane.
- **Launched:** HP27 (the Damage / HTC port, the stat bars, a fresh bulk slot derive) beside NF520.

**Speed levers** (2026-11-30, the owner asked "Is there a way to go faster?"): recipe rounds, reduced gates for rename-only rows, and a
one-page rules digest are started. The landing script is still to build. A second naming agent waits on the owner.
- `naming/briefs/RULES_DIGEST.md` replaces the full ruling history in agent briefs.
- `naming/recipes/T1_BINDER_RESPELL.tsv` is the first recipe pool: 1,923 lines over 1,361 targets whose own self is already the PDB
  name, reached by 1,553 binder rows under another spelling.
- **NF521 launched** as recipe round 1, with a ten-row full-gate calibration first.

**NF520 landed** (2026-11-30; `batches/2026-11-30_landing_nf520_{a1,b1}/`, rulings R520-1..3): 7 rows; agree_pdb 31,988 -> 31,996.
- **A1:** QuestInfo DeleteData / Reset. 0x00445370 is relabelled to `CCountedPointer<NPlayerGui::CDrawQuestInfo>::DeleteData`, and
  0x00443D70's split closes.
- **B1:** five same_scope PDB-name slot respells on row-local models (R520-2 i / iii, DEBT lines). 0x00477288 is held: it models
  CDefClassBase locally although the header exists.
- **R520-3:** three `Xfer_` stand-in bindings recorded. agree_pdb is unchanged; 2 agree_std and 1 agree_unverified move to split.
- **The QuestInfo ctor 0x0064F659** needs a header override opt-in and goes to HP28 (R520-1).
- **SLOT_QUEUE.tsv** routes the other 63 same_scope pairs.

**NF521 handed back** (2026-11-30; `pending/2026-11-30_nf521_handback/`, rulings R521-1..3): **recipe round 1 produced nothing.**
- Lines 1-50 of T1_BINDER_RESPELL.tsv gave 0 respells (11 held, 40 not rename-only), so the yield stop fired on the first batch.
- The pool was built from tracker fields alone. Most lines change a class, a scope or a signature: they are ports, not renames. Pool-wide
  only 69 lines are rename-shaped (a floor), and of those about 5 are tryable once T3 holds and missing headers are taken out.
- T1 is retired as a file-order recipe and kept as a census (R521-2). The reduced gates wait for ten full-gate rename-only rows.
- The Xfer_ count: 14 rows bind 14 distinct stand-ins in three groups (HOLDS line corrected). The names need research first.
- **NF522 launched:** the census finish, one full-gate batch of the tryable rows, then the queued `??_G` selves, the CFadeInFadeOutBase
  ctor duplicate and the 17 port_onto_header slot rows.
- **The landing script** (`lane_tools/coordinator/land_check.py`) is drafted, but not committed until its controls pass.

**HP27 landed** (2026-11-30; `batches/2026-11-30_landing_hp27_drawers_unit/`, rulings RHP27-1..3): 1 row plus two add-only opt-ins;
agree_pdb unchanged at 31,996.
- The Damage / HTC drawer copies in 0x0043B570 are EQ on their headers.
- The stat-bar copies wait for the naming lane (RHP27-1).
- **Bulk slot derive** (2,400 of 3,551 rows): 1,842 SLOT_SELF_SAME lines will be applied separately (RHP27-3). Applying SLOT_OTHER would
  take agree_pdb 31,996 -> 30,477, so it stays unapplied.
- **`land_check.py` adopted** (tools commit) after its controls: it stops on a stale orig/, an open claim, a live lock, a changed payload,
  a missing orig/ file, a hex dump and a planted table line. HP27 was its first landing.
- **HP28 launched.**

**Owner, 2026-11-30:** "actually i liked the plan but not the third agent. decrease to 2 when the next finishes". The next agent to finish
is not replaced. After that, keep one naming agent and one header agent.

**NF522 landed** (2026-11-30; `batches/2026-11-30_landing_nf522_t1/`, rulings R522-1..8): 3 rename-only rows under full gates;
agree_pdb 31,996 -> 31,997.
- **T1 census:** T1 has yielded 3 rows over two rounds. Its volume is in ports by header: 955 needs_port lines under 361 headers.
- **Not replaced** under the owner's two-agent rule. NF523 and HP28 remain.
- **land_check:**
  - The rename stage's first run found a gap: a binder with no map line went unchecked. It is fixed, and both planted controls now
    fail.
  - The lander drops a rewitness to a row outside the run (GOTCHAS).

**HP28 landed** (2026-11-30; `batches/2026-11-30_landing_hp28_{questinfo,defslots,drawer_ctors}/`, rulings RHP28-1..4 and
R523-1..4): 7 rows plus five header changes; agree_pdb 31,997 -> 32,003.
- **Coordinator corrections at landing:**
  - UNITS paired so each ctor lands with its list-base ctor.
  - A malformed RESULTS.tsv cut to its first section; the first try was held. `land_check pre` now checks RESULTS' shape.
  - HP28's delete of `??0CIntelligentPointer_CThing` became a rewitness: the old-spelling census found two live emitters.
- **Agents:** HP29 (header lane) and NF524 (naming lane) are running, per the owner's two-agent rule. NF523 handed back A1 / B1, to land
  next, after the coordinator's proof of its three headers.

**NF523 landed** (2026-11-30; `batches/2026-11-30_landing_nf523_{a1,b1}/`, rulings R523-1..4): 9 rows plus three headers; agree_pdb
32,003 -> 32,007.
- The coordinator ran the includer proof on NF523's headers: 8 includers, all object-equal.
- **Agents:** HP29 handed back 19 rows, to land next; one of them, 0x00BE8920, lands by hand. HP30 replaces HP29, so the agents running
  are HP30 and NF524.

**HP29 landed** (2026-11-30; `batches/2026-11-30_landing_hp29_{ip,defsize,fade,tempbuf}/`, rulings RHP29-1..3, R524-1..3): 19 rows
plus four header opt-ins; agree_pdb 32,007 -> 32,025.
- 0x00BE8920 was landed by hand: DIFFER on both sides, with the object diff limited to the dtor symbol.
- T3 nf324 (two lines) and nf377 close.
- **Agents:** NF524 handed back I1 (14 rows, to land next). NF525 replaces it, so the agents running are HP30 and NF525.

**NF524 I1 landed** (2026-11-30): 14 port_onto_header rows; agree_pdb 32,025 -> 32,040. Since the speed plan began (31,988): +52.

**Owner, 2026-11-30:** naming first: when HP30 finishes, its slot goes to a second naming agent, with header items queued for a
later header round. A planning agent writes a full updated plan, fastest naming fixes first.

**HP30 landed** (2026-11-30, rulings RHP30-1..3): 6 rows plus one opt-in; agree_pdb 32,040 -> 32,045. HP30's header_lane screen moved 217 pairs
to the naming lane (56 yes, 161 opt-in). NF526 replaced HP30, so both agents are on naming.

**NF525 landed** (2026-11-30, rulings R525-1..3): 11 rows; agree_pdb 32,045 -> 32,054. Its port_onto_header screen cut HP28's
532 pairs to 322 candidates, now NF527's pool. Calibration (R521-2) 6 of 10. PLAN2 (the full plan) handed back an inventory that
partitions all 21,087 open addresses; it is filling the missing package fields before adoption.

**PLAN2 adopted** (2026-11-30): its missing package fields were filled, and the 1,031 unlanded open addresses need no new row. Rulings
RP-1..9 are in `naming/plan2/README.md`. RP-1 closes 92 funclets now, not 1,332.

**NF526 landed** (2026-11-30, NF526-1..3): 8 rows; agree_pdb 32,054 -> 32,062. Its "yes" pairs measured 5 of 41 against
PLAN2's 38. The first A1 landing held 3 rows because the lander copies tests only from `tests/` (GOTCHA). NF528 replaced it.

**NF527 landed** (2026-11-30, R527-1..3): 19 rows; agree_pdb 32,062 -> 32,081. P2 ported 16 of 28 (the plan priced 82%). The owner
asked whether the fastest work runs first. Partly: P0, the coordinator's tracker rules, had not started, so it runs now. HP31 (header
round) replaced NF527.

**HP31 landed** (2026-11-30, HP31-1 / HP31-2): 11 of 11 attempted rows; agree_pdb 32,081 -> 32,092. This was the first run of `land_all.sh`.
The owner restated the rule: two naming agents. HP32 was stopped at its start and NF529 took the slot. Header items wait in HEADER_QUEUE.

**NF528 landed** (2026-11-30, NF528-1..3): 16 rows; agree_pdb 32,092 -> 32,108, with land_all.sh run end to end. P1's opt-in pool gave
15 of 161 and is exhausted. NF530 replaced NF528 on the slot-named self respells.

**NF530 landed** (2026-11-30, NF530-1..7): 5 rows from about 49 screened; agree_pdb 32,108 -> 32,113. Item 2 (copy harness) gave 0.
The owner's order: "once naming only work is done, do the rest".

**NF529 landed** (2026-11-30, NF529-1..3): 19 rows; agree_pdb 32,113 -> 32,134. The `??_E` / `??_G` destructor pool gave 15 of 93 and is
exhausted (38 wait on ctor ports, 9 on strong-duplicate ctors, 3 are fold proofs). 0x007650D0 was pulled at landing: its base
`NShape::CShape` is defined in a header. 0x00730C00 turned out not to be naming-only (it needs CTCDoor's `PlaySoundW` declaration, F529-4).
NF532 took the second naming slot; NF531 keeps the P6 / P4 families at `CF` and above, NF532 those below.

**NF531 landed** (2026-11-30, NF531-1..3): 14 rows; agree_pdb 32,134 -> 32,148. P6 slot forwarders on a family whose landed siblings
already use the engine header went 9 of 9. The P4 `_Methods` shape is dead as a rename (0 of 16). NF531 stopped on budget, so NF533
took over its half. NF531-1 narrows NF303 Q2: a full-gate port may gain the compiler's `/alternatename` line when nothing defines or binds
its right-hand side.

**NF532 landed** (2026-11-30, NF532-1..4): 8 rows; agree_pdb 32,148 -> 32,156. The P3 fold sample gave 0 of 5, so fold proofs leave the
naming lane. Two units were held at landing because a pick-any copy would have changed another landed row's link:
- 0x0056E2F0: NF529's rows emit a NEQ copy of its new self;
- 0x00764F70 + 0x007650D0: the harness ctor copy would be the only definer of a spelling 0x007624E0 binds.
The first run of the second unit landed and was reverted before commit; the advisor timed out on it, so NF532-4 is the coordinator's call.
NF534 took the second slot: those units first, then P6 retypes below `CF` (about 85 unprobed).

**NF533 landed** (2026-11-30, NF533-1..4): 22 rows; agree_pdb 32,156 -> 32,178. The easy families at `CF` and above are used up (452
screened, 363 passed the screen, 22 gated). NF535 runs one more naming round on an explicit list (16 filter retypes, RHP5-9 EQ units,
F533-5's binders, a different-name probe); under 15 rows, that half goes to header rounds. land_check's pk stage now fails a gained copy
that reads NEQ at a table address (NF532-4).

**NF534 landed** (2026-11-30, NF534-1): 8 rows; agree_pdb 32,178 -> 32,184. Both units NF532 held came back fixed. The camera case's root
cause was a size-optimisation pragma on the destructor row 0x0056E2D0: without it, the file emits the 49-byte `??_G` retail has at
0x0056E2F0. The CTrack unit's harness now only destroys, so it emits no ctor copy. NF536 took the slot below `CF` on an explicit list.

**NF535 landed** (2026-11-30, NF535-1..5): 39 rows, 30 moves; agree_pdb 32,184 -> 32,214. It covered the 16 filter retypes (14 landed),
three pick-any owner units under RHP5-9's EQ branch, the six GetBoundingInfo callers, and a 10-of-10 rename probe. The `CF` half is not
exhausted, so NF537 continues it.

**NF536 landed** (2026-11-30, NF536-1..4): 12 rows; agree_pdb 32,214 -> 32,226. Three rows were pulled at landing. A ctor port whose base
destructor is out of line in another TU gains a base `??_G` copy that retail's linker discarded. The current rule cannot land such a row,
and P7 needs a design item first: owner-first definer-link resolution. `land_all.sh` now writes `$S/LANDING_IN_PROGRESS`, and agents take
no tracker base while it exists. NF538 took the slot below `CF`.

**NF537 landed** (2026-11-30, NF537-1..3): 22 rows; agree_pdb 32,226 -> 32,241 (exactly 15 moves). Both NF537 and NF538 gated while
the scratch volume was full (0 MB); the coordinator re-ran their table-change and new-self censuses by source text before landing, and
cleared the `work/` dirs of 130 landed agents with `clean.py` (21 GB -> 37 GB free). T3 lines 349 / 376 / 1199 were pulled and restored.
Departures recorded: NF537 one `cp` to /dev/stdout, one `sleep 0`, one shell `&` chain; NF538 one read-only `pgrep -f`. NF539 (`CF` and
above) and NF540 (below `CF`) started, screening until HEAD moves.

**NF538 landed** (2026-11-30, NF538-1..3): 18 rows; agree_pdb 32,241 -> 32,256 (exactly 15 moves). Strong same-TU owner copies are
demoted to the header declaration when the owner's object loses only that definition (0x00AA8830, checked with `/GS`). 0x00B59C70 landed
under HP31-1 after an objdump compare; P4's witness was run by hand. 0x00645F8D's registered guess gave way to its PDB name
(descriptive_names line 251 removed). NF538's scan shows the tracker cannot flag a registered guess over a PDB name; its 37 leads went to
NF539 / NF540.

**NF540 landed** (2026-11-30, NF540-1..6): 12 rows; agree_pdb 32,256 -> 32,264 (8 moves). Run 1 stopped at pk on 0x009B05F0, a
leaf-referenced NEQ InsertGrow copy that NF540's NOTES called HP31-1 debt but its report did not flag; its callees changed too, so the
coordinator reverted run 1 and re-landed without it. The coordinator now scans every run's pk evidence for `leaf=y` NEQ before landing
(GOTCHAS). NF541 (below `CF`) and NF542 (`CF` and above) started screen-first: each hands back its screen without porting if fewer than
40 candidates pass NF533-1's header test.

**NF539 landed** (2026-11-30, NF539-1..4): 34 rows; agree_pdb 32,264 -> 32,291 (27 moves, 12 of them registered guesses giving way to
PDB names). NF539-1 sets the elimination test for a registered self moved to a PDB name on layout-predictor evidence: exactly one unbound
PDB name with the signature in the class, and exactly one unproven address. Four rows passed; three units failed it and go to NF542.
The coordinator's HP31-1 objdump compare had a bug (it read a prefix column as the new self); fixed, it shows 0x009B05F0 differs only in
two swapped pick-any helpers (leafref n / reach n), which HP31-1 allows, so that row is re-landed alone.
Departures recorded for NF539: a recursive delete inside its own folder (changed at once), a 70-second busy wait, two `sleep 0`, shell `&`
chains, and screening copies made before "HEAD moved" (none used for a gate).

**NF542 landed** (2026-11-30, NF542-1..3): 20 rows; agree_pdb 32,292 -> 32,306 (14 moves). NF542-2: a call target read in the PDB builds
counts as the listed call-target kind when the retail caller is proven; it showed 0x00449CB0 is UpgradePlayerToMainPlayer, not NF539's
proposed Swap (a correction note sits in NF539's pending copy). NF542's screen (275 rows, 233 header-test passes, a planted control that
flips 174 of 176) is the pool NF543 works from. Departures recorded for NF542: one refused command containing `rm`, one `cp` naming
/dev/null, an unquoted heredoc. NF543 started.

**NF541 landed** (2026-11-30, NF541-1..3): 27 rows; agree_pdb 32,306 -> 32,329 (23 moves). The particle-emitter resize unit held since
NF536 lands: its object defines the two-argument STLport resize, EQ at 0x00656F6D. NF541's header-tested screen ported 21 of 23 probes, so
the below-`CF` half is not exhausted (the 40-row screen line is withdrawn for the owner's stop rule); NF544 continues it with P5a rows onto
existing headers. The coordinator now writes the landing marker by hand before pre-landing edits (NF541 caught NF542's descriptive edit
with no marker). NF541's P6 payload was over the screen's 400 KB limit, so P6 landed as three runs. Departures recorded for NF541: a
queued `rm -f` stopped before it ran, `sleep 0`, a shell `&`.

**NF543 landed** (2026-11-30, NF543-1..3): 24 rows; agree_pdb 32,329 -> 32,352 (23 moves). 0x00449B40 is RemovePlayerCharacter, so the
SwapInPlayerToMainPlayer candidate drawn from NF539-1's leftover address is withdrawn (the elimination test does not name a leftover
address). NF543 also showed the `?A0x` anonymous-namespace hash does not follow file content (NF537-1 narrows to path / basename).
NF545 (P5a class moves at `CF` and above) and NF546 (P5a below `CF`) started; both halves have hundreds of header-test passes left.

**NF544 landed** (2026-11-30, NF544-1): 21 rows; agree_pdb 32,352 -> 32,362 (10 moves). The GetTimeToBlendIn unit grew from 5 to 12 rows
once the compiled census found every binder of the old spellings. NF544-1: a row-local retype that agrees with the engine header is a
respell. NF544's P5a screen below `CF` (963 rows after exclusions, 269 header-new passes, a planted control flipping 249) feeds NF546.
Departures recorded for NF544: one throwaway file written to /tmp outside its folder (moved to the coordinator's scratch), one refused
`sleep 0`.

**NF545 landed** (2026-11-30, NF545-1 / NF545-2): 16 rows; agree_pdb 32,362 -> 32,378 (16 moves). NF545-2 makes the definer link's
added-by-symbol count, not its line count, the test for an EQ pick-any copy beside a landed strong definer (RHP29-1 v NF531-3).
0x009BA170 passes the elimination test (NF545-1) but goes to NF547 as a full-gate row. The first land_all run stopped at pre (orig/ files
named by basename; the landing copy renamed them to `<addr>.cpp`). NF545 departure: a chain script started with a shell `&` (it ran alone).
NF546 (30 rows) lands next; NF547 / NF548 started at 2026-11-30 and wait for "HEAD moved".

**NF546 landed** (2026-11-30, NF546-1): 30 rows; agree_pdb 32,378 -> 32,408 (30 moves). 46 own-vftable slot pairs added under NF546-1;
three of them target landed rows with no self_symbols line (0x008B8CB0 / 0x008CDD40 / 0x008F2FB0, DEBT: repair), checked against
rtti-vtables-full, the PDB sets and the table. The re-witness derived 42 more pairs; all stay unapplied (13 base-vftable-only,
29 ??_E or non-self spellings), listed in the pending copy. Held: 0x00868500 (F546-1), 0x0066A880 (F546-7); F546-2..6 / -8 are header
or prelude work. Both halves remain unexhausted (NF545 16, NF546 30); NF547 / NF548 continue them.

**NF547 landed** (2026-11-30, NF547-1 / NF547-2): 15 rows; agree_pdb 32,408 -> 32,422 (14 moves). The first land_all run stopped at pre
because the claim was still "claimed" (nothing landed). NF547 departures: base and tracker jobs started with a shell `&` (each ran alone);
one `rmdir` on an empty directory in its own folder; a patch to its copy of hptools/mkinc.py so it never unlinks; its own tracker diff
deleted by mistake and regenerated. NF549's brief now names run_in_background and counts rmdir as rm.

**NF548 landed** (2026-11-30, no ruling): 15 rows; agree_pdb 32,422 -> 32,431 (9 moves). F544-13 closed as one unit per class
(GetChunkInfo definers + four vftable emitters, two table replaces). The Option S thin includers 0x00AAB6E0 / 0x00AC1E90 change only
through the include and were graded on HEAD and after landing by hand (RELOCATION_MATCH PASS both sides, pk identical). T3 3190 pulled and
restored byte-for-byte. The first land_all run again stopped on an open claim (GOTCHAS). NF548 departures: one `sleep 0;`; a `// Leaf:`
comment added to two emitters; probe copies including the new owner by absolute path. NF550 started below CF; NF549 runs above.

**NF550 landed** (2026-11-30, NF550-1): 8 rows; agree_pdb 32,431 -> 32,436 (5 moves). 0x00439070 stops emitting its NEQ
IsScreenFullyFadedOut copy, so 0x004A9210 lands (HOLDS 175 closed); WriteUBYTE lands pick-any (NF550-1). HOLDS line 54 lost 0x00439070
(stale: HP18 put it on the header). Below CF is exhausted by the owner's test (8 < 15). NF550 departures: one clang tool (laymove548.py)
run beside a background compile; the marker was checked before base / orig / tracker but not before each lock; its own grader for the
/d2inlT63 row (witness501s does read catalog flags, so land_check's witness stage covered it).

**NF549 landed** (2026-11-30, NF549-1 / NF549-2): 15 rows; agree_pdb 32,436 -> 32,447 (11 moves). Option S unit for the
CHandleBasedMemoryPool thin rows (owner unchanged); 0x009F2F60 strong (NF549-2); 0x00A02C00 held (NF549-1). The coordinator's includer
grep found five includers the hand-back did not list (one only by a comment mention); all graded HEAD v new, unchanged. T3 3294 pulled
and restored. NF549 departures: one `sed -i` line named /dev/null as its file (sed refused; /dev/null still a character device); an outer
`timeout 1800` around a probe wrapper (each compile under 900); the +11 tracker expectation written after the runs and labelled so.
Below CF: the screen is exhausted, not the half; NF552 takes F548-1's 33 rows without a verdict. NF551 / NF552 briefs ask for a verdict
per pool row instead of a count.

**NF552 landed** (2026-11-30, no ruling): 14 rows; agree_pdb 32,447 -> 32,455 (8 moves). Binder respells close three of the four rows
NF548 / NF550 left split (IsScreenFullyFadedOut, WriteUBYTE, EndLetterBoxMode; one HAND delete); 0x009CBB80 stays (F552-2). T3 404 / 1352
pulled and restored; T3 11 closed into T3_CLOSED_NF552.tsv. Below CF is exhausted (14 rows, every pool row given a verdict). NF552
departures: a hung foreground cl.exe stopped with TaskStop (retry compiled at once); four bare Leaf lines replaced by full selves
(comment only, regraded); a tracker-only unit to simulate the HAND delete.

**NF551 landed** (2026-11-30): 18 rows; agree_pdb 32,455 -> 32,473 (18 moves). P1's lander stopped on TABLE_CHANGES action `remove`
(apply_table knows add / delete / replace); the coordinator applied it as `delete` and ran the remaining stages by hand. 0x004887C0
under HP31-1 (hp31cmp IDENTICAL). **Correction:** below CF is not exhausted; NF550 / NF552 were only issued F548-1's 49 rows, and
NF548's screen still holds 717 rows without a verdict (NF554). NF553 runs the 107 no_time rows. NF551 departures: one read-only
`git log` (refused by the harness); a probe wrapper without its outer timeout.

**NF553 landed** (2026-11-30, NF553-1..3): 8 rows; agree_pdb 32,473 -> 32,481 (8 moves). NF553 probed 16 of 107 and left 91 no_time: the
"verdict per row" brief does not make an agent probe a large pool. NF555 gets 41 rows with no no_time allowed; 35 more wait; 16 virtual
class moves are held for the NF553-1 slot-label control. T3 94 / 529 pulled and restored; 749 / 931 closed into T3_CLOSED_NF553.tsv.
NF553 departures: three foreground compiles (each alone, under timeout 900); a no-op clean.py on a missing path; one tracker sandbox
scratch dir cleared by mistake and recreated (no gate read it).

**NF554 landed** (2026-11-30, no ruling asked): 7 rows; agree_pdb 32,481 -> 32,488 (7 moves). E1's GetThemeWeight 0x00886160 checked
by NF542-2 (retail, Ego_r and FableWin StartThemeTransition all call GFGetTime then GetThemeWeight; the caller is table-bound from
0x006B37A0); E2's const GetAttackerProng is bound to 0x006E87D0 by the landed caller 0x006E89B0; E4's five pick-any emitters read EQ
at 0x009CC210 on the coordinator's own pk (DEBT D554-1); E3's test keeps a test-local model with a friend accessor (D554-2).
**Correction:** the "717" below-CF rows were not 717 naming rows: my recount dropped `??0` / `??1` but not `??_G` / `??_E`, so 430 are
deleting destructors, and the 644 rows NF554 held were parked unprobed by my "control first" message. Re-binned (HELD_BINS.tsv; one
pointer line per bin in HOLDS / HEADER_QUEUE): 430 deleting dtors and 13 implicit operator= (deleting-dtor lane, R523-1 / R507-2 /
R509-3), 121 slot-named pass_hdr_new rows (the next below-CF pool, behind the NF553-1 control), 71 pass_nodecl (header lane), 22 manual.
NF556 takes NF553's 35 remaining retype rows (third agent: leftovers go to HOLDS), 9 split_fixable rows and 4 CBankFile rows.
Coordinator slip: land_all was given the batch prefix as a full path, so the batch dirs landed under `batches/rebuild/...`; moved to
`batches/` before commit (nothing referenced the nested path). NF554 departures: one command with a stray `cp <files> /dev/null`
(refused by the harness, did not run); an `inc_head` symlink to the tree's include dir (RHP26-4), replaced by mkinc.py's mirror before
any grade.

**NF555 landed** (2026-11-30, NF555-1..5 accepted, each on one coordinator check): 8 rows; agree_pdb 32,488 -> 32,497 (9 moves: the
7 rows that close plus callees 0x00434840 and 0x0082E600). T3 nf287 94 and nf304 1030 closed into T3_CLOSED_NF555.tsv; nf300 528
pulled and restored. NF555 probed 20 of 41: its 21 "held: not reached" rows are `no_time` renamed. They go to HOLDS as pointer lines
(10 multi-class type-model ports, third agent; 10 virtual class moves behind NF557's pilot). Pools shrink to 20-24 rows. The advisor
corrected NF554-1: `ret N` has no power in a class whose slots share one N (52 of 159 classes), so slot-named rows also need the
NF542-2 callee check. NF555 departures: screening compiles ran under NF554's landing marker (no base, copy or lock; regraded after
"HEAD moved"); HEAD was read from `.git/refs/heads/FullDecomp` as a file (briefs now forbid reading `.git/`); name_gate ran without `-I`.
NF557 launched (22 rows: three CGSI NAME_FIXES, the virtual-class-move pilot 0x008A03F0, 18 slot-named engine rows).

**NF557 landed** (2026-11-30, NF557-1..3): 19 of 22 rows ported, every pool row probed; 17 landed, agree_pdb 32,497 -> 32,515
(18 moves: 17 rows plus 0x00BD7110; 0x0064F7FC and 0x00643F79 narrow to split_fixable). 0x00BD27F0 / 0x00BA6EF0 were pulled at
landing (below). B1 lands the three CGameScriptInterface NAME_FIXES the
NF553-1 rerun found; B2 lands 14 slot-named engine rows on the amended NF554-1 (ret N + NF542-2, spot-checked by the coordinator).
The virtual-class-move pilot 0x008A03F0 is held (201 B v 206) with a needs list (F557-6). The coordinator's thunk-callee audit
found 9 more misbound slot callees and 7 more wrong thunk-target selves: NF558's 20-row pool. T3 nf374 2975 closed; six lines pulled
and restored. NF557 departures: its copied setup script read `.git/refs` twice (the tools still carry the line in seven scripts; NF558's
brief has it strip them); one `cp` to /dev/stdout.
NF557 landing: the tracker stage stopped on one missing move (0x00BD7110): B2's TABLE_CHANGES was empty although its own rederive
showed GONE + NEWPAIR for 0x00BD7A00 -> 0x00BD7110 (the agent's tracker spec re-derived the pair, so its dry run closed it). The
coordinator applied the replace by hand (`batches/2026-11-30_landing_nf557_b2/TABLE_CHANGES.tsv`, dry run 0 misses, multi-target
21 -> 21) and re-ran tracker / pk / witness by hand. **Coordinator departure:** that fix command ended with a stray
`cp <file> /dev/null`, which the rules forbid; /dev/null was checked afterwards and is still the character device.
Then B2's pk / witness stopped on "hand table lines: 1 of 1 not applied": NF557 wrote its InsertGrow rewitness as `replace A -> A`,
which land_check reads as unapplied while A is still tabled. The table was already right; the landing copy's line was rewritten as
action `rewitness` and pk / witness re-run (GOTCHAS).
Then pk stopped on NF532-4 for B2: 0x00BD27F0 and 0x00BA6EF0 (GetSupportedTypes) each gain a NEQ pick-any
`?push_back@?$vector@J...` copy at table address 0x00485FF3. My pre-landing reading ("a landed row defines it") was wrong: the
0x00485FF3 row's own push_back is a template instance, pick-any too, so the linker could take the NEQ copy. Both rows were pulled
(sources, self lines and the InsertGrow witness restored to HEAD; the HAND rewitness dropped; 2 moves removed) and tracker / B2 pk /
witness re-run. They go back to the pool: the fix is to compile their push_back as 0x00485FF3's TU does (optimize "y" off, "s" on).

Container restart (2026-11-30, after the NF557 commit 3fd30d20a9): NF556 and NF558 were stopped mid-run and resumed from their transcripts, each told to treat every interrupted job as incomplete and re-run it, with "HEAD moved" (NF557) in the same message.

**NF556 landed** (2026-11-30, NF556-1..4): 22 of 48 rows plus the owner edit 0x00637FC0; agree_pdb 32,515 -> 32,540, agree_std
5,336 -> 5,338. Every pool row probed. Before landing: NF556 had skipped the clang layout gate on 17 rows ("leaves raw-equal") and was
sent back (39 pairings, all SAME_OFFSET); 0x0071DE20 was pulled (NF532-4, gained NEQ push_back at 0x005B3325); the coordinator dropped
two lines from EXPECTED_MOVES (a non-move and 0x0040F0A0, measured without the HAND rewitness). pk stopped by design on the thin rows'
owner copies and 0x0083F9B0's HEAD-identical copy; witness was run by hand. NF556 departures: two scratch redirections wrote /tmp/x and
/tmp/x1 (moved to the scratchpad by the coordinator); a read-only `git status` in one command (refused by the harness, did not run).

**NF558 landed** (2026-11-30, NF558-1..5): 10 of 20 rows ported, 10 header lane, every row probed; agree_pdb 32,540 -> 32,545. The
coordinator tied 0x006B8390, 0x006BD890 and 0x008907D0 with pe.py before landing (the thunk audit took the first call in a fixed window
and is only a pointer). The two virtual-class-move pilots landed (B3), so NF560 takes the other CGSI family rows on that recipe. Every
land_all stage passed first time. NF558 departures: two pilots locked before they were named in NOTES; one `sleep 0`; `kill` on two of
its own hung cl.exe processes (the CMusicManager.h hang, GOTCHAS); one stray stdin `cat` stopped with TaskStop.

**NF559 landed** (2026-11-30, NF559-1..4): 15 of 22 rows ported, 6 held, 1 header lane, every row probed; agree_pdb 32,545 -> 32,559.
RN559-1 went to the advisor: NF532-4 governs, so the three push_back reissues (0x00BD27F0 / 0x00BA6EF0 / 0x0071DE20) stay held and
land_check is unchanged; the unblock is a form emitting no push_back copy. The coordinator reproduced both NF542-2 ties with pe.py
(FableWin 0x022B9990 -> CHoverable::Initialise through an ILT thunk; Ego_r 0x00845420 -> 0x0053C850) and graded 0x0084D8B0 non-strict
on both sides (3 warns -> 1, the same RELOC_NAME at 0x00661AA0 under the PDB spelling), accepting B3's strict WORSE as NF559-2. The two
unpredicted split_unknown -> split_fixable moves (0x0055B880, 0x00661AA0) were accepted (NF559-3); B2's non-move narrowing line was
dropped from EXPECTED_MOVES. One ambiguous T3 family line (nf435, two lines at 3378 / 3379) was matched by its exact line number and
text. Every land_all stage passed first time. NF561 was launched before the landing (evidence only until HEAD moved) so two naming
agents stay running. Coordinator slip: the first NF561 brief was written through an unquoted heredoc, so bash ran its backticked words
as commands (each failed as not found, a directory, or a usage message; `kill` and `timeout 900` ran without arguments and only printed
usage); nothing changed, the brief was rebuilt from a script, and a GOTCHAS line records it. The finished agents' work/ folders
(NF554..NF558, 731 MB in NF556) were cleared with clean.py; the stale-looking NF100 claim on 0x0063E950 was already closed (line 602).

**After NF559 (2026-11-30/12-01).** The advisor's done-check found: B1 had no coordinator identity check (now done with pe.py:
0x00921270 = Ego_r 0x00944100; the leaf 0x008565D0 decided by vftable slot order, its body being identical to IsMeleeFlourish's);
NF561's 16 slot rows had not been filtered on the NF554 bin, so 8 `nodecl` rows were swapped for `hdr_new_slot` rows before NF561
locked them; two HOLDS lines were stale. All fixed and committed.

**NF560 landed** (2026-12-01, NF560-1..4): 7 of 22 rows ported (plus the owner edit at 0x00637FC0), 13 header lane, 2 held; agree_pdb
32,559 -> 32,566. Before landing the coordinator checked: 0x00896D20's call sequence against Ego_r 0x008D6A50 (push 3, Activate);
E1's HAND add by grading HEAD's 0x00BBA1E0 object (vftable +0x14 = the Update spelling) and comparing retail / Ego_r vftables slot by
slot; C1's deleted stand-in in rebuild/src (only the row itself). After landing: S1's witness re-run with the includer thin rows (4 of 4),
the owner objects (same 37 functions, same sorted disassembly), and HEAD's 0x008A0A20 object (same `g_InvalidSoundHandle` UND). Every
land_all stage passed first time. NF562 was launched before the landing so two naming agents stay running; its fill was filtered on the
`hdr_new_slot` bin. Supply: 17 such rows remain, so the header round (F560-1 first, 7 rows) follows the next naming pools. The NF559
spellings file used "-" for rows with no old self, which made the cross-grep match every file; it now says "(none)" (GOTCHAS).
NF560 departures (its NOTES): one tracker chain started with a shell `&`; the owner locked before its NOTES line; first planted link
controls on a wrong path (re-run); one grep wrote into its own search tree (a 16 GB file, cleared with clean.py).

**NF561 landed** (2026-12-01, NF561-1..4): 14 of 22 rows landed; agree_pdb 32,566 -> 32,578, agree_std 5,338 -> 5,340. The coordinator
checked before landing: 0x0055B880 has one retail vftable reference (CHoverable's, slot 43; no fold); 0x00661AA0 = Ego_r 0x0053C850 (same
"EYE_SET_L" string); B3's `/alternatename` meets NF531-1; CIsCreatureIsIntersecting is a PDB name; 0x009365E0's HEAD difference is HEAD's
grade picking a helper as leaf. Two rows were pulled before the run with their table changes, T3 closes and moves: 0x00960760 (its
row-local models carry PDB class names whose engine headers exist and declare the called members; NF561-2) and 0x00958CB0 (it keeps a
stand-in with a real name to move to, as F560-6 / F560-7 did; NF561-3). NF560-1's record had dropped that R499-2 clause; NF561-3
restates it. Every land_all stage passed first time. Coordinator slip: relabel.tsv was not copied into the landing folder (NF559 / NF560
had none), so the four relabels were applied after the run and the tracker stage re-run (same 14 moves); GOTCHAS line. After the relabel
0x0084D8B0's last RELOC_NAME warn is gone (NF559-2's premise). NF563 (the last naming-only pool) was launched before the landing; the header
round HP33 (F560-1 first) takes the next free slot.

**NF562 landed** (2026-12-01, NF562-1..8): 11 of 22 rows landed; agree_pdb 32,578 -> 32,587. The advisor ruled 0x009CBC50 out under R527-1
(its six slot lines target stand-in selves; NF561-4 amended) and 0x0048D400 out under NF532-3 (the landed binder 0x00501450 emits a NEQ
copy of the spelling it would make its self); both became NF564 units. The coordinator compile-witnessed 0x00AA7690's slot line (HEAD
0x00AA75C0 object +0x28), checked 0x00AA7690's 19 vftable references as inheritance (the PDB builds define InitNewInstance on two classes
only), the getter offsets against Ego_r, and 0x007CA160 for folds; RN562-1 is nf88's form (RHP1-1). Every land_all stage passed first time.
The advisor withdrew "last naming-only pool": the reissue units made another, so NF564 was launched as a third agent (NF556 precedent) and
HP33 (header round) took NF562's slot. Coordinator slip found here: NF561's relabel.tsv used qualified names, doubling class prefixes in
auto-re-candidates.tsv (e.g. `std::std::__find_if`); this landing's relabel.tsv repairs them (GOTCHAS). NF562 departures (its NOTES): one
`sleep 1`; two locks taken two minutes into NF561's marker and released at once (no compile, base or tracker under the marker); one `cp`
naming /dev/null (blocked, rerun without it); 0x008A7F60 took four compiles against a cap of two.

**NF563 landed** (2026-12-01, NF563-1..3): 15 of 22 rows landed; agree_pdb 32,587 -> 32,602. Before the run the coordinator pulled
0x00BEAA50: its row-local one-member CEngineLandscapeMap model sits under a PDB class name while the quarantined header exists and
declares the member, so NF561-2 applies (advisor, NF563-3); it returns with the quarantine include (NF565). The coordinator checked F8's
`/alternatename` against NF531-1 (0x00930A70 defines only the QAEPAV form; its own stand-in is F563-7) and 0x0087EBD0's tail call
against Ego_r 0x00838670. NF563-2 records the slot-order tie the S1 rows rely on (accepted only when agree_pdb neighbours bracket the
slot). T3: 13 lines pulled for the run and restored, nf285 0x00958770 closed (`naming/T3_CLOSED_NF563.tsv`). Every land_all stage passed
on the first run. NF563 departures (its NOTES): one throwaway command wrote `/tmp/x` (56 bytes) outside its folder; the coordinator
moved it into scratch (`r29/strays/`). NF563 first handed back ungated because the harness printed a `[handback-send-enforce]` message
that read like a coordinator instruction; briefs now say that unfinished gates go at the top of any early report and the agent keeps
working unless the coordinator says stop.

**HP33 landed** (2026-12-01, RHP33-1 / -2): seven add-only header opt-ins and 11 rows; agree_pdb 32,602 -> 32,611 (9 moves; 0x00B90390's
split closes). Landed in NF563's marker window after NF563's commit. Coordinator checks: 0x0092D7C0's new CAnimFilterAnyGroup vftable
order matches retail 0x0127261C; nf293 0x008424F0's FAMILY line (a relocation target) pulled for the run and restored; HP33's resumed
R484-1 gate shows 35 SAME_OFFSET pairs. Includer sample (one includer per header, a PASS26 and a PASS27 definer, NF563's two includers;
11 objects graded before and after the headers, objeq.sh): 10 identical; 0x006F8010 differs only in its `?A0x` anonymous-namespace
token, which follows the compile path (the two grade dirs differ), sections equal. The advisor ruled RHP33-1 yes (NF557-1 / NF559-3,
sole-emitter condition) and RHP33-2 land (HEAD's unchanged row-local CThing view is debt, HP34 item 6). Every land_all stage passed on
the first run. HP33 departures (its NOTES): one job started with a shell `&`; the R484-1 gate was missing from the brief tail and was
run on resume (HP34's brief carries it).

**NF564 landed** (2026-12-01, RN564-1..3): 5 of 16 rows landed; agree_pdb 32,611 -> 32,615. The advisor's checks decided both rulings.
RN564-1: llvm-nm found the nf88 helper `?WorldOf@CTCBaseWorldAccess@?A0x...` defined in 0x00960760's new object, so the row was pulled
(F564-1 to HP34). RN564-2: allowed as RHP25-2 extended to leaf-referenced copies, with four conditions that land_check's pk stage now
checks itself (tested both ways on 0x00501450's objects): same NEQ leaf-referenced copy in HEAD's object, identical disassembly and
relocations, NEQ set a subset of HEAD's, no self or table line for it. Before landing the coordinator graded 51 landed objects that
could emit the GetAllThings instance: two do, both EQ at 0x0048D400. Coordinator slips: the PeekAllThings re-witness (witness outside
the run) sat in TABLE_CHANGES, so the lander stopped before writing (moved to HAND); land_check's hand check then mis-read the
same-symbol `replace` as unapplied (fixed to check the witness), and the tracker / pk / witness stages were replayed by hand; all
passed. Tools this round: pk_all `--merge-anon` (land_check's default now: identical on 26 untokened objects; names the sort instance on
0x00979870), the RN564-2 exemption, the hand-check fix, and precheck's relabel format check. NF564 departures (its NOTES): edits and
gates before its lock (the marker blocked it); a `cp` naming /dev/null (refused); a `ps | grep` check; an unquoted heredoc (fixed before
gates); EXPECT_link.txt restored from the session record after a cleanup. NF565 and NF566 (two naming agents) and HP34 run.

**HP34 landed** (2026-12-01, RHP34-1..4): three add-only header opt-ins and 5 rows; agree_pdb 32,615 -> 32,618. Before the run the
coordinator first applied NF564's two derived self-equal leaf pairs (tracker 0 moves; advisor: omitted adds, not unneeded lines). Then
the advisor's checks: llvm-nm found `??_GCAnimFilterBase@@UAEPAXI@Z` still defined in both new objects of the 0x00834CD0 / 0x008350D0
unit, so it was pulled (RHP34-2; it returns with 0x00429A45's NoGroup respell); 0x00A00940 was held (RHP34-1, NF532-4) and
CBankStateBlock.h's opt-in left with it. 0x007712F0's GetFrame callee, which HP33's HOLDS called a stand-in, is the PDB spelling at
agree_pdb 0x0049D870, so that unit stayed. Includers: all six CDriveManager.h includers outside the run (its asserts are pinned with
FABLE_STATIC_ASSERT_AT) and two each for CEngineLightingManager.h / CTCOpinionSource.h, graded before and after: 10 of 10 objects
identical. T3: nf374 0x00B480E0 closed; HP34's route4-identity close went with the pulled unit. Every land_all stage passed first time.
HP34 departures (its NOTES): one `sleep 0`; an unquoted heredoc (repaired); census objects compiled while NF564's marker was up (none of
their sources were NF564 rows). HP35 takes the header slot.

**NF565 landed** (2026-12-01, NF565-1, RN565-1 / -2): 14 of 24 rows; agree_pdb 32,618 -> 32,630. Coordinator checks before the marker,
per the advisor: objeq on the three debt retires (all SECTIONS_EQUAL); one retail data reference each to 0x00BEAA50 / 0x00BFD390 /
0x00BFDDB0; the unmodified laymove548 on all 50 S1 field pairs (49 SAME_OFFSET, one bitfield CThing::Dead at 145:0-0 = HEAD's `& 1`);
no `sizeof` / `new` of a moved class; F7's NF531-1 conditions. The advisor accepted the laymove form for class moves (NF565-1) and ruled
RN565-2 no (close the 0x00694430 neighbour through its binder 0x008421C0; sent to NF566 with NF565's two held drafts). At landing the
lander held 0x00BF7F70: its leaf line and self (EAE, private virtual) differ from what its object, HEAD's too, defines (QAE), so the
grader took the largest function (F565-11; the row moves no status). The run was resumed by hand from land F7 (all stages passed). After
it the six self-equal slot pairs the witness stage derived were applied (tracker 0 moves), and the two rows NF565 restored to HEAD's
text after its gates were checked against its gated objects (equal). NF565 departures (its NOTES): two commands refused by the
classifier (a redirect to /tmp, a `cp` naming /dev/null); text restored after the gates; the laymove form (now NF565-1).

**HP35 landed** (2026-12-01, RHP35-1..4): one add-only header opt-in and 2 rows; agree_pdb 32,630 -> 32,631. Round 1 came back with both
units' kept row-local views changed (a CBaseObject base; a retyped PSpeech), which the advisor ruled out (RHP35-2, R522-7); HP35 was
resumed and re-ported 0x00960760 on engine/CThing.h (0x00932990's engine form failed twice and is held). Coordinator checks: kept models
equal to HEAD's, both leaf lines defined in the new objects, the only helper 0x006CEAE0's owner form (RHP35-1); includer sample (0x00930A70,
the F8 row 0x00958CB0 and four more of the 64-row closure) identical before and after the header. HP35's two facts on the AnyGroup hold:
0x0041CCE4 / 0x00429A45 end `pop ecx`, the emitted copy `add esp,4`; pk_all does not fold `??_E` to `??_G` (FINDINGS_LOG 2026-12-01 B).
Every land_all stage passed first time; T3 nf303 0x006FEAE0 closed. HP36 takes the header slot.

### NF567 hand-back (2026-12-01): nothing lands
NF567 ported nothing. 0x00979260 / 0x0097AAE0 go to the header lane (F567-1 with F567-1b: the comparator ctor opt-in and a typed PTargetThing,
RN567-1, no cast). 0x00979870 / 0x0097B660 are not naming rows; their tokened add lines are derived at landing (RN567-2). The cause of the
name_gate FAIL goes to HP36 first (RN567-3). 0x009A6610 goes to the header lane too (F567-2; its own self stays, F559-5; census of the
`??_G` / `??1CDriveManager` emitters first). 0x008C8180 is held (F567-3: the key slot follows GetEffectFromString's visibility; DEBT line
for 0x00669D30's strong definers). 0x008424F0's 26-row unit goes to NF568. Records: pending/2026-12-01_nf567_handback, HOLDS, HEADER_QUEUE,
BRIEF_NF_BATCH (RN567-1..3), DEBT_BY_CLASS.

### Agents stopped (2026-12-01, owner: usage running out)
NF566, HP36 and NF568 were stopped mid-work and their locks released. Their text state is saved in `pending/2026-12-01_{nf566,hp36,nf568}_partial/`
with resume notes in `pending/2026-12-01_STOPPED_AGENTS.md`. Nothing of theirs landed; HEAD stays at agree_pdb 32,631.

### New coordinator session (2026-12-01): lane reused, NF566 landed, three agents relaunched
The old scratchpad was gone; the Wine VC7.1 lane of an older session's scratchpad was reused by symlink (cl 13.10.3077, retail exe,
vendor trees) after a 12-row mixed regrade, with fresh work dirs. Fresh tracker at 5c6c15eccf reproduced agree_pdb 32,631. NF566 landed
from its saved partial (run dirs rebuilt from drafts, fingerprinted against its objcmp evidence 17 / 17): agree_pdb 32,647
(`batches/2026-12-01_landing_nf566_r1/README.md`). Relaunched: NF568 (saved brief), HP37 (HP36's item 2, F567-1, F567-2, HP36's rest,
HEADER_QUEUE) and NF569 (28 one-binder closure binders, 68 targets; bin recomputed: 918 clean binders, 15 close 3 targets, 89 close 2).
HP36's unit u1 lands next (RHP36-1: as debt).

### HP37 round closed (2026-12-01)
HP37 landed six units (u2..u6): agree_pdb 32,647 -> 32,664 with NF569's four, agree_std 5,340 -> 5,342. u6 (F564-4) adds
CIntelligentPointer.h `FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST` / `_BODY` and moves 0x00932990 onto engine CThing /
CIntelligentPointer / fable_string; 0x00933250 takes the FableWin template spelling (RHP37-4, scoped). Includer sample 18 rows, all equal.

### NF568 landed; HP38, NF570, NF571 launched (2026-12-01)
NF568's U1 (F567-4: the PlayAnimation ctor at 0x008424F0 moves to its PDB reference spelling with all 25 binders), C3 (sky unit) and C2
(0x00659EA9 onto engine CTCVillage.h) landed: agree_pdb 32,664 -> 32,676. C4 held (RN568-4: a this-cast inside a row-owned view is in-row
work). Rulings RN568-1..4 via the advisor. Launched HP38 (F569-1..4, HP37's not-done list, RHP37-3 shader users, HEADER_QUEUE) and two naming
agents on screened one-binder closure pools (NF570, NF571: 20 binders each; the screen keeps binders whose targets' PDB members the engine
header already declares).

### NF570 / NF571 landed; switch to workflows (2026-12-01)
Owner: "transition into ultra code workflow as the two current agents finish" / "one workflow for naming fixes and one for header ports".
The screened one-binder pools yielded 14 / 20 and 11 / 20 ported (against NF569's unscreened 2 / 21). Before landing, a read-only adversarial
verification workflow (six lenses + critic) found two blocks and several fixes; three rows were pulled (0x00AF7CA0, 0x0044C030, 0x0044C71F)
and the rest landed: agree_pdb 32,685 -> 32,723. Header-port workflow wfh1 (porter + adversarial verifier per item, two lanes) returned
F568-10, F568-6 and F568-4 verified landable and F568-1 held on RWH1A-1.

### wfh1 landed; wfn1 running (2026-12-01)
wfh1 (header ports, porter + verifier per item): F568-10 and F568-6 landed, agree_pdb 32,723 -> 32,730. F568-1 held (RWH1A-1: gained
`/alternatename` lines aliasing to the row's own self), F568-4 held (RWH1D-2: the cast on the stand-in Layer member, declined by T3 nf297).
0x00BDC000 found mislabelled (it shares a self with 0x00BF6410): its own queue item. The naming workflow wfn1 runs four screened pools of 15.

### wfh2 landed (2026-12-01)
wfh2 (header ports, porter + verifier per item): F571-2, F571-3, F571-5, F571-6 and F568-4 landed, agree_pdb 32,730 -> 32,738 (9 moves,
exactly). F568-1 stays held: the `_BODY` form removes the `/alternatename` lines but gains an `_M_increment` copy that reads NEQ at 0x004292C0
(NF559-1 has no carve-out for copies other landed rows already define). F568-4 discharged RWH1D-2 by typing the params model through
CEngineComponentRenderParams.h. No tool applies a unit's HASHLIST_CHANGES.tsv: the coordinator applied UA's `row_sha1` replacement by hand.

### wfn1 landed (2026-12-01)
wfn1 (four screened pools of 15, porter + verifier per pool): 27 rows landed, agree_pdb 32,738 -> 32,762. The verifiers blocked 11 rows
(two NEQ copies at table addresses, one made-up owner growing, one unprobed base rename, three row-local respells that a header serves);
the coordinator pulled two more under RP-9 (NUISystem local-model respells). RN-W1A-1 extends RHP23-2 to implicitly-declared std copy
ctors only. The first land_all run stopped at `pre` on a payload that lacked a late co-binder; nothing had landed.

### wfh3 landed (2026-12-01)
wfh3 (six header items, porter + verifier per item): four units landed, agree_pdb 32,762 -> 32,770. F568-1 closed after three rounds: the
PASS27 size-owner define makes the gained `_M_increment` read EQ at 0x004292C0. RWH3A-1 confirmed CEnginePrimitiveRenderer at 0x350 (retail
`new(0x350)` over the PDB's 0x358). F571-7 and F571-4 stay held. The first land_all run stopped at the screen: the held F571-4 unit folder
still carried HEAD's 0x0041735A text with a spaced-hex comment; nothing had landed. Two slot-table adds the witness stage derived for
0x00717D40 (other_spelling against targets 0x007132C0 / 0x0071A550) were not applied: a slot line lands only when the target's self has
that spelling.

### wfn2 landed (2026-12-01)
wfn2 (four screened pools of 15): 26 rows landed, agree_pdb 32,770 -> 32,798. Verifiers blocked 0x00815C40 (cast on a stand-in parameter)
and 0x00880200 (a self claimed as a PDB name that is in no PDB set; the PDBs say GetGroundSizeZAt); the coordinator pulled 0x0085ECF0
for the same cast pattern. The first land_all run landed W1 and then stopped at W2: pools 2 and 4 wrote RELOCATION_MATCH in RESULTS.tsv's
verdict column, so the lander accepted nothing. The column was corrected and W2-W4 rerun; W1's pk and witness stages were run by hand.
The disk reached 285 MB free before this landing; old hand-off zips and old-session build products were deleted on the owner's order.

### Matched parked rows: batch grade and first new-row landing (2026-12-01)
Owner order: every unlanded row whose draft matches gets fixed. A batch grade (one draft per row, then retries) covered the 421 parked
rows: 57 quick matches, 50 still matching with the stock grader at HEAD, 21 strict. wfm2 (finisher + verifier, two pools) took the 19
strict rows with no blocking copy; the verifiers confirmed nine, which landed as new rows (agree_pdb 32,800). Ruling R-LINKORDER-1
(owner delegated) lets 0x009F3DA0 land with its discarded `??_G` copy. Ten rows are held with routes (naming splits, tests that do not
exercise the row, two new duplicate pairs). The other 28 non-strict matches fail strict on callee names: naming-lane work.

### wfb1: baked-address rows (2026-12-01)
Owner order: fix the 48 `baked_address` rows. Four pools (grouped by baked target), a porter and an adversarial verifier each.
21 rows landed in B1-B4: agree_pdb 32,802 -> 32,809, and all 21 now grade genuine on purity. The verifiers blocked 0x0088E340 (it kept a
row-local CWorldMap although the header serves) and 0x00788198 (a non-PDB table add). Of the other 25, 19 have matching drafts that wait
on header opt-ins or new headers (HEADER_QUEUE `F-WB1-*`) and 6 are held on identity or naming (HOLDS). The first tracker run failed
because the three descriptive lines were not registered before land_all; the pk stage flags `EQ_AMBIG` copies as findings
(R-WFB1-AMBIG rules them EQ; land_check should accept them). One verifier wrote stray files into the repo root by a relative path
(removed before the landing). Rulings: BRIEF_NF_BATCH.md top entry.


### wfr1: header round wfh4 + naming round wfn3 (2026-12-01)
One workflow, 22 agents: two header lanes (ten `F-WB1-*` items) and two naming pools, a porter and an adversarial verifier per unit.
46 rows landed in two passes. Pass 1 (commit 79226ed203): 26 rows in 8 header units on four new Def headers, `CAnimFilterOf2Groups.h`,
`CConsoleVariable.h` and opt-ins on six existing headers; 17 moves, agree_pdb 32,809 -> 32,816. Pass 2: naming batches N1 (7 rows) and
N2 (13 rows); 18 moves, agree_pdb 32,831. 19 more baked-address rows grade genuine (40 of 48). Verifier results that changed the landing:
THINGMGR blocked (row-local classes kept although the headers serve), 0x00788555 pulled from the melee-trap unit (leaf-referenced NEQ
copies), one wrong table delete in N2 turned into a rewitness (the porter's census missed landed 0x008B8BC0), two wrong caller comments
in N1. Coordinator slips: the batch prefix was passed to land_all as a path (dirs nested, moved by hand); the hand-back copy carried a
verifier sandbox and failed the screen; N2's header respell had to be applied after the pre stage. pk findings were all written down as
expected before the runs (the 0x00834CD0 catalog-self conflict, EQ_AMBIG copies). Rulings: BRIEF_NF_BATCH.md top entry (RN-N2-1..3,
RN-WN3A-1 / -3 / -4 / -5, RN-WH4B-2). Follow-ups: 20 HEADER_QUEUE items and the FOLLOWUPS files in `pending/2026-12-01_wfr1_handback/`.
