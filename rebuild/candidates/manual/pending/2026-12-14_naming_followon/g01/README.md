# Naming follow-on g01: 25 landed rows of the libpk engine vftable 0x012B2748 respelt to their LHA::CEngine methods (2026-12-14)

Staged and gated; nothing landed. Base: HEAD 4afa856438. Built in a private worktree; the gates were re-run from this folder alone on a
clean worktree at that commit (`land_check.sh`, `logs/land_check.log`). This is the follow-up the shared header records as F-NFB20-2
("later slots") after R-NFB20-1 named slot 0 the same way. It does not touch the Codex pass 33 naming work.

## The evidence (`SLOTS.tsv`, `evidence/`)

`LHA::CEngine` is the public interface the libpk manager implements. Ego_r.pdb (LF_CLASS 0x62CC0, field list 0x62CBF) and FableWin.pdb
declare its 37 virtual methods with the same names at the same vftable offsets (0..144), with full parameter lists.
- The retail table 0x012B2748 has 37 entries: the word after the last one (0x012B27DC) is zero and 0x012B27E0 is the next referenced table.
- For all 37 slots the retail function's `ret N` equals the stack bytes of the PDB parameter list (`SLOTS.tsv`, column `agree`: 37 yes).
- Four slots were already landed under these names with the same proof (0 SetHeadroomBits, 2 EnableHRTFHemisphereMirroring,
  9 SetOutputConfig, 14 PlayEvent).
- The eight `Event*` methods each call one slot of the found event's vftable 0x012B3674, which fits their names
  (`../../2026-12-14_csoundevent_slots/evidence/MANAGER_SLOTS.tsv`).

## What changes (`RENAMES.tsv`, `FILES.tsv`)

25 rows (slots 1, 3-8, 10-13, 17, 18, 22-26, 28, 29, 32-36): 24 stand-ins (`CEditControlCentre_00c10ba0::GetSelected`,
`Inventory_ProcessWeaponSelection_00c113b0`, `CParticleProgram_00c11710::AddConstraintRepeat_00c11710`, ...) and one agree_unverified
(`DispatchToEntry`) become `CSoundEventManager::<LHA::CEngine method>` with the PDB parameter list, as virtual (`UAE`) members.
- **Only the row's own symbol changes.** `objcmp` of HEAD's object against the new one: 25 of 25 SAME (bytes, relocation offsets and
  kinds equal), and **no relocation target is renamed** in any row. Each row keeps its landed local views of the callees' classes, so
  every callee keeps its landed spelling; the row casts `this` (or the member it needs) to that view. The callee names are left for a
  later pass, many of them split at HEAD.
- **One add-only header branch**: `libpk/CSoundEventManager.h` gains `FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE`, a first branch of the
  layout chain that declares the 37 slots and the members the slot bodies touch, and names no other libpk class. Nothing landed defines the
  macro. `equiv_check` over 2,316 rows (source or test names `libpk/`, a compiled c-range file, or a header that includes this one):
  the 25 rows and their 20 funclet includers differ (source only), **0 others** (`logs/HEADER_EQUIV.tsv`).
- **Overload order.** VC7.1 lays the overloads of one virtual name out in reverse declaration order. The branch declares `PlayEvent` and
  `FindEvent` last slot first; with the PDB order the row 0x00C11AC0 called `[edx+44h]` where retail has `[edx+48h]` (DIFFER 320 v 320).
  The older `STREAMED_PASS23` branch of the same header declares the three `PlayEvent` overloads in slot order: worth a check by whoever
  works on 0x00C12D50 / 0x00C133D0 (not touched here).
- **Tests are untouched**: the 25 landed tests are self-contained models that link without the row object, as at HEAD.
- **File names are kept** (`unattributed_GetSelected00c10ba0_00c10ba0.cpp`, ...): the 20 funclet rows include them by path.
- Catalog and manifest names: `RELABEL.tsv` (module `CSoundEventManager`, the method name). No flag changes; sources with catalog flags now
  carry the matching `// Flags:` line.

## Names
Class `CSoundEventManager` is descriptive (libpk has no PDB or RTTI); the method names and parameter lists are in two PDBs at the slot's
offset. Following the landed lines of slots 2 and 9, each row gets a `descriptive_names.tsv` line with basis `style` that states the
two-PDB proof (`DESCRIPTIVE.tsv`, 25 adds), and a `// Descriptive:` mark. Parameter names in the sources are mine.

## Gates (`land_check.sh` on a clean worktree; logs in `logs/`)

