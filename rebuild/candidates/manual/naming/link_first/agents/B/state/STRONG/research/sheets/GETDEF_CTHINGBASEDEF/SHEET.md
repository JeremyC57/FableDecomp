# GETDEF_CTHINGBASEDEF: strong copies of CDefinitionManager::GetDef<CThingBaseDef>(long)

## Names
- 0042af3c ??$GetDef@VCThingBaseDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z. Landed; name settled (FableWin.pdb). No name changes in this group except two callees (rows.tsv).

## Must the home turn pick-any?
- No. It is pick-any already: the row takes the address of the `inline` specialization that engine/CDefinitionManager.h gives under FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY (98 bytes, y off + s on). The home row is not edited. Only the nine callers are wrong: each writes `template <>` without `inline`, so nine strong symbols clash with one another.

## Rows to edit (8; opt-ins: rows.tsv; drafts NOT compiled: drafts/<address>.cpp)
What each draft emits for GetDef is one pick-any copy from the shared header. The second copies named here are strong today too and go in the same edit.
- 005b43a2: start from sheet CLOTHINGSUITPART_FIND's draft (already merged in). Also GetSubDef<CHeroSuitDef>, <CAppearanceModifierDef>.
- 005b4eba: function text unchanged; five local specializations out. Also GetSubDef of CHeroSuitDef, CAppearanceModifierDef, CInventoryItemDef, CStockItemDef.
- 005b5be6: full port on the define list of landed 005b4795, plus one new declaration opt-in (drafts/header.txt). The defs release through CDefPointer destructors instead of by hand.
- 00659164: def models out, CTCVillage / CThing / CWorld stay local (engine/CTCVillage.h has PDB offsets). Also GetSubDef<CVillagePeopleDef>.
- 007744a0: full port on engine/CTCShop.h. Also GetSubDef<CShopDef>.
- 00811470, 008115a0: twins; def models out. Also GetSubDef<CCreatureDef>.
- 008ed1f0: full port on engine/CTCContainer.h; only GetDef was strong.
- 0071da70 is NOT edited here. Kit B_SH_TATTOO keeps a strong copy "because eight other rows do"; that reason ends with this kit. Its text must hold FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY and FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY (REREAD is there already) and no local GetDef, FindDef, ReleaseDef: that is SR9's recipe as written. Either kit may land first; the pick-any form links with the strong copies only once all are gone.

## If a leaf moves
- Release shape (`dec [ecx+4]` against load / dec / store): swap FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE for the pair RELEASE_SELFDELETING_POINTEE + CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES, or drop both (the default). Landed neighbours: 005b48a2 uses the first, 00772610 the pair, 008ec870 the default.
- 008ed1f0: keep the row's CDefHolder / GetItemDef pair on top of the shared CDefPointer (`out.Object` is public).
- 007744a0: if operator[] 00778280 is expanded or emitted, do not define FABLE_RETAIL_STLP_MAP. If the header port fails, keep the local CTCShop and take only the def headers.
- Size TUs: the header block ends with optimize("", on); the drafts put `#pragma optimize("s", on)` again after the includes, as landed 005b48a2.

## Settled: do not decide again
- Making the local stand-in bodies `inline` is no fix: the copy would differ from the home.
- The GetSubDef homes 005935c4, 0057ff92, 005130a0, 005bade1, 0059350c stay strong here; landed rows already carry pick-any copies beside them. comdat_cmp must show the eight rows' copies IDENTICAL (compare.tsv).

## Other sheets
- CLOTHINGSUITPART_FIND edits 005b43a2 (merge, above). CLOTHING_SETTHING names 005b5be6, PLACEMENT_2 and TREE_ITER_NE name 005b4eba: no edit there. tattoo edits 0071da70.
- Claims: 005b43a2 is claimed by B; the other seven are not. None is in A_INFLIGHT.

## Read or inferred
- Read: home, header block, nine sources, landed neighbours. Include lists of all drafts traced by script (no missing header, no #error, no class defined twice).
- Inferred: that the leaves stay equal.

STATUS: READY TO TRY (compile the 8 drafts, then comdat_cmp)

Note 2026-12-22 (main): 00659164 changes in B_DELDTOR_4 (IS_THING_ALIVE). Start from that version, after it has landed.
