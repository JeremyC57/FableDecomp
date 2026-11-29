# Landing hp2 (2026-11-29): R493-1 pick-any ports, the GetDef owners, the CInputEvent copy ctor, and Codex 0x00850A80 / 0x009F57A0

Hand-back: `pending/2026-11-29_hp2_handback/` (NOTES, VERDICTS, RULINGS_NEEDED, NAME_FIXES, HEADERS.diff).

## Header
`engine/CWorld.h` adds one opt-in, `FABLE_RETAIL_CWORLD_SETASPAUSED_OUTOFLINE`: retail's out-of-line SetAsPaused compares the argument
with the flag. The old body stays under `#else` (add-only), and one assert is pinned (`FABLE_STATIC_ASSERT_AT(1074, ...)`).
- equiv_check: 0 of 57,423 rows differ; a planted typedef flagged 40 of 40 direct includers.
- Coordinator recheck after NF495 landed: its 23 rows plus 2 includers all PASS on the new header.

## Units (land_scripted; one batch dir each, `2026-11-29_landing_hp2_<unit>/`)

| Unit | Rows | Self |
|---|---|---|
| surface_unlock | 0x009F2DC0 | `?DoUnlock@CVertexBufferWin32@@QAEXXZ` -> `?Unlock@CSurface@@QBEXXZ` |
| volume_unlock | 0x00A67410 | -> `?Unlock@CVolume@@QBEXXZ` (local CVolume model, ruling Q4) |
| setaspaused | 0x0049D8F0 + the copiers 0x0049F3F0, 0x004A2F10, 0x004A5A40, 0x004A3740 | `QAEXD` -> `?SetAsPaused@CWorld@@IAEX_N@Z` |
| getdef_owners | 0x0042AF3C, 0x006D3EF0, 0x005DA300 | none (R3 owner ports to pick-any) |
| inputevent_copy | 0x009E4850 | Leaf `??0CInputEvent` -> `??0CInputEvent@@QAE@ABV0@@Z` (pick-any from CInputEvent.h) |

- Each self now emits its shared header body (for CVolume, its copiers' local body) as a pick-any COMDAT. Every leaf is raw-equal HEAD
  v new, with identical relocation pairs.
- All copies of the new names are EQ at their self; the 4 SetAsPaused copies were NEQ at HEAD.
- Result: 13 rows landed, 0 held.
  - setaspaused first held on 0x004A3740, which two queue lines name in their unit column (nf291 0x004ACF90, and the answered nf290
    line). Both lines were pulled for the rerun; nf291 was restored.
- Catalog edits:
  - relabel 0x009F2DC0 / 0x00A67410 to CSurface::Unlock / CVolume::Unlock (Module too);
  - install 0x0049D8F0's test (char -> bool);
  - self_symbols for the changed selves, plus first lines for 6 rows that had none.
- T3: the answered lines (nf290 0x0049D8F0, nf349 0x0042AF3C) close. The nf291 / nf303 / nf360 lines released for the run were
  restored. The queue diff is exactly those 2 lines.

## Codex rows (vland with LANDVERIFY_STRICT_LEAF=1; the oracle bytes were cut from Fable.exe at landing)
- **0x00850A80 CContextSensitiveItemDef::IsValidOverride:** RELOCATION_MATCH PASS; purity **retail_asm** (its GFFloatToLongCeil evidence
  line). It lands on the getdef_owners ports, so the 3 LNK4006 duplicates that held it (ruling NF494 Q3) are gone.
  - Codex's open check (a stale receiver on component allocation failure) is retail's own behaviour: the bytes match retail.
- **0x009F57A0 CInputManager::Update:** RELOCATION_MATCH PASS with `/d2inlT70`; genuine. It lands on NF495 b1's binder units and the
  inputevent_copy port, so the LNK4006 on `??0CInputEvent@@QAE@ABV0@@Z` (NF495 Q1) is gone.
- **Tracker** (after NF495 b3): agree_pdb 31,453 -> 31,457, 0 new splits; 0x009F2DC0, 0x00A67410 and 0x0049D8F0 close.
- **s_unit_check:** 208 units, 0 failed.

## Rulings (advisor, as the expert game reverse engineer; journal 2026-11-29)
- **Q1:** accept the CWorld opt-in and the two local operand-order edits. Flipping the header default is booked as one port line.
- **Q2:** hold 0x007EA290. Search the PDB member lists for the accessors that test bit 4 and bit 1, and use a name only with two
  sources.
- **Q3:** HP1's R3 ruling covers 0x0042AF3C (all 7 copies are equal).
- **Q4:** accept the local CVolume model; a new `engine/CVolume.h` is booked for the next header pass.
- **Q5:** T3 as above.
- **Q6:** `??0CDefClassBase@@AAE@XZ` at 0x0042D9E0 is proven (Ego_d + FableWin). It lands later as a unit with its callers, and should
  clear the 0x00630350 duplicate.

## Whole-set link (coordinator, after landing)
- The 37 objects (the units, the Codex rows and their definers as HP2 listed them) were regraded on HEAD: 37 PASS.
- The /FORCE link shows 4 duplicates, all existing same-TU pairs HP2 reported: `?Lock@CSurface`, `?GetPixelFormat@CSurface`
  (0x009F40A0 v 0x009F3B00), and `?Lock@CVolume` (0x00A67950 / 0x00A67A20 v 0x00A67860). They are booked for HP3 with `engine/CVolume.h`.
- A planted second copy of 0x009F57A0 adds 1, so the control works.