| Gate | Result |
|---|---|
| Census, with the lane env, before applying | 0 residual binders: no binding line spells an old self or targets one of the 25 addresses, and no landed source outside the group names an old method (`CENSUS.tsv`). `TABLE_CHANGES.tsv` is empty |
| Grade + test, strict leaf; strict headers for 21 rows, HEAD's own header verdict for 4 (`HDR_AS_HEAD.txt`) | 25 / 25 rows and 20 / 20 funclet includers MATCH or RELOCATION_MATCH with test PASS (`vland_strict.log`, `vland_hdr_as_head.log`); 0 STANDIN_LEAF warnings |
| HEAD baseline | all 25 MATCH / RELOCATION_MATCH PASS at HEAD (plain headers); under strict headers HEAD refuses 5 (the 4 of HDR_AS_HEAD and 0x00C11AC0, which now passes strict) |
| objcmp HEAD object v new object | 25 / 25 SAME, 0 relocation targets renamed (`RENAMES.tsv`) |
| pk_all `--leaf`, 25 objects | 0 EQ, 42 NOADDR, **0 NEQ**; every `# leaf` line names the row's new symbol (`pk/`). The NOADDR copies are inline helpers of the views, as at HEAD |
| Real VC7.1 link (`c32x/work/lnk.py`), the 25 objects | rc 0, 0 LNK2005 / LNK1169 (`LINK.txt`) |
| Tracker (`naming_status --dump-rec`, before v after) | exactly the moves of `EXPECTED_MOVES.tsv`, no address gains a spelling (`tracker.txt`) |
| Catalog flags = `// Flags:` | 0 bad |

The 4 HDR_AS_HEAD rows (0x00C113B0, 0x00C11430, 0x00C115D0, 0x00C119D0) keep local views named `CObserver`, `CSoundEventSet` or
`CSoundPlayParameters`, for which shared headers exist. Renaming those views would respell a callee binding at 0x00C21E20 or 0x00C1BAC0,
which is outside this group, so they are graded as HEAD's text is (strict leaf, plain headers).

## Tracker moves (`EXPECTED_MOVES.tsv`)
- 24 rows standin -> agree_descriptive, 1 row agree_unverified -> agree_descriptive.
- Their 20 EH funclet rows follow (`SELF_SYMBOLS.tsv` carries the parent's new symbol for each, as the funclet lines do today).

## Not in this group
| Slots | Why |
|---|---|
| 15, 16, 20, 31 (0x00C12D50, 0x00C133D0, 0x00C12520, 0x00C12680) | the coordinator's instruction: the Codex naming work references them |
| 19 0x00C123B0 `Shutdown`, 21 0x00C12460 `StopEventsWithField10`, 27 0x00C11520 `SetEventPosition`, 30 0x00C125E0 `CountWaitingEvents` | already on the shared header or bound by other rows (the destructor row binds `Shutdown`; 0x00C11520's test links the row). Each needs its header virtual or binder respelt: a second group |

## To land
`land_naming33.sh` with `N` pointed here works as it is (FILES, SELF_SYMBOLS, RELABEL, DESCRIPTIVE, LABELS; no TABLE_CHANGES, no CATALOG),
except that it grades with plain headers; `land_check.sh` grades 21 rows strict. The header is in FILES.tsv (`rebuild/include/...`).

## Files
`FILES.tsv` + `stage/` (25 sources, 1 header), `RENAMES.tsv`, `SLOTS.tsv`, `SELF_SYMBOLS.tsv` (45 lines), `RELABEL.tsv`, `LABELS.tsv`,
`DESCRIPTIVE.tsv`, `TABLE_CHANGES.tsv` (empty), `EXPECTED_MOVES.tsv`, `HDR_AS_HEAD.txt`, `evidence/` (the two PDB excerpts),
`tools/mk_g01.py` (every source edit; the header branch was written by hand), `land_check.sh`, `logs/`.

## Exclusion check
The address set of `pending/2026-12-14_codex_pass33_return/` was rebuilt at hand-back (8,796 addresses). Of the 45 addresses this group
moves, 7 are in it: 0x00C11330, 0x00C113B0, 0x00C114B0, 0x00C115D0, 0x00C11650, 0x00C11C00 (released by the coordinator: they appear only in
held5's evidence) and the funclet 0x01211560 of 0x00C115D0 (one line of the same held5 evidence log). No relocation of any row changes
its symbol, so no excluded address gains or loses a spelling.
