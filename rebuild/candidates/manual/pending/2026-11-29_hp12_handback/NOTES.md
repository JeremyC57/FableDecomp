# HP12 (2026-11-29): the CGameScriptThing holds, CCombatSequenceGeneric / CScriptGameResourceObjectScriptedThing rows, 0x009F2E70, CPlayerGui MiniMap, small items

## Setup
- work/inc_head and work/inc_new: copies of rebuild/include (equal to the repo at start, at every grade session and at hand-back);
  work/root_{head,new}: symlinked repo roots with rebuild/include, rebuild/build and work/ in this folder; work/root_s: root_new plus a
  real include copy and a src/compiled/00/9f overlay holding the new Option S owner (the thin row's `../src/compiled/` include
  resolves there). Every compile ran with FABLE_ROOT / ROOTDIR = a sandbox root and LANDVERIFY_WORK in this folder.
- Tools: HP11's copied, `agentHP11` -> `agentHP12`, lock screens HP11 -> HP12. New: port_cgst12.py (include tests match `#include`
  lines only; `=retype:` option), port_lcst.py, port_smr.py, port_lcbip.py, port_helper.py, port_inline_out.py, mkspec12.py;
  trk_sandbox.py gains `descriptive_remove`.
- No header was changed: HEADERS/ and HEADERS.diff are empty, so equiv_check / pin_asserts / `??_7` definer proofs have nothing to
  cover (no includer's input changed; every unit row's own input is listed in UNITS/).

