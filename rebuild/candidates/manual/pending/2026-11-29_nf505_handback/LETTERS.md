# NF505 item 1 (R504-1): the virtual letters

## Generator fixes (tools/access505.py, tools/embren505.py, tools/lgen505.py, tools/layout505.py, tools/chain505.sh)
- **access505.py** = access504 plus three flags, no hand edits:
  - `--slot-own`: the R484-1 slot condition in place of the RTTI label (labels_rtti_port agrees on 0 of the 180). A virtual target
    passes when rebuild/manifest/rtti-vtables-full.tsv puts its address in a vftable of the self's own qualified class (scope from the
    PDB mangling), or (RHP7-10) at one slot index in every vftable holding it with every holder descending from the self's class in
    ghidra_out/rtti_bases.tsv. Per-row basis in work/acc1/SLOT_WHY.tsv.
  - `--virt-inherit`: a self whose class body has no `virtual` but a base clause (its vptr comes from a polymorphic base in the row)
    gets `virtual` only; the R484-1 clang record layout gate (layout505.py, HEAD v new) proves no field moves.
  - `--multi-scope`: a namespaced self whose OLD spelling already carries the full scope (only the letter differs) is edited at its
    member declaration; the claim check uses the qualified name.
- **embren505.py** (R504-1 "rename set"): after the compile, every symbol of the HEAD object that embeds the old self's mangled name
  (function-local statics, their `$S1` guards) is renamed by the same substitution; the derived name must be in the new object, else
  the row holds. reloc_bindings.tsv lines whose symbol embeds an old self go to EMBED_TABLE.tsv and become TABLE_CHANGES `replace`
  lines (122 table lines in the tree are function-local statics). Checked on NF504's 0x00B7F0F0 objects: 3 derived names
  (`?$S1@?6??Setup...`, `?lowEndConstant@?6??...`, `?lowEndColour@?6??...`), all present in the new object; the table has those 3 lines.

## Funnel (180 VPTR_VIRTUAL rows of letters/VPTR_305.tsv)
| Stage | In | Out | Held |
|---|---:|---:|---|
| access504 unchanged (`--gen-only`) | 180 | 0 | RTTI label 155, special member / operator (destructors `??1`: R487-1 / R499-6 sub-shape) 19, T3 5, no single near PDB symbol 1 |
| access505 `--slot-own --virt-inherit --multi-scope` | 180 | 147 | special member 19, T3 5, no own-class slot 5, claimed elsewhere 2, declaration not at line start 1, no near PDB symbol 1 |
| prescreen (letters505, tracker record, T3 / claim / lock / holds / thin / identity) | 147 | 144 | T3 2, claim 1 |

Strata of the 144 (class body has `virtual` = own; vptr from a base in the row = inh; namespaced = ns): inh/g 55, inh/ns 35, own/ns 28,
own/g 26. **Pilot V1:** 50 rows, 50 classes, 13 inh/g + 13 inh/ns + 12 own/g + 12 own/ns (work/pilot50.txt).

## Smoke batch S1 (4 virtual rows, one per stratum, plus 0x00B7F0F0 for the rename-set fix)
- The 4 virtual rows (0x0052F5C0 own/ns, 0x005363EA inh/ns, 0x0056FAD7 own/g, 0x005FAF50 inh/g) pass every gate: vland HEAD = new,
  r449d strict not worse, objgate ALL_EQ (`.drectve` equal), clang layout SAME, name_gate NO_WORSE (the self FAIL goes), census and
  new-name census clean, pk 0 new NEQ, link 0 -> 0, callee differential / absolute PASS, `??_7` / `??_G` definers equal with the
  planted control flagging, definer link 0 -> 0 duplicates with the planted copy adding exactly the 1 strong definition stated
  before the run (evidence/deflink_expect.txt). Tracker dry run (tracker/compare/trkcmp_S1.txt): exactly the 4 rows
  agree_unverified -> agree_pdb, 0 new splits.
