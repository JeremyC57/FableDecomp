# PLAN4 kit P4A_HOME1: the CGame / CInkeyBuffer / CScratchBuffer home constructors as Option S thin rows of their initializers (vtgate2 BAD -> OK), plus ??_GCGame (1 tracker move)

Staged and gated; nothing is landed. PLAN4 agent A, round 10. Follow-on of P4B_EP9 (641c2ebe6e), which measured that the thin
`_$E2` thunks' pick-any ctor copies do not clash with the strong homes, and left the homes' vtgate2 fix to agent A.

- Gated on origin tip 9d77c40483 (at or after 641c2ebe6e, as the coordinator asked). `logs/gate_P4A_HOME1.log`, run 1: **KIT_P4A_HOME1_GATES_PASS**.

## Rows (4, in place; no source renamed, no new row)
Each ctor row's HEAD source was a row-local model whose stand-in vtable (one `virtual void v00()`) made vtgate2 read BAD for the class's
`??_7` (HEAD: slot 0 `?v00@<Class>@@UAEXXZ`, want `??_G<Class>@@UAEPAXI@Z`, measured on the HEAD objects). The real class is already modelled by the unit that constructs the global, and VC7.1 emits the inline constructor (and the
compiler-generated `??_G`) as pick-any COMDATs beside the vtable in that unit. Each row now includes that unit with no code of its own:
the Option S thin-row pattern of the landed 0x009F49E0 / 0x009F4A30 (NF422 ctor-owned units).

| row | self (unchanged unless noted) | includes (parent) | leaf | vtgate2 |
|---|---|---|---|---|
| 0x00413200 | `??0CGame@@QAE@XZ` (FableWin, one PDB: ONE_PDB.tsv) | 0x01219F00 `dynamic initializer for 'GGame'` | EQ 18 bytes | `??_7CGame@@6B@` 0x0122E59C BAD -> OK |
| 0x009F49B0 | `??0CInkeyBuffer@@QAE@XZ` (FableWin, one PDB) | 0x01224250 `dynamic initializer for 'GInkeyBuffer'` | EQ 18 bytes | `??_7CInkeyBuffer@@6B@` 0x0129C784 BAD -> OK |
| 0x009F4A00 | `??0CScratchBuffer@@QAE@XZ` (FableWin, one PDB) | 0x01224270 `dynamic initializer for 'GScratchBuffer'` | EQ 18 bytes | `??_7CScratchBuffer@@6B@` 0x0129C790 BAD -> OK |
| 0x00413230 | `?ScalarDeletingDestructor@CGame@@QAEPAXI@Z` -> `??_GCGame@@UAEPAXI@Z` | 0x01219F00 | EQ 30 bytes | HEAD object had no vftable; now `??_7CGame@@6B@` OK |

- 0x00413230 is the CGame sibling of the landed thin rows 0x009F49E0 / 0x009F4A30. Its identity is NF424's: retail RTTI `.?AVCGame@@`
  of vftable 0x0122E59C, slot 0 holds 0x00413230, and `??_G` is the compiler-generated name (the same basis as its two siblings).
  The old stand-in spelling had no reloc_bindings line and no descriptive_names line (step 3d: 0 landed objects define or reference it).
- Tests are unchanged (self-contained behaviour models).
- OPTION_S.tsv names the four thin rows and their parents, so the owner link compares one object per unit (7b: 0 LNK2005 either side).

## Gates (run 1 at 9d77c40483)
- Step 1: include_gate clean (no landed includer of any of the four sources).
- Step 3: 0 table lines; 1 self_symbols line replaced (0x00413230). Step 3c: symbols at 2+ addresses 1021 -> 1021.
  Step 3d: 1 symbol leaves (`?ScalarDeletingDestructor@CGame@@QAEPAXI@Z`), 0 landed definers or referencers.
- Step 4: regrade 4 / 4 strict (headers + leaf). HDR_AS_HEAD lists all four rows.
- Step 5: pk_all EQ 4, NEQ 0. No-home copies gained 4, listed (unbooked, unreached), no bookings: `??1CGame@@UAE@XZ` (0x00413200,
  0x00413230), `??1CInkeyBuffer@@UAE@XZ` (0x009F49B0), `??1CScratchBuffer@@UAE@XZ` (0x009F4A00). These are the same copies the parent
  units already emit (P4B_EP9 listed the first two).
- Step 6: vtgate2 4 objects, 4 OK; VT_ACCEPT empty (the change is BAD -> OK only).
- Step 6b: 0 clashes, 0 HEAD debt. The selection-change check notes the 3 ctor selves go from NODUPLICATES to pick-any (the intent).
  New-self definers: the 5 outside objects that define the 4 selves are the parent units themselves and their landed thin rows
  (0x01219F00; 0x01224250, 0x009F49E0; 0x01224270, 0x009F4A30). Hand check (comdat_cmp, `logs/DEFINER_CHECK.txt`): each new self is
  IDENTICAL to its parent unit's copy (same source, same flags).
- Step 7d: LEAFEQ PASS for all four. Step 7b: owner link 0 LNK2005 / LNK1169 lines either side, 0 gained.
- Step 8: moves 1, expected 1; 0 addresses gain a spelling outside EXPECTED_MOVES.
- N1_TOOLS3 lines: NEQ 0, bookings 0, listed copies 4 (above).
- Multi-target: none new. LNK2005: none (and no LNK1169).

## Tracker moves (EXPECTED_MOVES = the tracker dry run, `logs/TRACKER_DRY.txt`, and gate step 8): 1
| address | from | to |
|---|---|---|
| 0x00413230 | rtti_identified | agree_pdb |

The three ctor rows stay `agree_pdb` (their names were already right); what they gain is a correct vtable: vtgate2 BAD -> OK on three
class vftables, a truth fix, not a tracker move.

| kind | screened | passed | failed | unopened |
|---|---:|---:|---:|---:|
| home ctor thin rows (vtgate2 fix) | 3 | 3 | 0 | 0 |
| E1 `??_G` thin row (CGame) | 1 | 1 | 0 | 0 |

## T3
Fixed: none (no T3_PORT_QUEUE line names any of the four rows). Added: none.

## Beside agent B
B's next pair kit carries the GScratchBuffer thunk 0x0122A9F0, which also includes 0x01224270. The files are disjoint (both only
`#include` the initializer); whichever lands second regates (the queue reruns land_check on the current tip).

## Landing
- **Queue subject:** `land: P4A_HOME1 the CGame, CInkeyBuffer and CScratchBuffer home constructors become thin rows of their initializers (vtgate2 BAD to OK), and 0x00413230 takes its ??_GCGame name (1 move)`
- **Body:** `0x00413200 / 0x009F49B0 / 0x009F4A00 drop their stand-in vtable models and include the initializer units 0x01219F00 / 0x01224250 / 0x01224270 that emit the inline constructors and the real vtables (leaf EQ, vtgate2 OK); 0x00413230 does the same and takes ??_GCGame@@UAEPAXI@Z. Gated at 9d77c40483, 1 tracker move.`
