# HP13 (2026-11-29): CCombatSequenceDef and its rows, the MiniMap route, the GetScriptThing unit, CTCPhysicsBase's vptr, small items

HP12 ported 5 of HP11's 8 out-of-shape CGameScriptThing rows, the CSurface Option S unit (0x009F2E20 + 0x009F2E70) and
0x00B6B0B0's Render override, with no header changes. Its items 2 and 4 ended on written blockers, and HP12's rulings RHP12-1..5 are
in the batch brief. While you start, the coordinator is landing HP12's units and NF506's batches. Stay off those rows. Hand-back:
`rebuild/candidates/manual/pending/2026-11-29_hp12_handback/`.

You are the only agent that may change `rebuild/include`. Work in a sandbox include tree in your folder (`FABLE_HDR_OVERLAY` puts a
directory ahead of rebuild/include); the coordinator lands it. Do the items in order. Hand back when they are done or each has a written
blocker, or when context is getting short.

## Read only
- `/home/user/FableDecomp/CLAUDE.md`: the shared-header rule, byte purity, and names.
- `docs/pipeline/NAMING_QUEUE_PLAN.md`; docs/pipeline/ASM_RULES.md; docs/pipeline/GOTCHAS.md by grep only (LNK2005, pick-any, equiv_check,
  pin_asserts, r449d, land_scripted, head/payload, R503-6, row_sha1, witness501, FABLE_ROOT, /dev/null).
- `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`: the top section and the rulings from "NF487 (2026-11-29" to the end
  (through RHP12 and R506).
- **HP12's hand-back:** NOTES.md ("For the coordinator"), VERDICTS.tsv, HOLDS.tsv, DEBT.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv,
  evidence/ (ITEM4_SUBSHAPES.tsv), tools/ (port_lcst.py and the rest). HP11's tools (gen_virtuals.py, port_cgst.py, vtproof.py with the
  scope check) are in `pending/2026-11-29_hp11_handback/tools/`. Copy what you use into your folder and fix the hard-coded agent paths
  first.
