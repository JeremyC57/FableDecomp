# nfb9b (NFB12): the four CSymbolMap destructor binders now call the virtual PDB self (PRIORITY nfb9b)

`~CSymbolMap` at 0x006FD040 has the self `??1CSymbolMap@@UAE@XZ`, spelled the same in Ego_r and FableWin. It is virtual because CSymbolMap derives from CBaseClassNonCopyable. Neither PDB set has the QAE spelling.

Four landed binders declared the destructor non-virtual, so they bound the stand-in `??1CSymbolMap@@QAE@XZ`. This run changes all four. No header changes and no test changes.

## Rows (4)
| row | how |
|---|---|
| 0x006FD330 NAnimationEvents::CManager `??_G` | The local `CSymbolMap { _body[0x24]; ~CSymbolMap(); }` is replaced by `#include "engine/CSymbolMap.h"` (default branch, no opt-in). |
| 0x006FD400 CCountedPointer<NAnimationEvents::CManager>::DeleteData | Row-local `CSymbolMap { virtual ~CSymbolMap(); _body[0x20]; }` and the owner row's STLport model (re-hand, below). |
| 0x00AF2160 NParticleEngine::CParticleDataBank `??_E` | Same change. |
| 0x006F9BE0 NAnimationEvents::CManager::Save | Kept row-local, with `virtual ~CSymbolMap()` and `_body[0x20]` after the vptr, so the size stays 0x24. |

Why 0x006F9BE0 does not use the engine header: the row has its own local models of CBaseClassNonCopyable, CCharString and CWideString. engine/CSymbolMap.h pulls in engine/CBaseClassNonCopyable.h, and that clashes with them. Moving this row onto the header means porting those classes as well, which is left as a follow-up.

## Tables
- TABLE_CHANGES.tsv has 1 delete: `??1CSymbolMap@@QAE@XZ 006fd040`. Its listed witness is 006f9be0; all four binders emitted that line.
- No add line is needed. The UAE pair is already bound (witness 006fa4e0).
- There are no SELF_SYMBOLS lines, because no row's self changed. relabel.tsv is empty.
- The witness stage derived 1 HP26 slot add: `??_ECDiskFileWin32@@UAEPAXI@Z` 004016b0, witness 006f9be0 (evidence/SLOT_TABLE_CHANGES_1.tsv). It comes from the vtable of the local CDiskFileWin32, which HEAD already emits, and is passed on for the lander. There are 0 missing leaf pairs.

## Gates (evidence/)
| gate | result |
|---|---|
| non-strict | RELOCATION_MATCH x4, as HEAD; the after sandbox gives the same |
| strict | HEADER_POLICY x4, as HEAD (other local models) |
| pk | identical to HEAD (0x006F9BE0 has 1 NEQ in HEAD and new alike); nothing gained or lost, so symeq does not apply |
| relsym | 0 problems |
| vtgate2 / vtmi | OK x4 |
| ppcheck | same x4 |
| purity | genuine x4 |
| land_check rest | PASS after the claim check |
| tracker | 1 move: 0x006FD040 split_fixable -> agree_pdb |

## Re-hand (2026-12-08): the lander's post pk NEQ on 0x006FD400
The first hand-back was reverted. Post pk found a reach-only `??_GCManager` in 0x006FD400 that was NEQ against the owner 0x006FD330: 67 bytes v 65, with an extra `push ecx` / `pop ecx`, and the copy called `std::__destroy_aux`.

**The cause is older than this run.** HEAD's 0x006FD400 object has the same 67-byte copy (evidence/SYMEQ.txt). The pk stage only reports it now because the respelt `??1CSymbolMap` relocation gives the copy a new hash.
- In HEAD, `__destroy_aux` was declared only, so the `__false_type()` temporary got its own stack slot (the push ecx).
- The vector dtor was two forceinline levels.

**The fix (0x006FD400 only):**
- The STLport model follows the owner row 0x006FD330:
  - `__destroy_aux` defined (noinline, std::, as before);
  - a one-level `~vector`;
  - `pair`, `CSmallVector` (Start / Size / Clear) and `CEvent` complete.
- CSymbolMap is row-local, as in 0x006F9BE0: `virtual ~CSymbolMap(); _body[0x20]`.

**Results:**
- `??_GCManager` here is now byte-equal to the owner's (65 bytes; relocation names masked, since `__destroy_aux` is std:: here and global in the owner, and both spellings are bound to 0x006FB8A0).
- The leaf DeleteData is unchanged (symeq-equal to the first hand-back).

**What 0x006FD400 gains:**
- `std::__destroy_aux` is EQ at 0x006FB8A0 (47 v 47).
- `??_G` / `??1 pair<ulong,CSmallVector<CEvent,32>>`, `_Destroy`, `~CSmallVector` and `Clear` are NOADDR pick-any copies.
  - The gained `??_G?$pair` is byte- and relocation-equal to HEAD's landed 0x006FD330 copy (global namespace there). Only the self label differs.

**Re-run gates:**
| gate | result |
|---|---|
| grades | RELOCATION_MATCH x4 (after sandbox the same); strict HEADER_POLICY x4, as HEAD |
| pk v HEAD objects | 0x006FD400 has 2 EQ / 26 NOADDR (HEAD 1 / 23); the others are identical to HEAD |
| relsym | 0 problems |
| vtgate2 / vtmi | as HEAD |
| purity | genuine x4 |
| land_check rest | PASS after the claim check |
| witness stage | as before |
| tracker | 1 move, 0x006FD040 split_fixable -> agree_pdb |