- **The rename-set fix on 0x00B7F0F0:** objgate without the derived renames is NOT_EQ RELOC (NF504's result); with embren505's 3
  derived renames (`?$S1@?6??...`, `?lowEndColour@?6??...`, `?lowEndConstant@?6??...`) it is ALL_EQ. The 4 control rows yield 0
  derived renames (batches/S1/evidence/embed_proof/). gate505 = gate489 plus: a HEAD symbol the object defines with any storage
  class (a function-local static) is a definition rename. The row then failed name_gate 18 -> 20 and the census on the derived
  names, so it moved to its own batch E1 (below).

## Pilot V1 / V2 (the rest of the 50) and the pilot rate (R499-1)
- **V1 (36 rows, census C2):** 33 pass every gate. 3 hold on the R484-1 layout gate (F505-3: 0x0074F080, 0x0075D8F0, 0x007E0750: the
  base in the row has no vptr, so `virtual` adds one; layout DIFF, objgate NOT_EQ, pk NEW_NEQ, vland DIFFER), in batches/V1_hold.
  Definer link 1 -> 1 (a HEAD duplicate), planted copy +1 as stated. Tracker: exactly 33 agree_unverified -> agree_pdb.
- **V2 (the 10 TOO_MANY rows, scoped census C3, R497-4):** every header that declares these members declares them `virtual`
  (evidence/HDR_DECL.tsv), so a header includer binds the new spelling; ref_scan505 `--no-hdr-waive` finds only each self (the
  positive control) and, for 0x00852160, the caller 0x00852FD0, which the caller edit cannot take (F505-4: held). 9 pass every gate;
  definer link 0 -> 0, planted +2 as stated; tracker exactly 9 agree_unverified -> agree_pdb.
- **Pilot rate:** 46 of 50 land (S1 4, V1 33, V2 9) = 92%, above the 60% bar. By stratum: inh/g 10 of 13 (the 3 layout holds),
  inh/ns 13 of 13, own/g 12 of 12, own/ns 11 of 12 (0x00852160's caller).
- **Funnel to here:** 180 -> 147 generated -> 144 prescreened -> 50 piloted -> 46. The 94 prescreened rows outside the pilot are the
  next batches (same tools, 50 rows each); their census is already cached for 905 sources.

## E1: 0x00B7F0F0 (the rename-set proof) and F2 (F504-2)
- E1: objgate ALL_EQ with the derived renames, layout SAME, pk 0 NEQ, census OK (the derived names are storage-class static:
  TU_LOCAL), name_gate on the tree table 18 -> 20 but on a sandbox table with the 3 replace lines applied 17 (<= 18), callee 3
  NEW_BAD = exactly the 3 respelled statics (TABLE_DERIVED: 3 GONE / 3 add at the same targets). Tracker with the replace lines:
  exactly 0x00B7F0F0 agree_unverified -> agree_pdb. Held for ruling R505-2; TABLE_CHANGES.tsv carries the 3 replace lines.
- F2: see R505-4 (definer link 0 -> 2 LNK4006 against the pk-EQ FABLE_FORCEINLINE copies; route R496-1).

## Census (no locks; tools/census489.sh -> ref_scan491, symbol cache work/symcache)
- V1pre (the 50 old spellings + table witness 0x00852FD0): 911 candidate rows; vland's timeout 900 left 340 uncompiled, so the
  census reran as C2 (same symbols + E1 / F2) on the cache. 10 symbols are TOO_MANY (OnCreate / FrameUpdate / Init / Update: 334 to
  1,724 sources, because a class header declares the member and waives the scope token). They get the R497-4 scoped census
  (tools/ref_scan505.py `--no-hdr-waive`, with `--hdr-report` listing whether each header declaration is `virtual`, so a header
  includer binds the new spelling and never the old non-virtual one).
