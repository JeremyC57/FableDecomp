# Advisor work kit r02: the 0x00C16580 class renamed to PKCCustomDrivers (2026-12-15)

RULINGS Q5 0x00C16580 (OWNER-3): the libpk class behind the vftable at 0x012B2AB0 had three placeholder names in the tree
(`CVtable012b2ab0` in `libpk/CVtable012b2ab0.h`, `CSteeringHelper6C` as the 0x00C094A0 member type, and `CHelper_00c09380` in the
0x00C09380 row). This kit replaces all three with one best-guess name, `PKCCustomDrivers`, and regrades every landed row that uses it in
place. Staged and gated, nothing landed. Gated on origin/FullDecomp 4060f184db by `land_check.sh` (`logs/land_check.log`). Last line of a
passing run: `ADV_R02_GATES_PASS`.

## Why this name (no PDB / RTTI name exists)
- The class implements the PDB-backed interface `LHA::CCustomDrivers` (both pure slots, `Add16BitDriver` / `RemoveDriver`, at
  0x012B2AA8). `CSoundSystem::GetCustomDrivers` (0x00C0A560, PDB) returns its address as an `LHA::CCustomDrivers*`.
- Bounded search for an implementer name, nothing found: the Ego_r / FableWin / Ego_d name sets and type records, retail RTTI (libpk has
  none), the GameCODA 2.10 SDK tree and libraries, the FSE manifest, Aeon's Lua ports, and the Anniversary RTTI data (libpk is TLC-only).
- libpk's own classes use the `PKC<Name>` prefix (assert strings `PKCAutoDelete.h`, `PKCFrallocStatic.h`, `PKCMailbox.h`, ...). So the
  implementation of `LHA::CCustomDrivers` is named `PKCCustomDrivers`.
- `DESCRIPTIVE.tsv` adds six `rebuild/oracles/descriptive_names.tsv` lines (0x00C16310, 0x00C164B0, 0x00C16580, 0x00C165A0, 0x00C097F0,
  vftable 0x012B2AB0). Each says no PDB / RTTI name was found (insufficient naming evidence) and gives the basis.

## What changes
- New header `rebuild/include/libpk/PKCCustomDrivers.h` (`struct PKCCustomDrivers : LHA::CCustomDrivers`, 12 bytes: vptr, `m_pSource`,
  `CScriptHost* m_pHelper`). The old `libpk/CVtable012b2ab0.h` is deleted. `engine/CSoundSystem.h` / `CSoundSystemOwner.h` include it and
  type the member `CustomDrivers`.
- Five rows are renamed with their files (old paths deleted, FILES kind `delete` with the HEAD sha1): 0x00C16310 `Add16BitDriver`,
  0x00C164B0 `RemoveDriver`, 0x00C16580 destructor, 0x00C165A0 constructor, 0x00C097F0 `??_G`.
- In place: the CSoundSystem constructor 0x00C094A0 and destructor 0x00C09380 (the binders; both grade plain headers at HEAD, so they are
  in `HDR_AS_HEAD.txt`), the three unwind funclets 0x01211CC0 / 0x01211CD2 / 0x01211CE4 (include paths; Option S thin rows), the eleven
  0x01210Bxx funclet tests and the 0x00C094A0 test (spelling only).
- The header equivalence check found 10 more includers whose preprocessed text changes (0x00C089F0, 0x00C08B70, 0x00C0A550..0x00C0A5B0,
  0x00C34410). They are in `OWNERS.tsv` and regrade with the kit. 31 owners in all.
- Tables: three class-line replaces, 16 deletes and 3 replaces of slot-callee lines that bound the placeholder spellings; catalog,
  oracle, manifest relabels and labels to match. `RENAMED.tsv` / `RESIDUAL_OK.tsv` feed the residual-binder census (0 residual binders).

## vtgate2 (VT_ACCEPT.tsv)
vtgate2 finds retail vftables only through RTTI `.?AV`. libpk has no RTTI, so the objects of 0x00C16580, 0x00C165A0 and 0x01211CE4 read
"retail vftable not found" (HEAD read the same for `??_7CVtable012b2ab0@@6B@`, but the symbol text differs). The slots were checked by hand
(`logs/VT_PROOF.txt`): the interface table matches retail 0x012B2AA8 (two `_purecall`), and the implementation table matches retail
0x012B2AB0 (slot 0 = 0x00C16310, slot 1 = 0x00C164B0, two slots).

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 46 / 46 MATCH or RELOCATION_MATCH, test PASS |
| header equivalence | 71 includers, 11 differ, all kit rows / owners |
| pk_all | 0 gained NEQ |
| vtgate2 | 16 objects: 13 OK, 3 as recorded in VT_ACCEPT.tsv |
| real VC7.1 link | 31 owner objects, LNK2005 gained 0 |
| tracker | 12 moves = EXPECTED_MOVES.tsv; no address gains a spelling outside it |
| residual-binder census | 0 |

The tracker moves: the five rows and the vftable go to `agree_descriptive` (from `standin` / `split_unknown`; the vftable from `agree_std`,
since its class name is now a descriptive one); the three funclets go to `agree_std`. Three callees settle as their binders change:
0x00C0EAD0 / 0x00C0EC10 (`CScriptHost`) to `agree_descriptive`, 0x00C1BD10 `CSoundPlayParameters` ctor to `agree_unverified`.

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r02. Independent of r01, so it can land in any order.
