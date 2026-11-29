# NF504 item 1 (F503-6): the letters pilot and the vptr count

**Result:** the access route (gen499's access route plus t1gen's caller edit) lands **0 of the 64** access-only / const-only letter rows
with no hand edits. It generated 3 rows, and none passed every gate. The route is not worth scaling on this pool. Where the rows stop
is in the table below.

**Departure (recorded, RHP4-7):** the brief asked for a pilot of 50. I ran **all 64** through gate 0 (the prescreen) and every row that
passed into the later gates (46). I did not pick 50 by hand. No compile batch was over 50 rows (L1 has 3 rows).

## The route, as run (tools/lgen504.py, tools/access504.py; no hand edits)
- **Prescreen** (`tools/letters504.py prescreen`), on the working tree after the t1 / t2 commit:
  - the tracker record is still agree_unverified with the LETTERS self;
  - T3 (column 2 or unit column), reserved, claim, lock, research holds;
  - thin row or included file;
  - identity: the PDB name is in both name sets, or in one set with the other silent; the name is not claimed by another self or the
    catalog; the old name is not itself a PDB name.
- **Compiled census** (`gen504.py census`, ref_scan491 with the old spellings' table witnesses, no locks): 403 rows compiled. Result:
  45 REFS, 1 TOO_MANY.
- **Unit plan** (`lgen504.py plan`):
  - callers = census hits other than the self;
  - a table witness outside the hits holds the unit;
  - every caller goes through the same screen as the self, and a held caller holds its unit;
  - a caller with no table line is a hidden binder and would get an `add` line.
- **Generation** (`lgen504.py gen`):
  - the self through `access504 --wide --virtual --ret --one-set --any-binder --only` (access499 plus `--any-binder`, so a census unit's
    self is generated whether or not a table line binds its old spelling);
  - the callers through `access504 --pairs` (t1gen's edit);
  - a clang precheck of every generated row; a failure holds its unit.
- **Gates:** gen504 `lock` (locks first, then the HEAD and new prechecks; the tests were prechecked in an earlier call), `gates`
  (chain491) and `finish`.

## Pass rate per gate

| Gate | In | Pass | Held (reason) |
|---|---:|---:|---|
| 0 prescreen | 64 | 46 | T3 11 (access2 5, nf293 2, nf295 / nf297 / nf298 / nf423 1 each), name claimed by another address 3, included by another row 2, open claim 1, one PDB set with the other not silent 1 (0x009E27E0, FableWin only), Option S thin row 1 (0x01212487) |
| 1 compiled census | 46 | 45 | TOO_MANY 1 (0x0041C260 GetFrame: 581 sources) |
| 2 caller screen | 45 | 30 | 15: one or more census callers sit in a T3 line (13), or are locked by COORD / claimed (2). Per unit in letters/PLAN_46.tsv |
| 3 generator (self) | 30 | 9 | 21: `virtual` without RTTI agreement 7 (an access letter change on a virtual self needs labels_rtti_port to name the PDB symbol); nested scope or namespace 4 (the editor takes one scope only); special member / operator 3; PDB name claimed by another address 4 (00778d60 / 007e8870, 0081e7b0 / 00c1d7f0, and the crossed pair 00948d40 / 00948ef0); declaration does not start its line 3 |
| 4 generator (callers) + clang precheck | 9 | 3 | 6: caller declaration does not start its line 1 (0081e810); generated caller fails clang 3 (004c7bf0 and 00a62e40 need `const` on a stand-in callee; 00bf8030 already fails clang at HEAD, so RHP7-2 / cl /Zs would apply, but its unit also has 00bf8810, bgtree_private, held under RHP4-1); generated self fails clang 1 (009ccdf0: the const self needs a const stand-in UpperBound); next wave 1 (00bf65b0 shares its caller with 00bf6530) |
| 5 vland HEAD = new | 3 | 3 | |
| 6 r449d strict | 3 | 3 | |
| 7 objgate ALL_EQ + `.drectve` | 3 | 2 | 0x00B7F0F0: the function-local statics `?lowEndColour@?6??Setup...@@AAEXXZ@4...` carry the enclosing function's mangled name, so the respell renames three more symbols (NOT_EQ RELOC) |
| 8 name_gate like for like | 3 | 2 | 0x00B7F0F0 (same cause: the local statics are new non-PDB symbols) |
| 9 old-name census | 3 | 3 | |
| 10 new-name census | 3 | 1 | 0x00B7EEC0 and 0x00B7F3B0: the PDB name is already DEFINED by 0x00B761D0 / 0x00B751F0 (their `FABLE_FORCEINLINE` out-of-line definitions of the same members). Under RHP5-9 this is a pk question for those copies (follow-up F504-2) |
| all gates | 3 | **0** | |

- pk (H 10/12/10 copies, 0 NEQ, both sides) and the /FORCE link (0 -> 0 duplicates, 0 unresolved) passed for all 3. The gates that only
  run on accepted rows were not reached: the definer link, the `??_7` / `??_G` definer sets, calleegate, newsyms, drophold, table lines
  and the tracker dry run.
- **Why the route is not worth scaling here:** the pool is what earlier passes left behind. The T3 hits in the prescreen and the caller
  screen are earlier agents' holds (access2 and nf317 already tried 5 of these rows with access_fix --wide and got SRC_FAIL). The
  generator's own limits (RTTI agreement, one scope, line-start declarations) take 21 of the 30 units that remain.

## The 305 virtual-only rows: does the row's own model already carry a vptr? (`tools/letters504.py vptr`, letters/VPTR_305.tsv)
All 305 still have the same self and status at the refreshed tree.

| Bucket | Rows | What the virtual letter needs |
|---|---:|---|
| a `virtual` member already in the self's class model, own or via a base, local model in the row | 180 (77 own, 103 inherited) | a respell (R484-1: add `virtual` to the self; the layout is unchanged because the vptr already exists) |
| the same, but the class comes from a shared header (no local model) | 14 | a header job (HP9's slot lists, RHP8-4 `_VIRTUALS` macro) |
| no virtual member, but a vptr-like stand-in at +0 (`void* vtbl` / `__vftable`, or a leading char pad of 4 or more: access499's VTBL / PAD rule) | 56 | a respell under R488-2 / R484-4 (drop the +0 stand-in, add `virtual`), if row code never touches the field |
| a vptr-like field elsewhere in the chain (typically a base's leading `__vftable`; not proven at +0 by the rule) | 25 | a respell candidate; each needs the R484-1 layout check |
| no vptr and no room | 26 | a header / class-model job (a new vptr shifts every field) |
| base not resolvable (donor stand-in bases CTBaseLayout / CTCTavernGameDonor / CThingCreatureBaseDonor) | 4 | research |

**So 261 of the 305** (180 + 56 + 25) have their vptr, or a +0 stand-in for it, in the row's own local model: the virtual letter is a
respell there. **40** are header or class jobs (14 + 26), and 4 are unresolved. The respell still needs R484-1's layout check, the
R499-6 definer check and RTTI slot agreement per row. The count reads source text only; per-row reasons are in letters/VPTR_305.tsv.
