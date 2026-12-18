# Codex: start here (naming lane)

You are the **Codex naming lane** of FableDecomp. The project is a byte-exact VC7.1 (cl 13.10.3077 RTM) C++ reconstruction of the
native PC `Fable.exe` (Fable: The Lost Chapters). Your job is to give landed functions their most accurate names without changing one
code byte:
- retail names where a source has one;
- best-guess names in retail's style where none does.

Return them as **kits that pass the landing gate**. You work from `FullDecomp` and **never push**. Packages go through the owner, and
Claude lands them through the repo's gate (section 7).

**What counts:** tracker moves in kits that pass the gate. Research archives, review-only packages, timing trials and new planning
tools are not output. A package with no kit is recorded in FEEDBACK.tsv as `empty`. There is no timed "1,000 addresses" goal, because
the gate costs about 4 s a row, serially. The measure is moves landed.
**Target:** 3 kits and 60 moves in your first working hour, then 100 or more moves a package. Return a package as soon as it holds 3 kits.

## 0. Work order (PLAN6)
- **PLAN6 supersedes PLAN5's assignment order where they differ.** Read `rebuild/candidates/manual/naming/plan6/CODEX.md`: your
  pipeline instructions. Your units are in `plan6/queue/codex.tsv`, an unordered set.
- **If `plan6/` is not on the branch yet,** work your `assign/codex` units with the `codex/MAP_LEADS/` lists (section 5).
- **You choose your own order.** Highest moves per gate-minute first: large units, module kits of small units, and units whose names
  are already decision lines (MAP_LEADS, vendor signatures). Take early any work that unlocks other work: held kits, classes named
  before their members, parents before members.

## 1. Get the repo
```
git clone https://github.com/JeremyC57/FableDecomp.git      # first time
cd FableDecomp && git checkout FullDecomp
git pull --ff-only origin FullDecomp                        # every time you start, and before each kit
```
- **Never push** to any branch.
- Work in a scratch copy and keep your `FullDecomp` checkout clean. Local bookkeeping commits go on a local branch.
- The retail `Fable.exe` (SHA-1 `39fd416ba23a91a89713ec80c789f57ddb22e2c8`) and the PDBs (Ego_r, FableWin, Ego_d) come from the owner.
  They are never committed.

