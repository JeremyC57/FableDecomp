# Naming kit n12: 572 stale self_symbols.tsv lines dropped, and CLandscapeBackgroundPatch's vftable line moved to its RTTI address (table only)

Staged and gated; nothing landed. No source, test, header or catalog change: `rebuild/oracles/self_symbols.tsv` loses 572 lines and
`reloc_bindings.tsv` gets one delete and one add. Step 2 of the naming brief (the self_symbols stale-line screen) plus the Codex Q5 line
0x012A803C / 0x012B4E08.

## 1. Stale self_symbols lines (`SELF_SYMBOLS_DROP.tsv`, new gate step 3a)
592 addresses carried more than one distinct symbol in `self_symbols.tsv`; the tracker reads the last one. Each was screened against the row's
real self: the symbol its object defines and grades, read from the census (`$S/census/cache`, refreshed at this HEAD: every landed row compiled,
0 missing) and confirmed against the row's own `// Leaf:` line.
- **572 addresses:** exactly one line spells the census self (anonymous-namespace `?A0x` hashes normalised, since they hash the build path); the
  other line is a spelling the row once had (an older class model, a placeholder, an access letter, a borrowed name such as 0x00C27BC0's
  `?GetWordC@CMaskedChickenSign@@QBEGG@Z`). That line is dropped. In all 572 the kept line was already the last line, so the tracker reading
  does not change; what changes is that the file now holds one self per address.
- **20 addresses left** (0x01211464 .. 0x0121161C): the census reads no self for these rows, so there is no object truth to pick a line. Their two
  lines (a `C<Class>_00c1xxxx` placeholder and a CSoundEventManager member) are left for the libpk / GameCODA family kit.
- **Gate step 3a** (added to this kit's `land_check.sh`, the n11 gate otherwise): every dropped (address, symbol) must exist; the address must
  keep a line spelling `kept`; `kept` must be the row's `// Leaf:` symbol (?A0x normalised, a cut-short Leaf may be its prefix); a dropped
  symbol equal to the Leaf stops the run.

## 2. ??_7CLandscapeBackgroundPatch@@6B@ (Codex Q5, re-checked)
- **RTTI.** Retail 0x012A803C is `.?AVCLandscapeBackgroundPatch@@` (bases CLandscapeBackgroundSubNodeBase, CMovableResource); 0x012B4E08 has no
  RTTI.
- **Binders.** The constructors 0x00BE5E70 / 0x00BE5FA0 store 0x012A803C and bind `??_7CLandscapeBackgroundPatch@@6B@` there (census). Nothing
  binds that spelling at 0x012B4E08: the table line's witness 0x00C31F00 now binds `??_7CMemoryStream@@6B@` there (a landed respell left the line stale).
- **Table.** Delete `??_7CLandscapeBackgroundPatch@@6B@ -> 012b4e08` and add it at 0x012A803C (witness 0x00BE5E70). The residual-binder text scan
  is answered by `RESIDUAL_OK.tsv`: the spelling is still bound, at the address the kit moves it to.
- **Tracker** (`EXPECTED_MOVES.tsv`): 0x012A803C standin -> split_fixable. The destructor 0x00BE6090 still binds the stand-in
  `??_7Patch@Native@@6B@`, so the address now shows its real name beside the stand-in; porting that row onto `engine/CLandscapeBackgroundPatch.h`
  is a class port, left for a later kit. 0x012B4E08 split_fixable -> agree_std (only `??_7CMemoryStream@@6B@` remains; its true class is still
  open: no RTTI, slots 0x00C31EB0 / 0x00C32040).

## Gates (`land_check.sh`: the n11 gate + step 3a; last line `ADV_N12_GATES_PASS`; results `logs/land_check.log`)
Table apply (misses 0, no new multi-target symbol), step 3a, residual-binder census, tracker moves == `EXPECTED_MOVES.tsv` with no address gaining
a spelling, booking. No row is compiled (no file changes).

## Landing
Independent of the other kits. Land after n11 if both are queued: both touch 0x00C27BC0's metadata (n11 renames its files; this kit drops its
stale self line), but on different files.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n12 \
      "land: self_symbols.tsv keeps one self per address (572 stale lines dropped) and CLandscapeBackgroundPatch's vftable line moves to its RTTI address 0x012A803C (naming kit n12)" \
      "Table only: each kept line is the row's census self and its Leaf line; bytes unchanged."
