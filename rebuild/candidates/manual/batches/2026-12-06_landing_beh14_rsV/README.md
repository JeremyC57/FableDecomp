# Landing BEH14 (2026-12-06): three CThing vftable-slot ports (rsV) and OnLevelUnload with its binder (rsL)

| record | rows | kind |
|---|---|---|
| this (rsV) | 0x004CD1A0 `?SerialiseGameState@CThing@@UAE_NAAVCPersistContext@@@Z`, 0x004C7470 `?ValidateThing@CThing@@UBE_NAAVCCharString@@@Z`, 0x004C7540 `?DrawPreparePrimitivesForRendering@CThing@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z` (CThing slots 3 / 18 / 36) | ports onto existing opt-ins (no header change) |
| `..._beh14_rsL` | 0x004C77D0 `?OnLevelUnload@CThing@@UAEXXZ` (slot 43) + binder 0x00833BA0 (table replace) | port + rename |

Coordinator checks: land_check pre PASS x2 at HEAD d8bf7d44df; land 5, 0 held; tracker over the round exactly the 4 expected moves
(agree_unverified -> agree_pdb; agree_pdb 33,451); pk 0 NEQ (gained inline-helper copies are NOADDR notes, R524-1); rename stage OK on the
binder; witness OK. The staged rsC headers (CThing.h `_ORIGINAL_SAVE`, CClass.h `_CTOR`) were not landed: they go with rsC.

## Rulings on RULINGS_NEEDED.tsv
1. **vtgate2 RETAIL_LONGER on `??_7CThing`: a false positive.** The dword after slot 45 (0x01239B74) is the string "END\0" (seven data
   references; "DefinitionSubType" follows), so retail CThing has 46 slots, as the model does. vtgate2 should stop a retail vftable at the
   first dword that is not a code address in .text (next BEH agent).
2. **rsL's binder 0x00833BA0 is a rename (R522-7).** Its local CThing model already has a vptr; adding `virtual` to the callee's declaration
   changes no layout, member or slot, and the HEAD and new objects are identical under the RENAME_MAP (no `??_7` emitted). R522-7 bars a
   new vptr, member or layout change; this is none of them.
- NoThings (0x013B8A20 `?NoThings@CThing@@2JA`, Ego_d, verified by its two references and neighbours) lands with rsC.