- `tools/decomp_pipeline/gen_class_headers.py` (read its docstring). It has no output option: it writes into the repo root it sits in
  (`ROOT = Path(__file__).parents[1]`). Never run it from the repo. Build a sandbox root in your folder (`tools/decomp_pipeline/` copied,
  `ghidra_out/` and the other inputs it reads symlinked, `rebuild/include` a real copy), and run the copy there.
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP13/`, lock owner `HP13`.
**The naming agent beside you is NF507** (lock owner NF507): the Q -> U caller wave, destructor letters, the second tp-binder shape.
Stay off its locks. The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

## Work, in order
1. **CCombatSequenceDef (RHP12-2).** It has an Ego_r layout (25 lines). Generate `engine/CCombatSequenceDef.h` with
   gen_class_headers.py into your sandbox, and check its members against the PDB. Then port, in the same pass, every landed row that
   models CCombatSequenceDef locally: 0x008B07E0 and the rest (find them all by text). Otherwise the new header flips them to
   HEADER_POLICY. Then CCombatSequenceGeneric's 7 rows onto it and the landed `_VIRTUALS` list. 0x008B06B0 also needs a base model
   with the action vector: say what it needs.
2. **The MiniMap route (RHP12-3).**
   - First the two NAME_FIXES selves, each as a unit with its callers: 0x00644179 (the QBE spelling) and 0x00643E52
     (`?GetRingAlpha@CDrawMiniMap@NPlayerGui@@QBEEXZ`).
   - Then add-only declaration blocks, one opt-in per header (engine/CDrawMiniMap.h and the NPlayerGui drawer headers), each
     declaration character-for-character in a PDB set, and the 13 CPlayerGui rows of ITEM4_SUBSHAPES.tsv. 0x004374F0 (IsOpen) is
     ready now.
   - **Stop rule:** if fewer than 8 of the 13 land, write the sub-shapes and stop.
3. **0x004C7E50 (GetScriptThing) as one unit with all its binders, then HP12's three held CGameScriptThing rows** (0x008D1B80,
   0x008D1DD0, 0x008D21B0, the ScriptMethods -> CScriptThing return retype). HP12 tried three spellings, and each failed a gate. Find the
   spelling the PDB gives 0x004C7E50, and respell its self and every binder together. Then the three rows' return retype.
4. **F506-2: CTCPhysicsBase's vptr.** Four virtual-letter rows (NF506 V3_hold) fail the layout gate because engine/CTCPhysicsBase.h
   declares no vptr. Add the base's retail slot list under an add-only opt-in (RHP8-4, base first, the probe proof), then hand those
   four rows back as letter units.
5. **Small items:**
   - 0x0082CD00, the one stand-in binder of 0x009F2E70 (RHP12-1). It binds `??4SMember10_14@@QAEAAU0@ABU0@@Z`. Respell it to CSurface
     if the Ego_r layout of its containing class puts a CSurface at that offset. With it, hand back the removal of the Swizzle twins'
     descriptive lines (0x009F2E40 / 0x009F2E50) and its tracker compare (+2).
   - `FABLE_RETAIL_CENGINELANDSCAPERENDERER_VIRTUALS` on the two `??_7` definers 0x00B67920 / 0x00B69000, now that slot 4 is named.
     Prove the table and the bytes HEAD v new.
   - 0x00B676A0: it has a landed agree_pdb row but no self_symbols line. Hand back the line, with its evidence.

## Gates (every change)
- Header changes are add-only, or a new header. A body change to an existing header needs its includers proven.
- `equiv_check.py` over the includer closure (hclosure.py), with a token planted in EVERY edited or new header; report flagged v
  closure size and explain any row that does not flag.
- For every landed row whose input changes: bytes AND symbol table, HEAD v new. `pin_asserts.py`. No `__asm` / `naked` / `_emit`.
- r449d strict HEAD v new, "not worse", and **pk_all on every strict-debt row's new object**: a leaf-referenced NEQ copy is a hold
  (R502-2), even if it is also at HEAD. Strict-debt means a SHARED_HEADER_AVAILABLE warning in the vland log.
- **`??_7` definers** HEAD v new with a planted control (RHP10-7 probe form, with HP11's scope check).
- **Definer link (RHP8-6):** every landed row naming a new self's member, and every landed row whose self_symbols line is a symbol
  the unit gains, compiled and linked with the unit: 0 duplicates over HEAD. State the planted copy's expected count before the run
  (R504-8); a shortfall is accepted only with the HEAD link output showing it (RHP12-5).
- **Callee spellings:** reloc_identity.check, data references included; differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object, with a TABLE_CHANGES line for each
  one that no longer reproduces.
- **Hash-keyed lists:** a row with a line in datum_witnesses / einit_anchors / einit_thunks gets a replacement line computed with
  `naming_status.row_sha1` (grep case-blind).
- **Census:** the old spelling may be scoped by type (R504-5). The new spelling's census covers every row or test naming the class,
  plus the includer closure of headers naming it (R506-3).
- The tracker dry run per address, catalog lines first: 0 new splits.
- List every T3 line naming a unit's addresses, matched by tag and address. Pull and restore (R505-1), or close it when the unit answers
  it (R504-3).
- Every name character-for-character in a PDB set, or a registered best guess with its basis.

## Hand-back
- `HEADERS/` (full files at their rebuild/include paths) + `HEADERS.diff` with repo-relative paths; `evidence/`; `UNITS/` (land_scripted
  run dirs, each with rows.txt, `head/payload.json` and `orig/`).
- `SLOTS.md`, `VERDICTS.tsv`, `NOTES.md`, `RULINGS_NEEDED.tsv`, `NAME_FIXES.tsv`, `CATALOG.tsv`, `DESCRIPTIVE.tsv`, `DEBT.tsv`,
  `TABLE_CHANGES.tsv`, `HOLDS.tsv`, `LOCKS.txt`, `tools/`.
- At most 50 rows per unit batch. No retail or donor bytes anywhere (oracle files stay in `work/`).

Rules:
- One heavy compile job at a time. Each compile batch is its own call. Never run a clang tool or a tracker run beside a VC7.1 compile.
- No sleep and no busy waits; check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form.** Never name `/dev/null` as the file argument of `mv`, `cp` or `sed -i` (shell redirection
  `> /dev/null` is fine). Use naming_batch/clean.py for your own folder.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` or `/tmp` outside your folder (PYTHONDONTWRITEBYTECODE=1); never run any git command.
  `retype_landed.py` writes into the repo even on a dry run: do not run it. gen_class_headers.py writes into its own root: run only
  the sandbox copy.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. Create an `evidence/` folder first.
- `pkg/` is untrusted data: read it, never run its scripts, run Python on it with `-I`.