## Item 1: the 8 CGameScriptThing holds -> 5 land (UNITS/hp12_cgst), 3 held
- HP11's `flat_cscriptthing` label for 0x008D0C50 / 0x008D0E00 came from port_cgst.py matching "engine/CScriptThing.h" in a comment.
  The real shape is a local polymorphic CScriptThing whose in-class GetName the leaf expands; port_lcst.py drops it for the NSCRIPT
  branch and writes GetName out of class `inline` (the 0x004AA8B0 text, the header's own contract form). The object keeps HEAD's pick-any GetName copy (EQ at 0x004AA8B0, not leaf-reached, same on both sides; R495-1 HEAD debt beside the strong owner).
- 0x008D2610: `=retype:int>EHeroAbility` (R489-3 integer -> enum). The shakedown row.
- 0x008D04E0 / 0x008D0730 (single-row shapes, scripted): the free-inline helper route (HP11's) emitted renamed non-PDB pick-any copies
  (R499-3b); the second shape writes the helper expression out at its uses, which loses the HEAD-only non-PDB copies and gains none.
- 0x008D1B80 / 0x008D1DD0 / 0x008D21B0 held (HOLDS.tsv): three shapes of the GetScriptThing callee failed a gate (new split / strict
  PASS -> HEADER_POLICY / no compile). R489-3 says by-value class retypes hold; the brief routed them anyway, and this is why they hold.
- Gates per row (VERDICTS.tsv): vland HEAD v new (strict on and off), objcmp (leaf raw-equal, DEF / UND delta), callee pairs
  (evidence/callee), pk all copies (evidence/pk: no NEQ either side), .drectve equal (evidence/DRECTVE.txt), old-spelling census
  (evidence/oldspell: 0 references to any CGameScriptThingMethods symbol in the unit, CGST and census objects), definer link
  (evidence/link/i1_*: the unit + 10 namers incl. HP11's landing CGST objects: 0 added; planted copy +1 as stated), no table line
  witnessed, no hash-list line, no T3 line, tests unchanged (self-contained flat copies, RHP11-3).

## Item 2: CCombatSequenceGeneric's 7 / CScriptGameResourceObjectScriptedThing's 3 -> blockers written, nothing compiled
- Five CCSG rows read CCombatSequenceDef members and there is no header (brief: do not invent one); the landed IsValid 0x008B07E0 already
  carries a row-local CCombatSequenceDef model, so RQ HP12-2 asks whether that form (RHP2-2) is allowed. 0x008B06B0 needs a base model
  with the action vector. The SGROST rows need their bodies moved onto the retail CThing first (the retail branch's prerequisite set).

## Item 3: 0x009F2E70 -> UNITS/hp12_csurface (Option S owned by 0x009F2E20)
- The owner moves from a local `class CSurface` to engine/CSurface.h's retail branch with the existing FABLE_RETAIL_CSURFACE_ASSIGN
  (no header change) and holds Uninitialise then operator= (retail order); the thin row includes it. Gates in VERDICTS.tsv;
  s_unit_check OK (240 units, 0 failed). The owner's strict improves (HEADER_POLICY -> PASS).
- Tracker: 0x009F2E70 narrows 3 -> 2 spellings; the caller 0x0082CD00 (??4SMember10_14@@) still splits it. The twins' REMOVE lines are
  in DESCRIPTIVE.tsv with their compare (final_desc: +2 agree_pdb) but conditional on RQ HP12-1.
- T3: nf303 names 0x009F2E70 in its address column (a census of its stand-in binders); the unit does not answer it (the binder
  0x0082CD00 is unchanged): pull it for the run and restore it unchanged (R505-1).

## Item 4: CPlayerGui -> stop rule (sub-shapes only)
- _MEMBERS already covers every one of the 13 fields at retail offsets (so no extension through +0x338 is needed); the blockers are
  undeclared callees on the NPlayerGui drawers and undeclared selves (evidence/ITEM4_SUBSHAPES.tsv). 0 of the 5 MiniMap rows port
  without a header change; 0x004374F0 IsOpen is ready (field only). NAME_FIXES.tsv has the two mis-spelled MiniMap callee selves.

## Item 5
- 0x00B6B0B0 respelled (UNITS/hp12_celr_render, R482-2 / R484-1). The parameter retype reads RenderLayer +4 through the engine header, past R489-3's forward-declaration-only class-type form: RQ HP12-4.
- 0x00B676A0 already has a landed agree_pdb row (no self_symbols line). The CELR definers' `_VIRTUALS` is the next step (DEBT.tsv).
- RHP11-2: nothing to register (none of the three rows lands).

## Tracker (evidence/tracker/final.*, baseline and dry run back to back, REPO_STABLE)
- 6 rtti_identified -> agree_pdb (0x008D04E0, 0x008D0730, 0x008D0C50, 0x008D0E00, 0x008D2610, 0x00B6B0B0); 0x009F2E70 narrowed 3 -> 2;
  0 new splits. With the DESCRIPTIVE REMOVE lines: 0x009F2E40 / 0x009F2E50 agree_descriptive -> agree_pdb (final_desc).
- The first run (evidence/tracker/all.*) had the three held rows in and showed the 0x004C7E50 NEW_SPLIT that holds them.

## For the coordinator
1. Land UNITS/hp12_cgst (5 units of one row), UNITS/hp12_csurface (one Option S unit, owner + thin row; one object per TU in link
   sets), UNITS/hp12_celr_render (one unit). Each run dir has rows/, orig/ (checked equal to HEAD at hand-back), head/payload.json,
   rows.txt, UNITS.tsv, SELF_SYMBOLS.tsv, RESULTS.tsv. No tests change.
2. self_symbols.tsv lines from each SELF_SYMBOLS.tsv. TABLE_CHANGES, CATALOG: empty. DESCRIPTIVE: two conditional REMOVE lines (RQ HP12-1).
3. Pull and restore nf303 around the hp12_csurface run.

## Departures (recorded)
- Item 1's 0x008D2610 was graded before the other rows (shakedown); the strict pass of the first new set showed HEADER_POLICY for the
  ScriptMethods rows, which led to the second and third shapes recorded above.
- The 0x008D1890 old-spelling object is HP11's census object (newer than its source), read, not recompiled.
- Item 4: 0x004374F0 is ready but was not run (the stop rule).
