# Kit MC1_SMALLVIRT_1: 8 new rows, small referenced virtuals from six classes, plus 2 add-only header opt-ins (missing-code round, MC1)

Producer MC1 (missing-code inventory, 2026-12-18). Base commit 2351e9677b (origin/FullDecomp). Gated in a clean clone by the shared
`coordinator/kit/land_check.sh`: `logs/land_check.log`, last line `KIT_MC1_SMALLVIRT_1_GATES_PASS`. Nothing committed.

## What the kit does
- **8 new manifest functions** (NEW_ROWS `manifest = add`, BOUNDS.tsv, LABELS.tsv, SELF_SYMBOLS.tsv). Each one is a vftable slot that
  had no manifest line (referenced code in the missing-code inventory). The image gives the slot for each row and it is cited in
  LABELS.tsv. **7 MATCH, 1 RELOCATION_MATCH** (the call to IsFinished); tests PASS.
- Names: every leaf is in both the Ego_r.pdb and FableWin.pdb name sets. No descriptive names.
- **2 header edits** (FILES.tsv kind `replace`, HEAD sha1 in column 6): `engine/CTCCombat.h` gains `FABLE_RETAIL_CTCCOMBAT_DRAWPREPARE` and
  `engine/CTCStockItem.h` gains `FABLE_RETAIL_CTCSTOCKITEM_DRAWPREPARE`. Each opt-in only declares the CTCBase slot 11 override.
  Both are off by default and only this kit's rows turn them on; neither changes the layout or adds a slot. The gate measured 121 includers
  of the two headers: 2 objects differ, and both are kit rows.

| address | bytes | row | model |
|---|---:|---|---|
| 0x0087BBD0 | 11 | NCameraModes::CScriptedControl::IsShortenOnOcclusion (vtable 0x0125C58C slot 6) | local model of the landed sibling Update 0x0087BBC0; tail jump to module slot 3 |
| 0x0087BBE0 | 11 | NCameraModes::CScriptedControl::IsStretchAroundHero (slot 8) | same; module slot 4 |
| 0x0064427C | 25 | NPlayerGui::CDrawRenown::ClearPrimitivesIfNecessary (vtable 0x0125A550 slot 0) | text of the landed CDrawMoney 0x00644263 (PRenown +0x2D4) |
| 0x00644295 | 25 | NPlayerGui::CDrawMorality::ClearPrimitivesIfNecessary (vtable 0x0125A55C slot 0) | same (PMorality +0x2DC) |
| 0x00733200 | 3 | CTCCombat::DrawPreparePrimitivesForRendering (vtable 0x0126724C slot 11) | engine/CTCCombat.h + the new opt-in |
| 0x007F4E70 | 3 | CTCStockItem::DrawPreparePrimitivesForRendering (vtable 0x01240C1C slot 11) | engine/CTCStockItem.h + the new opt-in |
| 0x0097C730 | 6 | NEntityEvents::CEventCreatureCharging::GetType (vtable 0x012989D4 slot 1) | engine/NEntityEvents_CEventCreatureCharging.h |
| 0x00A42810 | 29 | CLipSyncDataBankEntry::CData::IsResourceLoaded (slot at 0x0129D3B4) | engine/CLipSyncDataBankEntry.h, the opt-ins of the landed row 0x00A43DF0 |

## Gate notes
- Tracker: 8 expected moves (untracked `-` -> agree_pdb), listed in EXPECTED_MOVES.tsv.
- Header policy: 0 gained warnings. 8 notes cover the local CScriptedControl / CDrawRenown / CDrawMorality models: the landed siblings
  0x0087BBC0 and 0x00644263 use the same text, and no shared header declares these overrides.
- pk_all: EQ 0, NEQ 0, NOADDR 9 (unreached pick-any inline copies, unbooked: `logs/NOHOME_gained.txt`). Step 6b passed.
- vtgate2: no row emits a vftable. Link: 0 LNK2005.
- Held back: 0x0097C740 ??_GCEventCreatureCharging (see the producer notes; the landed 0x0097BDA0 includes the header with an
  out-of-line destructor).

## Landing
- Queue subject: `land: MC1_SMALLVIRT_1, eight small referenced virtuals (camera, player GUI, TC draw, event, lip-sync) get manifest rows and byte-matching sources, 8 rows (missing-code kit MC1_SMALLVIRT_1)`
- Body: `Eight vftable slots of CScriptedControl, CDrawRenown, CDrawMorality, CTCCombat, CTCStockItem, CEventCreatureCharging and CLipSyncDataBankEntry::CData had no manifest line. Each new row is plain C++ on its shared header or on its landed sibling's model, under the Ego_r + FableWin spelling, and two add-only declaration opt-ins in CTCCombat.h / CTCStockItem.h are used only by the kit: 7 MATCH + 1 RELOCATION_MATCH, tests PASS, 8 expected tracker moves (untracked -> agree_pdb), 0 LNK2005.`
