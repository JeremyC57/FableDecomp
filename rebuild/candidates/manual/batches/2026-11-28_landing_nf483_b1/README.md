# Landing nf483 b1 + b2 (Account A, 2026-11-28): 43 self flips onto the PDB virtual spelling (agree_pdb 31,088 -> 31,131)

Hand-back: `pending/2026-11-28_nf483_handback/` (NOTES, TRIAGE, STATUS, RULINGS_NEEDED, NAME_FIXES). Tools: `naming_batch/agent_tools/nf483/`
(port483.py generalises port_inv482.py; triage483 / slots483 / triagefin483; optin483). Batch dirs `2026-11-28_landing_nf483_b1` (30 rows,
CTCBase family) and `_b2` (13 rows, other bases).

## What
The self-flip pool (`SELF_FLIP_POOL.tsv`, 506 landed rows whose self is the non-virtual spelling while both PDB name sets spell the virtual
and rtti-vtables.tsv puts the address in a retail vftable slot), route B (R482-1): each row swaps its stand-in base for the shared base header
under a landed polymorphic opt-in and derives its existing local model from it; its own method becomes the override (R482-2). No header
change, no table change. NF483's triage of the pool: a 326 / b 14 / c 33 / d 133 (NOTES.md).

## Gates (NF483, CHECKS.tsv)
vland HEAD v new at one path; objgate ALL_EQ under exactly the self rename, no new COMDAT, `.drectve` equal; name_gate no worse; pk no new
NEQ; /FORCE link no new unresolved, duplicates unchanged, planted control fires; the new object defines the pool's PDB virtual spelling;
clang MS-ABI vftable slot of the method under the includer's define block equals the retail slot; self census NONE.

## Coordinator checks at landing
- reloc_bindings.tsv has no line for any of the 86 old / new self spellings; every row's `pdb_sets` is `both`; every new self equals the
  pool's PDB virtual.
- NF483's reasons carried "...its target; new object..." which reads as a binder mark to land_scripted (it skips the graded-symbol check
  for `; target`). The rows were landed from copies with that fragment reworded, so each object was checked against its new UAE symbol:
  43 / 43 PASS.
- Strict check (r449d, `LANDVERIFY_STRICT_HEADERS=1`, HEAD v new): all 43 HEADER_POLICY at HEAD (their existing local derived models); 42
  unchanged, 0x007E4A90 now strict PASS. No regression.
- self_symbols.tsv takes the 43 new symbols.

## After
Tracker: agree_pdb 31,131 (+43: 30 agree_unverified and 13 rtti_identified -> agree_pdb), T3 19,886 -> 19,873, NF483's dry run.
Not applied: NF483's NAME_FIXES line for 0x005BC6ED / slot 46 (needs a second source).
