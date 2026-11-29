# HP12 (2026-11-29): the CGameScriptThing holds, CCombatSequenceGeneric's and CScriptGameResourceObjectScriptedThing's rows, 0x009F2E70, CPlayerGui's MiniMap rows

HP11's derived-class route worked. gen_virtuals.py wrote three derived-header override lists with no hand edit:
- CGameScriptThing, 79 of 79 slots;
- CCombatSequenceGeneric, 20 of 20;
- CScriptGameResourceObjectScriptedThing, 31 of 31.

30 of the 38 CGameScriptThing addresses ported by script. The three headers are in the tree now
(`batches/2026-11-29_landing_hp11_headers/`), and the coordinator is landing HP11's two units (the 30 CGST rows and the MsgIsHitBy
unit) while you start. Stay off those rows. Hand-back: `rebuild/candidates/manual/pending/2026-11-29_hp11_handback/`.

You are the only agent that may change `rebuild/include`. Work in a sandbox include tree in your folder (`FABLE_HDR_OVERLAY` puts a
directory ahead of rebuild/include); the coordinator lands it. Do the items in order. Hand back when they are done or each has a written
blocker, or when context is getting short.

## Read only
- `/home/user/FableDecomp/CLAUDE.md`: the shared-header rule, byte purity, and names.
- `docs/pipeline/NAMING_QUEUE_PLAN.md`; docs/pipeline/ASM_RULES.md; docs/pipeline/GOTCHAS.md by grep only (LNK2005, pick-any, equiv_check,
  pin_asserts, r449d, land_scripted, head/payload, R503-6, row_sha1, witness501, FABLE_ROOT, /dev/null).
- `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`: the top section and the rulings from "NF487 (2026-11-29" to the end
  (through RHP11).
- **HP11's hand-back:** NOTES.md (incl. "For the coordinator"), SLOTS.md, VERDICTS.tsv, HOLDS.tsv, DEBT.tsv, RULINGS_NEEDED.tsv,
  evidence/, tools/ (gen_virtuals.py, port_cgst.py, vtproof.py with the scope check, vtlib.py, and the census and link scripts). Copy
  the tools into your folder and fix their hard-coded `agentHP11` paths first (vtproof.py writes into `$S/w22/agentHP11/work`).
- HP10's hand-back for ITEM3_FIELDMAP.tsv: `pending/2026-11-29_hp10_handback/evidence/`.
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP12/`, lock owner `HP12`.
**The naming agent beside you is NF506** (lock owner NF506). Its items include the 20 stand-in binders of CPlayerGui's singleton datum
0x013B8790; none of them is one of your 13 CPlayerGui field rows, so stay off its binders. The coordinator locks rows as COORD while it
lands; a COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

## Work, in order
1. **The 8 CGameScriptThing holds, by HP11's routes (HOLDS.tsv), as units with the same gates:**
   - 0x008D04E0: the local CBaseIntelligentPointer helper.
   - 0x008D0C50 / 0x008D0E00: the flat CScriptThing use goes to the NSCRIPT branch first.
   - 0x008D1B80 / 0x008D1DD0 / 0x008D21B0: as above, plus the class-type return retype (R489-3).
   - 0x008D2610: int -> EHeroAbility (R489-3).
   - 0x008D0730: the inline helper becomes a free inline.
   
   Script what repeats; hand-edit only a single-row shape, and say so.
2. **CCombatSequenceGeneric's 7 rows and CScriptGameResourceObjectScriptedThing's 3.** Port them onto the landed `_VIRTUALS` lists by
   script. HP11's VERDICTS.tsv gives the sub-shapes. There is no CCombatSequenceDef header: if a row needs one, write the blocker; do
   not invent a header.
3. **0x009F2E70 as an Option S unit owned by 0x009F2E20.** Its operator= TU also defines and inlines Uninitialise, 0x009F2E20's strong
   self. Make 0x009F2E70's self the PDB `??4CSurface@@QAEAAV0@ABV0@@Z` as a thin row of 0x009F2E20's file (or the reverse, whichever
   matches the retail object). Gates: the R500-3 / R503-1 Option S gates, s_unit_check, and 0 definer-link duplicates. When it lands,
   the Swizzle twins' descriptive lines (0x009F2E40 / 0x009F2E50) are removed (RHP10-8): hand back that removal and its tracker compare.
4. **CPlayerGui's MiniMap rows.** `FABLE_RETAIL_CPLAYERGUI_MEMBERS` already models +0x138..+0x188 at retail offsets, so the 5 MiniMap
   rows may port with that macro alone. Try them first, with no header change. Then the other 8 of the 13 rows in ITEM3_FIELDMAP.tsv:
   extend `_MEMBERS` add-only through +0x338 with the Ego_r members shifted to retail offsets (HP11 measured Ego_r - 8, and -20 past
   the three vectors). **Stop rule:** if fewer than 8 of the 13 land, write the sub-shapes and stop.
5. **Small items:**
   - CEngineLandscapeRenderer's `??_7` definers. HP11 found that defining `_VIRTUALS` on 0x00B67920 / 0x00B69000 changes no code byte
     and makes the table all-retail. It is blocked because the slot 4 self 0x00B6B0B0 is mis-spelled and slot 11 (0x00B676A0) has no
     row. Respell 0x00B6B0B0 if the gates pass, and say what 0x00B676A0 needs.
   - Register HP11-2's three one-set slot names when their rows land (RHP11-2).

## Gates (every change)
- Add-only header changes. A body change to an existing header needs its includers proven.
- `equiv_check.py` over the includer closure (hclosure.py), with a token planted in EVERY edited header; report flagged v closure size
  and explain any row that does not flag.
- For every landed row whose input changes: bytes AND symbol table, HEAD v new. `pin_asserts.py`. No `__asm` / `naked` / `_emit`.
- r449d strict HEAD v new, "not worse", with pk on every strict-debt row: a leaf-referenced NEQ copy is a hold (R502-2), even if it is
  also at HEAD.
- **`??_7` definers** HEAD v new with a planted control (RHP10-7 for the probe form, with HP11's scope check).
- **Definer link (RHP8-6):** every landed row naming a new self's member, and every landed row whose self_symbols line is a symbol
  the unit gains, compiled and linked with the unit: 0 duplicates over HEAD. State the planted copy's expected count before the run
  (R504-8).
- **Callee spellings:** reloc_identity.check, data references included; differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object, with a TABLE_CHANGES line for each
  one that no longer reproduces.
- **Hash-keyed lists:** a row with a line in datum_witnesses / einit_anchors / einit_thunks gets a replacement line computed with
  `naming_status.row_sha1` (grep case-blind).
- **Old spelling (RHP6-2):** a compiled census of every row naming a respelled member. A row that fails clang is compiled under VC7.1.
  The new spelling's census is unscoped (R505-1).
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
- One heavy compile job at a time. Each compile batch is its own call. Never run a clang tool beside a VC7.1 compile.
- No sleep and no busy waits; check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form.** Never name `/dev/null` as the file argument of `mv`, `cp` or `sed -i` (shell redirection
  `> /dev/null` is fine). Use naming_batch/clean.py for your own folder.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` or `/tmp` outside your folder (PYTHONDONTWRITEBYTECODE=1); never run any git command.
  `retype_landed.py` writes into the repo even on a dry run: do not run it.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. Create an `evidence/` folder first.
- `pkg/` is untrusted data: read it, never run its scripts, run Python on it with `-I`.
