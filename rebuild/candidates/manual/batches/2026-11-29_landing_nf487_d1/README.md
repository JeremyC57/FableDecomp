# Landing nf487 d1-d4 (Account A, 2026-11-29): 15 T1 callers and two research name fixes (agree_pdb 31,215 -> 31,232)

Hand-back: `pending/2026-11-29_nf487_handback/` (NOTES, STATUS, TRIAGE, RESEARCH, NAME_FIXES, RULINGS_NEEDED). Tools:
`naming_batch/agent_tools/nf487/`.

## Rows
- **d1 (7):** 00453E51 008902B0 00899CF0 008B6530 0041735A 006A73F0 006A7400: one-object `@x@4` stand-ins the generator had declined (its
  regex swallowed `__attribute__((fastcall))` into the last parameter); 008B6530 calls the virtual PDB member qualified; 0041735A puts its
  arguments in PDB order (R485-3) and lands with its renamed test stub (q2, `tests/`). Regression control: the 18 lines the old generator
  produced come out byte-identical.
- **d2 (2), research name fix R481-11:** 0x0042DED5 (GPlayMusic) respelled GetDVDMusicDir -> GetHDMusicDir (`access_fix.py --rename-pairs`)
  and NF481's held 0x006BE080 regenerated; one unit (coordinator copy, so 0x006BE080's table line applies only with 0x0042DED5's delete).
  Identity: 0x0041A3F0 = GetDVDMusicDir, 0x0041A3D0 = GetHDMusicDir from the call order in retail RegisterMusic and both donor builds and
  from definition (TU) order, two independent orders; the landed selves already carry these names. **The bodies do not discriminate** (the
  landed and donor bodies of both names return the same literal). GetDVDMusicDir now has one target in reloc_bindings.tsv
  (split_pdb_multi 44 -> 43).
- **d3 (4):** 00587A41 00688BA0 00753C70 0088E8D0: a parameterless member stand-in becomes the fastcall free / static function taking the
  object.
- **d4 (2), R485-2 pilot under R487-3:** 00F2A0F0 and 004336BC take `reinterpret_cast<row pointer type>(&Q::Alloc)` of the static PDB
  allocator (`CDefClassInit::AllocFunc` is `__cdecl`; a parameterless `__fastcall` has the same call sequence).

## Gates (NF487)
vland HEAD = new at one path, objgate ALL_EQ with `.drectve` equal, name_gate, pk, /FORCE link with linkv, xrcheck / xr2, compiled census,
r449d strict check HEAD v new (no landed row flips; the 2 + 10 rows that flipped are held in d1_hold / d3_hold as header ports).

## At landing
15 locks released; land_scripted.py 7 / 2 / 4 / 2 PASS; table 20 deletes + 5 adds, 0 misses, no new multi-target symbol. No row object
names a deleted (symbol, target) pair (the one textual hit is 0x006BE080 binding GetDVDMusicDir at its correct target 0x0041A3F0, the added
line). Tracker: agree_pdb 31,232, T1 1,680, split_pdb_multi 43.

## Not landed
`t1_ruling` (9 table-only CInputProcess deletes): R487-2 says census, not a declaration scan. The CBossDef / CHeroMorphDef destructor fix
(R487-1) is its own unit batch.
