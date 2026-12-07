# runs/cp (DEF40 scope 1): NInventory::CTCInventoryBase::Copy 0x005BFB96 -- READY (one stand-in callee kept: ruling R40-1)

| row | old self | new self | grade |
|---|---|---|---|
| 0x005BFB96 (250) | `?Copy@CTCInventoryBase@NInventory@@UAEXPBV12@@Z` (made up: pointer parameter) | `?Copy@CTCInventoryBase@NInventory@@UAEXABVCTCBase@@@Z` (Ego_r + FableWin) | strict headers + strict leaf RM PASS (HEAD strict HEADER_POLICY: SHARED_HEADER_AVAILABLE CDefPointer / CItem / CTCBase) |

- Port onto engine/NInventory_CTCInventoryBase.h's complete-method model (`_ORIGINAL_COMPLETE_METHODS_PASS22`, the landed OnSerialise
  0x005BFD5E form) with SerialisedItems / SerialisedSelectedItems (`_SERIALISED_PASS27`, CCountedPointer operator= declared only:
  FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY), PDef (`_PDEF`, the inline CDefPointer operator= = retail's release / zero / reload / add-ref),
  ConfiscatedItems (`_CONFISCATED`) and the two display lists typed (new `_MENUDISPLAYLISTS`, below). vector<long>::operator= and ~vector<CItem>
  are explicit-specialization declarations (0x00454886 / 0x005C1E30, each the target's self or table spelling). The loop tests ItemType (+0)
  > 0, the retail `cmp [ebx],0 ; jle`.
- **Kept stand-in (R40-1):** `ConfiscatedItems = other.ConfiscatedItems` goes through a row-local `struct CItemVector { operator=; }`
  (reinterpret_cast, the gn 0x005BFA44 device), so the call keeps binding `??4CItemVector@@QAEAAU0@ABU0@@Z`, the current self of the
  row-local 0x005C1F42 (table witness 0x006255B0). The STLport `vector<NInventory::CItem>::operator=` spelling would give 0x005C1F42 a second
  spelling until that row (and 0x006255B0's call) is ported: NAME_FIXES. Strict headers pass (CItemVector has no shared header).
- **Header (HEADERS/engine/NInventory_CTCInventoryBase.h + NInventory_CTCInventoryBase.h.diff, add-only):** a new
  `#ifdef FABLE_RETAIL_CTCINVENTORYBASE_MENUDISPLAYLISTS` inside the `_CONFISCATED` member block types MenuDisplayListItem / MenuDisplayListCategory
  as their Ego_r.pdb vector<long> (12 bytes each, same offsets); the `#else` keeps the old line. The header is not in BRIEF_BEH48's set (the BEH
  lane's set is the action / sequence / CAIState / CThing / CWorld headers) and DEF38 mg edited it; no landed file defines the macro. hdrcheck2:
  evidence/HDRCHECK2.txt; preprocess compare of all 557 landed transitive includers (rows + tests): same x557 (evidence/PPINCLUDERS_all.txt).
  The overlay base equals the repo's header.
- Test: unchanged standalone mirror.
- **TABLE_CHANGES.tsv:** 3 deletes, the old model's made-up spellings that only this row emitted (`?GetAllNonEmptyInventoryItems@...QBEXAAUCItemVector@@_N@Z`,
  `??4CSerialisedItemsPointer@@...`, `??4CSerialisedSelectedItemsPointer@@...`; 0x005C00A0 names those types only as typedefs of the CCountedPointer
  spellings). No add: every new callee pair is in the table (0x005BFA44 witness 0x005BFD5E, 0x005C07E4 / 0x005C0800 their selves,
  0x00454886 witness 0x00AFE660, 0x005C1E30 witness 0x005C2739, 0x005BF4A3 / 0x006868D0 their selves).
- Gates: evidence/GATES.txt (relsym, pk_all vs HEAD), PPCHECK.txt, land_check_pre.txt / _rest.txt.
- **EXPECTED_MOVES (trkrun):** 0x005BFB96 split_unknown -> split_fixable (its callers 0x00583A6D / 0x005F3DC6 bind made-up spellings,
  NAME_FIXES); 0x005C07E4 / 0x005C0800 split_fixable -> agree_pdb. With runs/ci: 0x005BFA44 split_fixable -> agree_pdb.
