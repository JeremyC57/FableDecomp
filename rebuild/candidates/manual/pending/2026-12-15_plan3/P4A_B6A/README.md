# PLAN5 kit P4A_B6A: five B6a self rows take the PDB signatures their landed callers already bind (5 tracker moves)

PLAN5 agent A, round 22, work order item 2 (B6a by unit size, bundled). Each self leaf spelled a stand-in signature, while its landed
caller already binds the address by the PDB spelling. The self takes that spelling. Each spelling is the only overload of its name in both
Ego_r.pdb and FableWin.pdb. Only the five self sources and self_symbols change; no binder or table line changes.

## Rows (5 respelt selves)
| self | new self (Ego_r + FableWin) | was | caller binding it |
|---|---|---|---|
| 0x00798DD0 | `?HasBeenCustomer@CTCShopKeeper@@QBE_NPBVCThing@@@Z` | `...@@QAE_NPAVCThing@@@Z` | 0x00799E30 |
| 0x007509D0 | `?SetDiscovered@CTCDiscovery@@QAEX_NPBVCThing@@@Z` | `...@@QAEX_NPAVCBaseObject@@@Z` | 0x009378F0 |
| 0x0046944C | `?TransferBinaryIn@CBlendedParticleEffectSet@@QAEXAAVCMemoryDataInputStream@@@Z` | `...@@QAEXAAVCDataInputStream@@@Z` | 0x00469381 |
| 0x00760870 | `?IsPosInAnyShape@CTCShapeManager@@QBE_NABVC3DVector@@@Z` | `...@@QBE_NABVC2DVector@@@Z` | 0x0074A260 |
| 0x00640320 | `?OnUpdate@CEngineManager@@QAEX_N@Z` | `?OnUpdate@CEngineManager@@QAEXPAX@Z` | 0x004A5A40 |

Notes per row (each carries a `// Naming (PLAN5 agent A, P4A_B6A): ...` line and its full new `// Leaf:` line):
- 0x00798DD0: const member taking `const CThing*`. The row-local CRetailVector's begin / operator[] become const members, still
  returning `T&`, so the local model's inline helper names change too.
- 0x007509D0: takes `const CThing*` (forward-declared). The intelligent pointer gets it as `(CBaseObject*)`: offset 0, incomplete
  classes, so no code.
- 0x0046944C: takes `CMemoryDataInputStream&` and reads it through the row's CDataInputStream base model by reference cast, the same
  way as P4A_C7I 0x00A754E0. No new local class.
- 0x00760870: takes `const C3DVector&` (forward-declared), read as the row's C2DVector by reference cast. Only X (+0) and Y (+4) are read.
- 0x00640320: takes `bool`, forwarded to each component's OnUpdate (slot 9, local model).
- Every leaf is BYTES EQ to HEAD (probe `cmpc`). Only the self symbol changes; no undefined symbol differs.

Left out:
- 0x006A81F0 (`??RCThingFilter_NoiseCameFromThing@@QBE_NABVCThing@@@Z`, BYTES EQ). Gate run 1 stopped at 6b because the landed
  0x00744FB0 emits an inline pick-any copy of that spelling (through GFFilter_Bind2), while the row would define it strongly.
- From S1_SIG4's LEFT list: 0x0042DAE0 and 0x00477964 (orphan / 6b traps), and 0x007C8660 (nested enum EWEAPON_STATE missing from
  engine/CTCSpecialAbilities.h).

## Tables
- self_symbols: 5 respelt in place. reloc_bindings: no change (each caller's line already names the PDB spelling).
- DECISIONS.tsv: 5 lines, and `decisions_check.py --pending` passes them all.

## Gates (`logs/land_check.log`, run 2, gated on 091ee18f60; last line `KIT_P4A_B6A_GATES_PASS`)
- Run 1 (6 rows) stopped at 6b: 0x006A81F0's new self is emitted pick-any by the landed 0x00744FB0, so the row was dropped (see Left out).
- **1:** include_gate 5 paths, 0 includer lines. placeholder_gate 0 new. **1e:** header policy 0 gained warnings, 0 notes.
- **3d:** 5 old self spellings leave, 0 still live. **3b:** not run (no table replace / delete).
- **4:** 5 / 5 MATCH or RELOCATION_MATCH PASS (strict headers + strict leaf).
- **5:** pk_all EQ 1, NOADDR 14, **NEQ 0**. **6:** vtgate2 1 object with a vftable, 1 OK. **6b:** 0 clashes, 0 HEAD debt; new-self check 5 new selves, 0 outside definers.
- **7b:** owner link LNK2005 / LNK1169 0 (HEAD 0). **7d:** LEAFEQ PASS 5 / 5.
- **8:** moves 5 == expected 5; T3 lines added 0.

## Tracker moves (5)
| address | from | to |
|---|---|---|
| 0x00798DD0, 0x007509D0, 0x0046944C, 0x00760870, 0x00640320 | split_fixable | agree_pdb |

## Landing block
Queue subject: `land: P4A_B6A, five B6a selves take the PDB signatures their landed callers bind, 5 tracker moves (PLAN5 kit P4A_B6A)`

- Body: `Five self rows respell their leaves to the Ego_r + FableWin signatures their landed callers already bind: 0x00798DD0 CTCShopKeeper::HasBeenCustomer(const CThing*) const, 0x007509D0 CTCDiscovery::SetDiscovered(bool, const CThing*), 0x0046944C CBlendedParticleEffectSet::TransferBinaryIn(CMemoryDataInputStream&), 0x00760870 CTCShapeManager::IsPosInAnyShape(const C3DVector&) const, 0x00640320 CEngineManager::OnUpdate(bool). Every leaf byte-equal to HEAD; self_symbols respelt, no table line changes; 5 tracker moves.`
