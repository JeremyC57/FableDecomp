# P4A_C7H: C7 header-claim rows (ruling C7-H1) with C7B folded in

PLAN4 agent A, round 11. Six C7 PDB-hint selves take their two-source PDB spellings: four from round 9's probes (0x007EDB80, 0x007DFF90,
0x009E4AE0, 0x009F16F0) and two of C7-H1's header rows (0x00B4A670, 0x00BAA6A0). The seven binders / owners that call them follow.
Five table lines are replaced and one deleted. Two shared headers get one guarded, add-only, declaration-only opt-in each.

## Rows (selves) and evidence
Every self is an R11 tier-B placement (one PDB's object order) with an independent caller match (CALLMATCH: an agree_pdb caller's proc
in the other PDB calls the hint at the same call position). The spelling is in both name sets (Ego_r.pdb, FableWin.pdb).

| self | old self | new self (PDB) | placement check | binders / owners |
|---|---|---|---|---|
| 0x007EDB80 | `?IsWallMountTargeted@CTCCarriedActionUseFish@@QAE_NPAVCThing@@@Z` | `?IsWallMountTargeted@CTCCarriedActionUseFish@@IBE_NABVCThing@@@Z` (protected const, `const CThing&`) | CALLMATCH 0x007EDBE0 OnActionUse pos 0/2 | 0x007EDBE0 (protected decl), 0x007EDCD0 (protected decl; passes `(const CThing&)*user`) |
| 0x007DFF90 | `?StartTeleporting@CTCTeleporter@@QAEXPAVCThing@@@Z` | `?StartTeleporting@CTCTeleporter@@AAEXAAVCThingPlayerCreature@@@Z` (private, reference) | CALLMATCH 0x007DF6A0 DoEffect pos 4/5 | 0x007DF6A0 (friend line, below), 0x007E00D0 (private decl, same class) |
| 0x009E4AE0 | `?DriveExists@CDriveManager@@QAEJG@Z` | `?DriveExists@CDriveManager@@QAE?AW4EDriveReturn@@G@Z` (enum return; `G`, see R6b below) | CALLMATCH 0x009E4DA0 pos 1/2 | 0x009E4DA0 already binds this spelling (table line unchanged) |
| 0x009F16F0 | `?AddPackage@CGameEventPackageSet_Methods@@QAEXPBVCGameEventPackage@@@Z` (stand-in class) | `?AddPackage@CGameEventPackageSet@@QAEXPBVCGameEventPackage@@@Z` | CALLMATCH 0x004AEAA0 pos 1/3 | 0x004AEAA0 (const pointer) |
| 0x00B4A670 | `?CEnginePrimitiveRenderer2D_AddPrimitive@@YIXPAVCEnginePrimitiveRenderer2D@@HPAVCEngineInternalPrimitiveBase@@@Z` (free __fastcall stand-in) | `?AddPrimitive@CEnginePrimitiveRenderer2D@@QAEXAAVCEngineInternalPrimitiveBase@@@Z` (member, reference) | CALLMATCH 0x00B324A0 SetPersistentPrimitive pos 1/2 | 0x00B324A0 (`AddPrimitive(*created)`) |
| 0x00BAA6A0 | `?BuildBuffers@CEnginePrimitiveManagerRepeatedZSpritesMethods@@QAEXXZ` (stand-in class) | `?BuildBuffers@CEnginePrimitiveManagerRepeatedZSprites@@AAEXXZ` (private) | CALLMATCH 0x00BABB50 (the ctor) pos 7/11 | 0x00BABB50 (its local model's BuildBuffers made private) |

- **Friend line (PDB access proof, the P4A_C7A / P4A_F1B precedent):** `CTCTeleporter::StartTeleporting` is private in both PDBs (`AAE`), and retail
  `CTCWallMountEffects::DoEffect` 0x007DF6A0 (another class) calls it. So 0x007DF6A0's local CTCTeleporter model declares `friend class CTCWallMountEffects;`.
  Every other private / protected callee here is called from its own class.
- **0x009E4AE0 (R6b):** the row's catalog flags `/O2 /Oy /W3 /GS` carry no `/Zc:wchar_t`, so the `wchar_t` parameter builds as
  `unsigned short` (`G`, the PDB's `_W`). The tracker moves it split_unknown -> agree_unverified (measured, step 8). The wchar re-mangling
  stays with R6b's closing route. The binder 0x009E4DA0 already binds this exact `G` spelling.
- **0x00B4A670:** the self and its binder keep their existing row-local models (each gains the one declaration). engine/CEnginePrimitiveRenderer2D.h
  (claimed under C7-H1) is **not touched** and is released.
- **0x00BAA6A0:** the self leaves the generated ("do not edit") default class. It moves onto the header's hand-written typed retail branch
  (`FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_TYPED_PASS26` + `FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS`, the branch of the landed
  0x00BAA870 / 0x00BAC0F0), where VertexBuffer +0x38 and IndexBuffer +0x6c are the shared buffer classes. The generated block is not edited.
- `// Flags: /GS` added to 0x004AEAA0 (the catalog's flags; the source had no Flags line). `// Leaf:` lines completed on 0x007EDCD0,
  0x00B324A0 and 0x00BAA6A0.

## Shared headers (guarded add-only opt-ins, declaration only)
- `engine/CGameEventPackageSet.h` (6 includers): `FABLE_RETAIL_CGAMEEVENTPACKAGESET_ADDPACKAGE` declares
  `void AddPackage(const CGameEventPackage*);` (0x009F16F0) and opens the existing accessors' class branch. The row defines it.
- `engine/CEnginePrimitiveManagerRepeatedZSprites.h`: `FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_BUILDBUFFERS`, inside the typed
  PASS26 branch, declares the private `void BuildBuffers();` (0x00BAA6A0) next to the private RenderFromSortList.
- Step 4b: 2125 includers via 22 headers, 2 differ, both kit rows only. Every other includer is object-identical.
- C7-H1 headers released untouched: CEnginePrimitiveRenderer2D.h (above), CAIStateGroup_ApprenticeHero.h and CThingDeadCreature.h (rows dropped, T3).

## Table changes (reloc_bindings.tsv)
- replace `?IsWallMountTargeted@CTCCarriedActionUseFish@@QBE_NABVCThing@@@Z` -> `...@@IBE_NABVCThing@@@Z` (0x007EDB80, witness 0x007EDBE0).
- delete `?IsWallMountTargeted@CTCCarriedActionUseFish@@QAE_NPAVCThingCreatureBase@@@Z` (0x007EDB80, witness 0x007EDCD0: it now calls the line above).
- replace `?StartTeleporting@CTCTeleporter@@QAEXPAVCThingPlayerCreature@@@Z` -> `...@@AAEXAAVCThingPlayerCreature@@@Z` (0x007DFF90, witness 0x007DF6A0;
  0x007E00D0 calls the same).
- replace `?AddPackage@CGameEventPackageSet@@QAEXPAVCGameEventPackage@@@Z` -> `...@@QAEXPBVCGameEventPackage@@@Z` (0x009F16F0, witness 0x004AEAA0).
- replace `?AddPrimitive@CEnginePrimitiveRenderer2D@@QAEXPAVCEngineInternalPrimitiveBase@@@Z` -> `...@@QAEXAAVCEngineInternalPrimitiveBase@@@Z`
  (0x00B4A670, witness 0x00B324A0).
- replace `?BuildBuffers@CEnginePrimitiveManagerRepeatedZSprites@@QAEXXZ` -> `...@@AAEXXZ` (0x00BAA6A0, witness 0x00BABB50).

## Gates (run 4 at 7e167ba37f: KIT_P4A_C7H_GATES_PASS)
- Run 1 stopped at step 2 (0x004AEAA0's source had no `// Flags:` line for the catalog's `/GS`: added). Run 2 stopped at 3b (6 residual
  text hits: RESIDUAL_OK, each proven a comment or a standalone test). Run 3 passed every step to 8 (EXPECTED_MOVES then filled from its
  step-8 tracker output). Run 4 on the moved tip (F1B landed: only table lines of other rows changed): PASS.
- Step 1: include_gate clean (13 changed paths, 0 includer lines). Step 1e: 0 gained header-policy warnings; 2 notes (one declaration
  added to the pre-existing local models of CTCTeleporter in 0x007DF6A0 and of CEnginePrimitiveRenderer2D in 0x00B4A670).
- Step 3: 5 replace + 1 delete, 0 misses; multi-target 44 -> 44, none new; self_symbols 1 added (0x00B4A670 had no line), 5 replaced;
  step 3c 1021 -> 1021, none widened. Step 3d: 11 symbols leave the tables; 0 landed objects outside the kit define or reference any.
  Step 3b: 6 residual text hits, each in RESIDUAL_OK.
- Step 4: regrade 13 / 13 strict (headers + leaf); HDR_AS_HEAD lists every row. Step 4b: 2125 includers via 22 headers, 2 differ, kit rows only.
- Step 5: pk_all EQ 13, NEQ 0 (4 owner NEQ copies are unchanged HEAD debt). 1 no-home copy listed, unbooked and unreached: 0x007EDB80's
  inline `?FindEntry@CThing@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@J@Z` (the row-local pick-any helper made const with the
  const `IsWallMountTargeted`). Bookings 0.
- Step 6: vtgate2 1 object with a vftable (0x00BABB50), verdict unchanged from HEAD (lane diff of HEAD v new vtgate2 output: identical). VT_ACCEPT empty.
- Step 6b: new-self definers (N4_TOOLS3) 0 of 6; strong-definition pre-check 0 clashes, 4 HEAD debt.
- Step 7d: LEAFEQ PASS for all 13 (self and callee maps). Step 7b: owner link LNK2005 / LNK1169 lines 0 v HEAD 0, gained 0.
- Step 8: moves 6, expected 6; 0 addresses gain a spelling outside EXPECTED_MOVES.
- N1_TOOLS3 lines: NEQ 0, bookings 0, listed copies 1.

## Tracker moves (EXPECTED_MOVES = tracker step 8, measured)
6 moves: 0x007DFF90, 0x007EDB80, 0x009F16F0, 0x00B4A670, 0x00BAA6A0 split_unknown -> agree_pdb; 0x009E4AE0 split_unknown -> agree_unverified.
Per kind: C7B fold-in selves 3 passed (0x007EDB80, 0x007DFF90, 0x009E4AE0); C7-H1 header rows 3 passed (0x009F16F0, 0x00B4A670, 0x00BAA6A0),
4 not built (T3: 0x00929F70 / 0x0092A0C0 / 0x0092A220, 0x00669230), 0 failed; deferred headers 4 (T3 only).

## T3 lines
Fixed: none (no T3 line names a row self; every row address was grepped. nf297's 0x009F1650 line and nf306 / nf297 / nf315's 0x007EDBE0 /
0x004AEAA0 / 0x00BABB50 mentions concern other callees and stay). Added (T3_ADD.tsv, 8):
- C7-H1 deferred headers: 0x00993F60 (CDataOutputStream.h, identity first), 0x007F77C0 (CTCActivationReceptorBase.h, vftable unit; ruling
  F1-H1 lets it ride with 0x0077B0D0 if that row passes), 0x00A77540 (CNavQuadTree.h), 0x00BF67F0 (CLandscapeBackgroundTreeNode.h, model port).
- C7-H1 header rows dropped (costed in round 9, not built): 0x00929F70 / 0x0092A0C0 / 0x0092A220 (one unit with 0x00929FC0: a member
  IsDummyTypeLegal makes two strong definers), 0x00669230 (port onto engine/CThingDeadCreature.h KILLER_PASS26 first).

## Landing
- **Queue subject:** `land: P4A_C7H six C7 PDB-hint selves take their two-source spellings with their binders, two guarded header opt-ins (6 moves)`
- **Body:** `Four C7B selves (0x007EDB80, 0x007DFF90, 0x009E4AE0, 0x009F16F0) and two C7-H1 header rows (0x00B4A670, 0x00BAA6A0) respell to their Ego_r + FableWin names (R11 tier B + CALLMATCH); seven binders follow, five table lines are replaced and one deleted, one friend line rests on PDB access, CGameEventPackageSet.h and CEnginePrimitiveManagerRepeatedZSprites.h get one guarded declaration each, and the four deferred headers plus four unbuilt header rows go to T3. Gated at 7e167ba37f, 6 tracker moves.`
