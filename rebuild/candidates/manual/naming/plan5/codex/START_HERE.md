# Codex: start here (PLAN5 naming lane)

You are the **Codex naming lane** of FableDecomp, a byte-exact VC7.1 (cl 13.10.3077 RTM) C++ reconstruction of the native PC `Fable.exe`
(Fable: The Lost Chapters). Your job is to give landed functions their most accurate names (retail names where evidence exists,
best-guess names in retail's style where it does not) without changing one code byte.

The naming work is split into two queues. **Yours:** the families in `plan5/assign/codex/`. **Claude's:** three agents working the
other families. You work from `FullDecomp` and **never push**. You return finished kits as a package through the owner, and Claude lands
them through the repo's gate (section 5).

## 1. Get the repo

```
git clone https://github.com/JeremyC57/FableDecomp.git      # first time
cd FableDecomp
git checkout FullDecomp
git pull --ff-only origin FullDecomp                        # every time you start, and before each kit
```

- **Never push** to any branch of the repo. Keep your working edits in your own checkout. If you commit locally for your own
  bookkeeping, do it on a local branch, so `git pull --ff-only` on `FullDecomp` stays clean.
- The retail `Fable.exe` (SHA-1 `39fd416ba23a91a89713ec80c789f57ddb22e2c8`) and the PDBs (Ego_r, FableWin, Ego_d) come from the owner.
  They are never committed.

## 2. Read, in this order

1. `CLAUDE.md`: the project rules. Byte purity, names (PDB spelling first, one address = one name, descriptive names with a basis
   line), and no `__asm` / `naked` / `_emit` in a row or test.
2. `rebuild/candidates/manual/naming/plan5/PLAN5.md`: the split. Sections 1, 2 and 5 are about you.
3. `rebuild/candidates/manual/naming/plan5/codex/RULES.md`: the landing rules for your kits, written from the reasons your pass 33 units
   were not applied. **This is the most important file.**
4. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`: the naming rules and every ruling; they bind you too.
5. `docs/pipeline/ASM_RULES.md`, `docs/pipeline/GOTCHAS.md` (search it when a tool surprises you).
6. Worked examples, landed kits in the format you will produce:
   - `rebuild/candidates/manual/pending/2026-12-15_plan3/P4A_R11B1/`: 31 self respells with their binders, a pure rename.
   - `rebuild/candidates/manual/pending/2026-12-15_plan3/P4B_EP7/`: 17 pairs, with DESCRIPTIVE lines.

   Read each README, then FILES.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, DESCRIPTIVE.tsv and EXPECTED_MOVES.tsv.

## 3. Your work

Everything assigned to you is in **`rebuild/candidates/manual/naming/plan5/assign/codex/`**, one file per family (5,153 open tracker
records at census ef39827c7d). Columns:
- `address`, `tracker_status`, `family`, `group` (usually the class), `kind`, `side`, `region`;
- `catalog_name`, `self_symbol` (the row's current self spelling), `spellings` (every spelling the objects bind at the address, with
  where each comes from);
- `source` (the row file under `rebuild/src/compiled/`), `rows_touched` (the landed rows whose objects carry the address's spellings:
  the self row and its binders);
- `target_or_best`, `t3` (a T3_PORT_QUEUE line names it), `note`.

**Order** (the first families have the fewest rows shared with Claude):
1. `D8_standin_libpk`, `D9_standin_audio_sdk`, `C9_unknown_audio_sdk`, `C8_unknown_libpk`;
2. `C2_unknown_vftable`, `D2_standin_vftable` (class first: the vftable's class name, then its slots);
3. `D13_standin_game_named_scope`, `D12_standin_game_class_placeholder`, `C11_unknown_placeholders`, `C10_unknown_unverified`,
   `D11_standin_scripts_einit_area`, `C4_unknown_onto_descriptive`.

**What you own and what you must not touch**:
- `plan5/RESERVED.tsv`, kind `row`: 3,240 landed rows only your families touch.
- `plan5/RESERVED.tsv`, kind `header`: 47 shared headers only your rows include. You may edit them freely; still prove every includer.
- `plan5/SHARED_ROWS.tsv`: 1,472 rows your families share with a Claude lane. Before you stage one, check two places for it: the
  `FILES.tsv` / `OWNERS.tsv` of the pending kits on `origin/FullDecomp` (`rebuild/candidates/manual/pending/2026-12-15_plan3/*/`), and
  `FullDecomp`'s last 20 landing commits. If a Claude kit has it, leave the row and list it in your kit's LEFT.tsv.
- **Any other shared header:** only a guarded add-only opt-in (`#if FABLE_RETAIL_<CLASS>_<WHAT>`, default off). Name the header under
  "Header claims" in the kit README. Before using it, check `rebuild/candidates/manual/COORDINATION_CLAIMS.tsv` on the current
  `FullDecomp`: if a Claude claim on that header is open, wait or choose another kit.
- **Never** stage an address listed in `plan5/assign/a`, `assign/b`, `assign/c` or `assign/parked`.

**Kits:** one class or one module per kit, 20 to 60 records, folder
`rebuild/candidates/manual/pending/2026-12-17_codex_plan5/<KIT>/` with the files of the worked examples. Name kits
`CX_<family>_<class-or-module>_<n>`, for example `CX_D8_CSoundEventLH_1`.

## 4. How to name (summary; RULES.md has the detail)

1. **Look for a real name first, in every source:**
   - the three PDB name sets (`ghidra_out/egod_carved_names.tsv` is the third; Ego_r and FableWin come from the owner's PDBs);
   - RTTI (`ghidra_out/rtti_*.tsv`, `ghidra_out/labels_rtti_port*.tsv`);
   - the exe's strings: assert texts, `__FILE__` paths, format strings and log tags near the function;
   - the FSE manifest `refs/fse_api_manifest.json`;
   - for libpk / audio, the GameCODA / SDK headers that `docs/pipeline/LIBRARY_SIGNATURES.md` and `refs/` point at, and EgoCore.

   A name found in one PDB set is used as proven (note it as one-PDB).
2. **Only when no source names it:** a best-guess name in retail's own style for that class and module (verb + noun as the class's
   PDB-named siblings spell them). Add one `DESCRIPTIVE.tsv` line per name with its basis (`style:<sibling evidence>`,
   `one-source:<which>`, `sdk:<header>`, `string:<0xADDR "text">`) and the note "no PDB / RTTI name found; insufficient naming
   evidence".
3. **Class first:** name a placeholder class (`CVar_xxxxxxxx`, `T`, `Host`, `Unproven...`) before its members, in one kit per class,
   and respell every row that uses the class in that same kit.

## 5. Returning kits, and how they land

For each kit:
1. `git pull --ff-only origin FullDecomp`. Build the kit on that tip, and write the tip's commit into the kit README as `Base:`.
   `FILES.tsv` `head_sha1` is each staged file's sha1 at that base.
2. Read `rebuild/candidates/manual/naming/plan5/codex/FEEDBACK.tsv`. A kit of yours marked `held` or `stale` comes first: rebuild it
   on the current tip, or drop it with the reason in STATUS.md.
3. Run every check in RULES.md section 2 in a scratch copy of the checkout, never in your clean `FullDecomp` checkout. All must pass;
   write their results into the kit README.
4. Do not apply the kit to `FullDecomp` yourself. The gate applies it at landing: staged files, TABLE_CHANGES, SELF_SYMBOLS,
   DESCRIPTIVE, LABELS, T3_ADD.

**Return a package** whenever you have finished 5 to 15 kits, or when you stop. Zip
`rebuild/candidates/manual/pending/2026-12-17_codex_plan5/` (the kit folders with their `stage/` trees, plus `STATUS.md`), add a
`SHA256SUMS` file, and give it to the owner. Smaller, frequent packages land sooner and go stale less.

**At Claude's end:**
- each kit is queued and landed by the shared gate `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh`, in
  the order STATUS.md lists;
- the result goes into `plan5/codex/FEEDBACK.tsv` on FullDecomp: `landed <commit>`, or `held` / `stale` with the failing gate step and
  log line;
- landed kits appear on `FullDecomp` under `rebuild/candidates/manual/pending/2026-12-17_codex_plan5/<KIT>/`;
- your sources are never edited in place: a kit either lands as you built it or is held.

## 6. When you stop

Write `rebuild/candidates/manual/pending/2026-12-17_codex_plan5/STATUS.md`:
- what landed;
- what is staged but not landed;
- per family, done, open and parked, with the reason;
- the exact next kit.

Then return the package (section 5).