## 2. Read once, in this order (about 30 minutes)
1. `CLAUDE.md`: the project rules (byte purity; names in PDB spelling first; one address = one name; descriptive names with a basis line).
2. `plan5/codex/RULES.md`: the gate's reasons. **The most important file.**
3. `plan6/CODEX.md` when present; `plan5/PLAN5.md` sections 0.4, 1, 2, 5, 11.
4. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`: the naming rules and every ruling. They bind you too.
5. `docs/pipeline/ASM_RULES.md` and `docs/pipeline/GOTCHAS.md` (search it when a tool surprises you).
6. One landed kit of yours: `rebuild/candidates/manual/pending/2026-12-17_codex_plan5/CX_D8_PKCTRList_1/` (36 moves, gated in 272 s).
   Read the README, then FILES, SELF_SYMBOLS, TABLE_CHANGES, DESCRIPTIVE and EXPECTED_MOVES.
   Two more examples: `pending/2026-12-15_plan3/P4A_R11B1/` (a pure rename) and `P4B_EP7/` (with DESCRIPTIVE lines).

## 3. The loop (one pass per unit or module kit; no step is optional, none is added)
1. **Pull, then read `codex/FEEDBACK.tsv` and `codex/RIDERS.tsv`.**
   - A kit marked `held` or `stale` is repaired **first**: the line names the gate step and the fix. Rebuild it on the tip, gate it,
     send it, or drop it with the reason in STATUS.md. Today `CX_D9_GameCODAMath_1` is held (strongdef 6b, fix in its line).
   - RIDERS lines are Codex records that a Claude kit re-bound. Skip a rider you already agree with; rebase pending work on its new
     table lines.
2. **Pick** a unit or a module kit (section 0).
   - A unit of 20 or more records is one kit (split at 60).
   - **Small units go into a module kit:** 20 to 60 records of several small units from one module (one libpk source file's address
     band, one GameCODA object, strmbase, one game class's translation unit). This is allowed and wanted: most of your records are
     in units under five.
3. **Names: 10 minutes a unit at most.**
   - Ready-made decision lines first:
     - `codex/MAP_LEADS/*.tsv` (section 5);
     - `rebuild/oracles/vendor_signatures.tsv` and `library_signatures.tsv` (confidence high);
     - the row's own `// Vendor-proof:` comment.
   - Otherwise a best-guess name (section 4).
4. **Check the decisions.** Write `DECISIONS.tsv` and run
   `python3 rebuild/candidates/manual/naming/plan5/tools/decisions_check.py --pending --rows <rows.txt> DECISIONS.tsv`.
   Drop every FAIL line.
5. **Edit with the tools.**
   - Run `plan5/tools/apply_tokens.py` (`--dry-run` first) for class and member tokens, in sources **and tests**. A test that still
     defines the old name stops the gate at step 3b.
   - Then `tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py prep KIT.tsv OUT --auto`, then `... build KIT.tsv OUT`.
     The build is the per-row pre-proof (section 5). A row that fails is reverted and goes to LEFT.tsv. **One build round a row.**
   - Add DECISIONS.tsv, DESCRIPTIVE.tsv, LABELS.tsv and the README.
   - Run `lane_tools/coordinator/kit/placeholder_gate.py` on the kit folder.
6. **Gate it yourself.**
   - Place the kit at `rebuild/candidates/manual/pending/2026-12-17_codex_plan5/<KIT>/` in a clean scratch copy of the tip and run
     `bash <kit>/land_check.sh <out>`.
   - The last line should be `KIT_<KIT>_GATES_PASS`. Copy the log to `<KIT>/logs/gate.log`. If the same step fails twice, leave the
     failing rows out (LEFT.tsv) and gate again.
   - If your setup cannot finish step 6b (its census inputs), send the kit with the log of steps 0 to 5 and say so in STATUS.md. The
     coordinator runs 6b onward.
7. **Package.** Zip the kit folders with `STATUS.md` (section 8) and `SHA256SUMS`.

## 4. Naming (summary; RULES.md has the detail)
1. **A real name first:**
   - the three PDB name sets (`ghidra_out/egod_carved_names.tsv` is the third);
   - RTTI (`ghidra_out/rtti_*.tsv`, `labels_rtti_port*.tsv`);
   - the exe's strings (asserts, `__FILE__` paths, format strings, log tags);
   - `refs/fse_api_manifest.json`;
   - for libpk and audio, the GameCODA / SDK headers that `docs/pipeline/LIBRARY_SIGNATURES.md` points at, and EgoCore.

   A name in one PDB set is proven: say "one-PDB". A vendor-proved name that no PDB set holds takes basis `sdk:vendor signature`.
2. **Only when no source names it:** a best-guess name in retail's style (verb + noun as the class's PDB-named siblings spell it, the
   class named first). Use the `PKC` prefix for libpk classes and the SDK class name for GameCODA / DirectShow.
   - One `DESCRIPTIVE.tsv` line each, with a concrete basis: `style:<Class>::<Sibling>`, `sdk:<header>`, `string:0x<addr> "<text>"`
     or `one-source:<which>`.
   - The note: "no PDB / RTTI name found; insufficient naming evidence".
   - A best-guess name needs no independent proof, and a class can be named before every member is identified.
3. **No prefix or casing rule of your own.** No `m_`, `p`, `g_` or camelCase.
4. **Class first:** name a placeholder class (`CVar_xxxxxxxx`, `T`, `Host`, `Unproven...`) before its members, and respell every row
   that uses it in the same kit.
5. **Let the script rename.** Address-bearing placeholder tokens go through `apply_tokens.py`. It refuses collisions and placeholder
   targets, and it proves nothing.
6. **No new placeholders.** The gate refuses a kit that adds a placeholder identifier HEAD lacks.
7. **Never resend a refused rename unchanged.** Read `plan5/NOT_APPLIED_DISPOSITION.tsv` before touching one of its addresses.

## 5. Symbol-map leads and the pipeline
- **Where the leads are.** `codex/MAP_LEADS/`: 248 decision lines for your own open records, from the retail symbol map at
  `8ab1461a9d`, each already passing `decisions_check.py`. Its README gives the precision of each tier and which tiers are proven.
  Columns: `address current_symbol proposed_symbol basis evidence shape`.
  - One file per unit with 2 or more leads.
  - `singles_<family>.tsv` for the single-lead units of a family.
- **Lead to decision.** Copy `address`, `proposed_symbol` (as `new_symbol`), `basis` and `evidence` into the kit's DECISIONS.tsv with
  lane `CODEX`, then re-run `decisions_check.py --pending --rows` on the current tip (the ledger moves).
  - Basis `pdb` (P3 / P2 two sources; P1 one source, say "one source" in the README): no DESCRIPTIVE line.
  - Basis `compiler`: no DESCRIPTIVE line.
  - Basis `sdk:vendor signature`: a DESCRIPTIVE line.
- **Decision to kit, by `shape`:**
  - `token`: apply_tokens / respell_batch `prep --auto`, an ordinary respell.
  - `binders`: only binder rows and table lines change. respell_batch covers it.
  - `signature`: the code after the name differs, so it is a port. Port it onto the class's shared header if that header is yours,
    with the same build round. Otherwise write a `T3_ADD.tsv` line, or send `CXD_` decisions when the header belongs to another lane.
  - Most leads are single-record units: put them into module kits with the best-guess names of their neighbours.
- **The per-row pre-proof**, before a row enters a kit and before the gate:
  - HEAD's object and the new object of every touched row, and of every includer of an edited header, compile under the row's own
    catalog flags.
  - `objeq_rename.py` must find them equal under RENAME.tsv (or `kit/leafeq.py` for an unchanged self with renamed callees).
  - `pk_all` must gain no NEQ pick-any copy.
  - The tracker must show no move into a split status.
  - For a port, also the strict leaf grade and the row's behaviour test (land_check step 4).
  - `respell_batch.py build` runs all of this. A row that fails it is out of the kit (LEFT.tsv), never retried twice.
- **Pipeline tools.** The combined pipeline (map decisions -> triage -> pre-proof -> packing -> gate) is in
  `tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/`. Run it with `--lane CODEX`; its README lists the settings (`FABLE_*`
  environment variables, `S` for `land_check.sh`) and which stages need the VC7.1 lane. `init` reads a MAP_LEADS file directly;
  `reserved.py --lane CODEX` checks ownership against `plan6/queue/`. Init, triage, the reservation check and the selftest are tested;
  prove, pack, gate and rebuild have not yet been run outside the coordinator lane, so report any failure of those stages in
  FEEDBACK.tsv and fall back to the loop above. Route R (plain respell) is not wired; the tools never commit or push.
- **Still: never push.** Nothing in the leads or the tools commits or pushes; kits come back to the owner as zips.

## 6. Your records, ownership and stop rules
- **Assigned:** `plan5/assign/codex/`, one file per family. Columns: `address`, `tracker_status`, `family`, `group`, `kind`, `side`,
  `region`, `catalog_name`, `self_symbol`, `spellings`, `source`, `rows_touched` (self row and binders; can be incomplete),
  `target_or_best`, `t3`, `unit`, `note`. `plan5/OWNER_UNITS.tsv` gives each unit's lane and size; a unit is never split between lanes.
- **Yours:**
  - the `plan5/RESERVED.tsv` rows and headers (edit the headers freely; still prove every includer);
  - the `CODEX` lines of `plan5/SHARED_ROWS.tsv`, after checking three places:
    - the FILES / OWNERS of pending kits on `origin/FullDecomp` (`pending/2026-12-15_plan3/*/`, `2026-12-17_codex_plan5/*/`);
    - `plan5/decisions/`;
    - the last 20 landing commits.

    If a Claude kit has the row, send the unit as decisions only.
- **Unlisted rows:** a landed row in neither list, which binds only your addresses and which no pending kit lists, is yours. Stage it
  and list it under "Unlisted rows" in the README. Do not send a reservation request.
- **Any other shared header:** only a guarded add-only opt-in (`#if FABLE_RETAIL_<CLASS>_<WHAT>`, default off), named under "Header
  claims". First check `rebuild/candidates/manual/COORDINATION_CLAIMS.tsv`: if a Claude claim is open, choose another kit.
- **Never** stage an address in `assign/a`, `b`, `c` or `parked`. The exception is a `PILOT_*.tsv` put into `assign/codex/`.
- **Kit names and size:** `CX_<family>_<class-or-module>_<n>`, 20 to 60 records (20 to 40 with shared rows). Folder
  `pending/2026-12-17_codex_plan5/<KIT>/`. Global tables change only through kit files. Never rename a source file.

| Situation | Do |
|---|---|
| No source names it and no sensible guess in 10 minutes | One LEFT.tsv line; next record |
| A row fails its one build round | The tool reverts it; LEFT.tsv; next row |
| The name needs a signature, calling-convention or virtual change that you cannot port on your own header | A `T3_ADD.tsv` line; next record |
| The kit would move fewer than 5 records | Merge it into a neighbouring module kit, or leave it |
| A shared row a pending Claude kit lists, a header you do not own, or an address in `assign/a`, `b`, `c` | Decisions only (`CXD_`). Never hold it |
| A kit was `stale` twice | Decisions only |
| A rename in `NOT_APPLIED_DISPOSITION.tsv` | Never resend it unchanged |
| You are about to write a script | Only if it replaces a step of section 3, and you send the kit it produced with it |

**Decisions-only return (`CXD_<family>_<unit>_<n>`):** README.md (evidence per name), DECISIONS.tsv, LEFT.tsv, and no `stage/`. A
Claude lane applies it on the current tip and proves it.

## 7. Returning kits, and how they land
- Build each kit on a freshly pulled tip. Write `Base: <commit>` in the README; FILES.tsv `head_sha1` is each file's sha1 at that base.
- Do not apply a kit to `FullDecomp` yourself. The gate applies the staged files and the TABLE_CHANGES, SELF_SYMBOLS, DESCRIPTIVE,
  LABELS and T3_ADD files at landing.
- Return a package as soon as it holds 3 kits, or when you stop: zip `pending/2026-12-17_codex_plan5/` with STATUS.md and SHA256SUMS.
- At Claude's end, each kit goes through `coordinator/kit/land_check.sh` in the order STATUS.md lists. The result is a line in
  `codex/FEEDBACK.tsv`:
  - `landed <commit>`;
  - `held` / `stale`, with the gate step and the log line;
  - `empty`, for a package with no kit.

  Your sources are never edited in place.

## 8. When you stop
`pending/2026-12-17_codex_plan5/STATUS.md`, about 10 lines: landed, sent, staged but not landed, left (with reasons), the next unit.

## 9. Coordinator notes (newest first; read before each package)
- 2026-12-18: guide update. Module kits are the normal form for small units, a package goes out at 3 kits, names get 10 minutes a
  unit, and the stop rules replace holds. New rules 11 to 14 are in RULES.md. Symbol-map leads are in `codex/MAP_LEADS/`. PLAN6
  (`plan6/CODEX.md`) sets the work, and you choose the order. `CX_D8_InstanceMailboxes_1` landed (2bf9c8c358), so drop it from
  your held list.
- 2026-12-17: **0x012B37FC moves to your lane** (agent C's B7 screen: 3 of its 5 binders, 0x00C21DC0 / 0x00C22790 / 0x00C287E0,
  are your libpk rows). Ruling (X6_RULINGS line `??_7CFailedAllocationHandler@@6B@`): the engine vftable 0x0129B874 keeps
  `??_7CFailedAllocationHandler@@6B@`; libpk's 0x012B37FC is `??_7PKCFailedAllocationHandler@@6B@`, with a descriptive line
  (basis `style:libpk-PKC-prefix`). Respell all five binders in one kit, the two non-libpk ones included. Check first that
  reloc_bindings binds the PKC name nowhere else.
- 2026-12-17: the tracker counts `rebuild/oracles/placement_guesses.tsv` names (a PDB name whose per-copy placement is a guess)
  as best-guess, and proves function-local statics from `rebuild/oracles/local_statics.tsv`.
- 2026-12-17: before every package, pull and read `codex/FEEDBACK.tsv`. Two package-01 kits are held there with the fix.
- 2026-12-17: some SDK and libpk rows in 0x00C1..0x00C9 carry engine class names propagated from byte-identical engine
  bodies (`plan5/truth_done/X6_RULINGS.tsv`). In your lane: 0x00C17B10 (`CPixelShaderData`, vftable 0x012B2DEC) and the
  `sal_levelToGain` pair (0x00C54C10 / 0x00C5CA60: confirm `static` in the GameCODA header). Never give such a row an
  engine class name that `reloc_bindings.tsv` already binds at another address. Use its library class: GameCODA SDK name,
  or the `PKC` prefix for libpk (`style:libpk-PKC-prefix`).
- 2026-12-17: tracker e91ae2b3aa: anonymous-namespace names agree with a PDB name modulo the `?A0x` hash, so they need
  no descriptive line. `_$E` / `_$S` names stay standin until their datum closes (basis `compiler` in DECISIONS).
