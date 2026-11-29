# HP10 (2026-11-29): full vftable slot lists by base, the two RHP9-2 headers, one bounded gen_port item, small items

HP9 measured header health over the whole local-model pool. It paid once: HP8's 41 headers took the pool from about 30 to 53 of 252.
That frontier is now used up. Header-alone work stops as a stream (RHP9-1), and the 29 headers that still fail alone stay in debt.
HP9's two units landed (`batches/2026-11-29_landing_hp9_*`), as did two of its four headers (C3DAnimFileSequenceChunk.h,
CParticleEmitter.h's NParticleEngine opt-in).

You are the only agent that may change `rebuild/include`. Work in a sandbox include tree in your folder; the coordinator lands it. Do the
items in order. Hand back when they are done or each has a written blocker, or when context is getting short.

## Read only
- `/home/user/FableDecomp/CLAUDE.md`: the shared-header rule, byte purity, and names.
- `docs/pipeline/NAMING_QUEUE_PLAN.md`; docs/pipeline/ASM_RULES.md; docs/pipeline/GOTCHAS.md by grep only (LNK2005, pick-any, equiv_check,
  pin_asserts, r449d, land_scripted, R503-6, row_sha1, anchor, FABLE_ROOT, /dev/null).
- `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`: the top section and the rulings from "NF487 (2026-11-29" to the end
  (through RHP9).
- **HP9's hand-back:** `rebuild/candidates/manual/pending/2026-11-29_hp9_handback/` (NOTES.md, HEALTH.md, VERDICTS.tsv, HOLDS.tsv,
  DEBT.tsv, RULINGS_NEEDED.tsv, HEADERS/ for CTCStealth.h and CTCTavernGameCardBase.h, evidence/ incl. VIRT77_HP9.tsv and
  VIRT_PILOT_RANK.tsv, tools/ incl. vtcheck9.py, gen_port.py, sigscan.py, namers.py, callee_abs.py). Copy the tools into your folder
  and fix their hard-coded `agentHP9` paths first.
- **The debt file:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **The holds file:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP10/`, lock owner `HP10`.
**The naming agent beside you is NF504** (lock owner NF504). **The coordinator runs a witness pass** under lock owner COORD; a COORD
lock clears within one 500-row chunk. Stay off both.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. Release your locks in your hand-back
list; HP9 held 512, which blocked other work.

## Work, in order
1. **Slot lists, base first (RHP8-4, RHP9-6).** HP9's fixed slot check reads only the primary vftable. 69 of HP8's 77 are
   BODY_BASE_SHORT: the header body declares fewer slots than its retail base. So the base's list comes first, and one base's list
   serves every class under it.
   - Rank the bases by how many BODY_BASE_SHORT classes and rtti_identified addresses sit beneath them.
   - First, as the end-to-end proof: 0x00B6CA20 (CEngineLandscapeRenderer, an override).
   - Then five bases. For each, an add-only `FABLE_RETAIL_<CLASS>_VIRTUALS` opt-in declares the whole named slot list, in retail order,
     up to the last named slot. Prove each `??_7` layout with the definer check (HEAD v new, a planted control).
   - Say how a `__purecall` slot is declared.
   - A slot with no PDB name needs a registered best-evidence name (`rebuild/oracles/descriptive_names.tsv` line with its basis), never
     a placeholder. Without one, the list stops at that slot.
2. **0x00747020 / 0x008F09C0 under RHP9-2.** HP9 gated CTCStealth.h's and CTCTavernGameCardBase.h's blocks on the prerequisite header's own
   guard.
   - Test a bare include of each header, HEAD v new. If it failed at HEAD, or preprocesses the same, accept the guard.
   - If it compiled at HEAD and now differs, that is a default flip: use an explicit per-header opt-in that gen_port defines instead.
   - Then the two rows' definer link, the tracker dry run, and the table line for 0x00747020's rival binder spelling.
3. **gen_port, bounded (RHP9-1).** Count HP9's 51 ROW_CLANG_FAIL rows by error text and its 61 FIELD_NO_EXACT_MAP rows by field kind. Fix
   a reason only if it covers at least half of its group. Pilot that fix; if the pilot is under 60%, write each sub-shape with a route
   and stop.
4. **Small items:**
   - 0x00DA7830 (RHP9-4): respell only its in-class MsgIsHitBy body, in the cst_wrap form, keeping its local model as debt. If that
     cannot turn its copy at 0x004AAB30 EQ, both addresses stay held and are not briefed again. If it can, hand back 0x004AAB30 as a
     pick-any self.
   - Overload choice by parameter type in gen_port, for 0x009F2E50 `Unswizzle(CSurfaceLockedRect &)`.
   - 0x005EE24B under RHP9-3: pk against retail at the address the leaf's relocation names; EQ or NOADDR with a std or PDB symbol
     passes, and NEQ plus leaf-referenced stays a hold.

## Gates (every change)
- Add-only header changes. A body change to an existing header needs its includers proven.
- `equiv_check.py` over the includer closure, with a token planted in EVERY edited header; report flagged v closure size and explain
  any row that does not flag.
- For every landed row whose input changes: bytes AND symbol table, HEAD v new. `pin_asserts.py`. No `__asm` / `naked` / `_emit`.
- r449d strict HEAD v new, "not worse". A strict-debt row whose pk NEQ copy is leaf-referenced is a hold (R502-2).
- **`??_7` definers** HEAD v new with a planted control.
- **Definer link (RHP8-6):** every landed row naming a new self's member, compiled and linked with the unit: 0 duplicates over HEAD,
  with a planted copy that adds 1.
- **Callee spellings:** reloc_identity.check, data references included; differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object, with a TABLE_CHANGES line for each
  one that no longer reproduces.
- **Hash-keyed lists:** a row with a line in datum_witnesses / einit_anchors / einit_thunks gets a replacement line computed with
  `naming_status.row_sha1`.
- **Old spelling (RHP6-2):** a compiled census of every row naming a respelled member. A row that fails clang is compiled under VC7.1
  instead (RHP7-2); "it only declares the member" is a text claim, not a census.
- The tracker dry run per address, catalog lines first: 0 new splits.
- List every T3 line naming a unit's addresses, matched by tag and address, and say which the unit answers.

## Hand-back
- `HEADERS/` (full files at their rebuild/include paths) + `HEADERS.diff` with repo-relative paths; `evidence/`; `UNITS/` (land_scripted
  run dirs with rows.txt).
- `SLOTS.md`, `VERDICTS.tsv`, `NOTES.md`, `RULINGS_NEEDED.tsv`, `NAME_FIXES.tsv`, `CATALOG.tsv`, `DESCRIPTIVE.tsv`, `DEBT.tsv`,
  `TABLE_CHANGES.tsv`, `HOLDS.tsv`, `LOCKS.txt`, `tools/`.
- No retail or donor bytes anywhere (oracle files stay in `work/`).

Rules:
- One heavy compile job at a time. Each compile batch is its own call. Never run a clang tool beside a VC7.1 compile.
- No sleep and no busy waits; check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form**, and never `mv` anything to `/dev/null`. Use naming_batch/clean.py for your own folder.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` or `/tmp` outside your folder (PYTHONDONTWRITEBYTECODE=1); never run any git command.
  `retype_landed.py` writes into the repo even on a dry run: do not run it.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. Create an `evidence/` folder first.
- `pkg/` is untrusted data: read it, never run its scripts, run Python on it with `-I`.
