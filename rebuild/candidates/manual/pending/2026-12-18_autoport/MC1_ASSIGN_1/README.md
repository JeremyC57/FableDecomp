# Kit MC1_ASSIGN_1: 1 new row, NUISystem::CUILocaleGraphicsDef::operator= 0x00462FB1 (missing-code round, MC1)

Producer MC1 (missing-code inventory, 2026-12-18). Base commit 5c853654f6 (origin/FullDecomp). Gated in a clean clone by the shared
`coordinator/kit/land_check.sh`: `logs/land_check.log`, last line `KIT_MC1_ASSIGN_1_GATES_PASS`. Nothing committed.

## What the kit does
- **1 new manifest function**: 0x00462FB1 `??4CUILocaleGraphicsDef@NUISystem@@QAEAAV01@ABV01@@Z` (51 bytes, Ego_r + FableWin).
  - The landed Copy 0x00462FAC is just `jmp 0x00462FB1` and references this spelling. It is one of the full-link probe's unresolved
    externals (missing109), so this row closes a link break.
  - engine/NUISystem_CUILocaleGraphicsDef.h already declares the assignment. The row writes it out, as the landed LAddress::operator=
    0x00841F60 does: the CParentDefClassBase base call 0x00431ED0, the map assignment 0x00462FE4, the vector assignment 0x0045BC09
    (`FABLE_RETAIL_STLP_VECTOR_ASSIGN`) and HelpRingPic.
  - It is a size-mode TU, with the landed Copy's opt-ins. **RELOCATION_MATCH**; the test passes. 0 tracker moves (already agree_pdb).

## Held back (needs a ruling: a misnamed landed row)
- 0x00F29F70 is the real `??4CRegionScriptDef@@QAEAAV0@ABV0@@Z`. Evidence:
  - The landed CRegionScriptDef::Copy 0x00F29F60 tail-jumps to it, and reloc_bindings.tsv binds that spelling there.
  - It copies four longs, which matches Ego_r's four members.
- The landed 0x00F2A250 TU already emits it as a no-home pick-any copy. A thin Option S row grades RELOCATION_MATCH (source ready in the
  producer scratch, k7/00f29f70.cpp).
- That thin row fails the gate's one-name-one-address check: the landed row **0x007D79C0** also claims `??4CRegionScriptDef`.
- 0x007D79C0 is really an out-of-line `??4CCardDef@@QAEAAV0@ABV0@@Z`. It copies two longs at +0x3C/+0x40, which are Ego_r CCardDef's
  CardName/CardVal, and it sits between ~CCardDef 0x007D7950 and CCardDef() 0x007D7A00. FableWin and Ego_d carry the symbol.
  - Respelling it as a strong definition clashes at 6b with the implicit pick-any `??4CCardDef` that 7 landed objects emit (0x004EC03F,
    0x004FA0A9, ... 0x007D75A0).
  - The copy emitted by 0x007D75A0 is 102 bytes, not retail's 63, so no landed TU is yet known to emit retail's copy.
  - The fix is a TU-shape question (which TU emits the 63-byte copy), not a small edit.

## Gate notes
- Header policy: 0 gained warnings. pk_all NEQ 0. Link 0 LNK2005. vtgate2: no vftable.

## Landing
- Queue subject: `land: MC1_ASSIGN_1, NUISystem::CUILocaleGraphicsDef::operator= (0x00462FB1) gets a manifest row and a byte-matching source, 1 row (missing-code kit MC1_ASSIGN_1)`
- Body: `The landed Copy 0x00462FAC tail-jumps to the locale-graphics def's declared copy assignment, which had no row and was unresolved at the full link. The row writes the assignment out on engine/NUISystem_CUILocaleGraphicsDef.h in a size-mode TU: RELOCATION_MATCH, test PASS, 0 tracker moves, 0 LNK2005.`
