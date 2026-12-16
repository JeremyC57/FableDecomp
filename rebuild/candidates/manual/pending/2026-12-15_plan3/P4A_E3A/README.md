# PLAN4 kit P4A_E3A: the E3 pilot moves 14 member selves onto their RTTI classes

Staged and gated; nothing is landed. PLAN4 wave 3, agent A: the E3 pilot (KIT_QUEUE threshold 40 %). The coordinator's option (b) folded
in the one vftable P4A_VFT2 closed (CPhysicsForceModelBase). Gate run 3 stopped it at step 6b, so it left the kit with a T3 line (below).

- Gated on origin tip 229dc7cce7 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_E3A_GATES_PASS` (run 4).
- Run 1 stopped at step 4 for three reasons: two bare `// Leaf:` lines (0x008D0FB0, 0x008D1130), and TCC_FAIL on the 0x00850410 test (the class is abstract).
- Run 2 stopped at step 5 on one gained NEQ. 0x00850410's object emitted `_List_base<pair<float, list<C3DVector>>>::clear` (56 B) against its home
  0x00850280 (111 B), under FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE. Without that define the copy is 111 B.
- Run 3 stopped at step 6b. 0x00850410's object emits the implicit `??1CPhysicsCollisionPointsObject@NCameraModes@@QAE@XZ`, which the landed
  0x00850330 defines NODUPLICATES (an LNK2005). 0x00850410 left the kit with a T3 line.
- Run 4 passed.

**Tracker moves: 14.** EXPECTED_MOVES.tsv equals the tracker at step 8; the numbers come from a tracker dry run (`logs/TRACKER_DRY.txt`).
No address gains a spelling.

| address | what | from | to |
|---|---|---|---|
| 0x006FEB50 | CReactionMatch_SecondaryAxisMRShifted::TransferBinaryOut | rtti_identified | agree_pdb |
| 0x006FEBC0 | CReactionMatch_SecondaryAxisCentredMRShifted::TransferBinaryOut | rtti_identified | agree_pdb |
| 0x006FEC30 | CReactionMatch_AsymmetricPyramid::TransferBinaryOut | rtti_identified | agree_pdb |
| 0x006FECA0 | CReactionMatch_MRPyramid::TransferBinaryOut | rtti_identified | agree_pdb |
| 0x006FF540 | CReactionMatch_AsymmetricPyramid::TransferBinaryIn | rtti_identified | agree_pdb |
| 0x006FF810 | CReactionMatch_MRPyramid::TransferBinaryIn | rtti_identified | agree_pdb |
| 0x00700180 | CReactionMatch_SecondaryAxisMRShifted::Match | rtti_identified | agree_pdb |
| 0x00700200 | CReactionMatch_SecondaryAxisCentredMRShifted::Match | rtti_identified | agree_pdb |
| 0x007002A0 | CReactionMatch_AsymmetricPyramid::Match (Option S thin row of 0x00700320) | rtti_identified | agree_pdb |
| 0x00700320 | CReactionMatch_MRPyramid::Match | rtti_identified | agree_pdb |
| 0x004DF48C | CObstacleNavigatorExternalInterface::GetConstantFPS | rtti_identified | agree_pdb |
| 0x004DF4A3 | CObstacleNavigatorExternalInterface::GetForwardNavigationWidthExtension | rtti_identified | agree_pdb |
| 0x008D0FB0 | CGameScriptThing::MsgIsHitBy | rtti_identified | agree_pdb |
| 0x008D1130 | CGameScriptThing::MsgIsHitByWithWeapon | rtti_identified | agree_pdb |

| tracker moves | count |
|---|---:|
| per kit (P4A_E3A) | 14 |
| of them pilot addresses | 12 |
| of them E3 binders outside the pilot (0x006FECA0, 0x006FF810) | 2 |

## E3 pilot result: 12 of 20 pilot addresses closed (60 %, threshold 40 %), plus 2 E3 binders outside the pilot
How the pilot was chosen: from the 141 untried E3 addresses (`$S/plan4w/inv/ADDR_INVENTORY.tsv`, family E3_rtti_emit_member, no T3 line,
no kit), only the addresses whose current self names a method that a PDB name set has on the RTTI class, and whose class has an engine
header (90 of 141). Among those, classes were taken in line-count order: CGameScriptThing 6, CGameScriptInterface 4, the CReactionMatch
classes 8, and CObstacleNavigatorExternalInterface 2 (its two `?M@C<addr>` rows had no method name, so they were left out).
CIEngine (4) and CEnvironment (3) were skipped. **So the 60 % measures the PDB-named, headered subset; it is not a projection for all 141.**

| kind | pilot addresses | built / passed | not built (T3_ADD) |
|---|---:|---:|---:|
| CReactionMatch_* virtuals (Match, TransferBinaryIn / Out), the class header's CLASS opt-in | 8 | 8 / 8 | 0 |
| CObstacleNavigatorExternalInterface getters (free stand-ins become the virtuals) | 2 | 2 / 2 | 0 |
| CGameScriptThing::MsgIsHitBy / MsgIsHitByWithWeapon (CGAMESCRIPTTHING_VIRTUALS) | 2 | 2 / 2 | 0 |
| CGameScriptInterface::GetPlayerCreatureCombatMultiplier | 1 | 1 / 1 (byte-EQ), dropped before the gate (tools: catalog block form) | 1 |
| CGameScriptThing MsgWho* x4, CGameScriptInterface CreateExperienceOrb / ClearThingBestEnemyTarget (CScriptThing by value / reference) | 6 | 0 | 6 (one family line) |
| CGameScriptInterface::StartMovieSequence (header add) | 1 | 0 | 1 |
| **total** | **20** | **13 / 13 built; 12 gated** | **8** |

- Closed in the pilot set: 12 addresses. 0x006FEC30 and 0x006FF540 would have kept a second spelling through the two MRPyramid binders
  (0x006FECA0 TransferBinaryOut, 0x006FF810 TransferBinaryIn), which call their base under the stand-in names. Those two binders are E3
  rows already on T3 (alias1, nf318, nf321). They were ported in the same way and pass, so the kit carries them: 14 E3 moves in all, 12 of them pilot addresses.
- Measured yield of the pilot: 12 / 20 = 60 % >= 40 % (13 / 20 = 65 % counting 0x00899C90, which is byte-EQ but held on the tools item). **E3 continues**, by the same route: the class header's virtuals, the body unchanged,
  row-local models of other classes kept as at HEAD.
- What fails: rows whose E3 member takes or returns a class that the row models with a stand-in (ScriptMethods for CScriptThing),
  and members that need a header add.

## VFT route: done for scope drops (coordinator, round 3)
- P4A_VFT1 closed 6 (pilot threshold 5). P4A_VFT2 screened the 19 remaining scope-drop rtti_conflict vftables:
  - 1 compiled and passed vtgate2 (CPhysicsForceModelBase);
  - 1 hung in cl (CEventHitBy);
  - 17 got static-screen verdicts (stand-in slot owners, a destructor slot) without a build.
- CPhysicsForceModelBase then failed the gate (below), so **nothing from VFT2 lands: the route record is 6, then 0.**
  - It was folded here, and gate run 3 stopped it at step 6b. The ported ctor's TU also emits the implicit
    `??1CPhysicsCollisionPointsObject@NCameraModes@@QAE@XZ`, comdat-identical, while the landed home 0x00850330 defines it NODUPLICATES
    (an LNK2005).
  - Retail 0x00850280, 0x00850330 and 0x00850410 are one TU, so the home's selection fix comes first. It has a T3 line.
- The other 18 need slot-owner ports, a destructor `??_G` emitted byte-EQ, or a header opt-in. They are parked on 5 T3 family lines.
- Also parked: the 11 anonymous-namespace vftables, where R3 fails on the hash, and the 7 that are not scope drops (class identity),
  one line each.
- With two kits closing 6 and then 0 against a threshold of 5, the VFT route is done for scope drops (coordinator, round 3, on the report above).

## Rows (14 owners, in place; no source renamed; no shared header changed)
| row | new self (Ego_r + FableWin name sets) | was | model | leaf (HEAD vs kit) |
|---|---|---|---|---|
| 0x006FEB50 | `?TransferBinaryOut@CReactionMatch_SecondaryAxisMRShifted@@UBEXAAVCDataOutputStream@@@Z` | `...Retail@@QBE...` row-local model | engine/CReactionMatch_SecondaryAxisMRShifted.h CLASS | EQ 101 B |
| 0x006FEBC0 | `?TransferBinaryOut@CReactionMatch_SecondaryAxisCentredMRShifted@@UBE...` | `...Retail` | ..._SecondaryAxisCentredMRShifted.h CLASS | EQ 101 B |
| 0x006FEC30 | `?TransferBinaryOut@CReactionMatch_AsymmetricPyramid@@UBE...` | `...Retail` | ..._AsymmetricPyramid.h CLASS | EQ 112 B |
| 0x006FECA0 | `?TransferBinaryOut@CReactionMatch_MRPyramid@@UBE...` | subclass `CReactionMatch_MRPyramid_TransferBinaryOut` | ..._MRPyramid.h CLASS | EQ 52 B, base call mapped |
| 0x006FF540 | `?TransferBinaryIn@CReactionMatch_AsymmetricPyramid@@UAEXAAVCMemoryDataInputStream@@@Z` | subclass `..._TransferBinaryIn` + row-local CReactionMatch | ..._AsymmetricPyramid.h CLASS | EQ 710 B |
| 0x006FF810 | `?TransferBinaryIn@CReactionMatch_MRPyramid@@UAE...` | subclass `..._TransferBinaryIn` | ..._MRPyramid.h CLASS | EQ 285 B, base call mapped |
| 0x00700180 | `?Match@CReactionMatch_SecondaryAxisMRShifted@@UAEMABVCOpinionSet@@@Z` | `...Retail` | CLASS | EQ 118 B |
| 0x00700200 | `?Match@CReactionMatch_SecondaryAxisCentredMRShifted@@UAE...` | `...Retail` | CLASS | EQ 153 B |
| 0x00700320 | `?Match@CReactionMatch_MRPyramid@@UAE...` | `...Retail` | CLASS, also defines 0x007002A0's body | EQ 122 B, base call mapped |
| 0x007002A0 | `?Match@CReactionMatch_AsymmetricPyramid@@UAE...` | `...Retail` | Option S thin row: includes 0x00700320's file | EQ 123 B |
| 0x004DF48C | `?GetConstantFPS@CObstacleNavigatorExternalInterface@@UBEJXZ` | extern "C" stand-in | engine/CObstacleNavigatorExternalInterface.h | EQ 6 B |
| 0x004DF4A3 | `?GetForwardNavigationWidthExtension@CObstacleNavigatorExternalInterface@@UBEMXZ` | extern "C" stand-in | same | EQ 7 B |
| 0x008D0FB0 | `?MsgIsHitBy@CGameScriptThing@@UBE_NABVCCharString@@@Z` | subclass `CGameScriptThingMethods` | engine/CGameScriptThing.h VIRTUALS | EQ 383 B |
| 0x008D1130 | `?MsgIsHitByWithWeapon@CGameScriptThing@@UBE_NABVCCharString@@0@Z` | subclass `CGameScriptThingMethods` | same | EQ 499 B |

Evidence and checks:
- **Identity:** each E3 address sits in its class's retail vftable (rtti-vtables-full.tsv: slot given in each row's Naming note), and
  the new spelling is in the Ego_r and FableWin name sets. The class headers already declared each virtual.
- **0x007002A0 / 0x00700320, one TU:** retail 0x00700320 keeps `this` in ecx across its call to 0x007002A0 without saving it. VC7.1 does
  that only when the callee's body is in the same TU: a port that only declares the base gave 128 B against 122 B. Retail places the two functions
  back to back. So 0x00700320's unit keeps the base body under `auto_inline(off)` (as HEAD did, under the stand-in name), and 0x007002A0
  becomes an Option S thin row that includes that file (OPTION_S.tsv). Before, each object had its own copy of the body under the stand-in.
- **Tests:** the CReactionMatch and CGameScriptThing tests are unchanged host-side tests (self-contained; they link alone).
  - The two getter tests were print-only. They now link the row object and check the returned value.
- **Includers:** none of the 14 row files is included anywhere, except 0x00700320's file by the new thin row 0x007002A0 (include_gate).
- **Pending overlap:** no pending kit names any of the rows.
- **Verbatim TU copies (R5):** the grep for "owner TU (from the landed row" finds no copy of any of the 14 owners.
- **for_B:** 0x01241D68, the float 2.5f that 0x004DF4A3 returns, keeps its landed stand-in spelling `?g_value_01241d68@@3MA`. It is likely the
  literal's `__real@40200000`, which is the datum lane's to settle.

## Tables
- reloc_bindings: 3 replaces, one for each callee spelling of a base call:
  - AsymmetricPyramid::Match at 0x007002A0 (witness 0x00700320);
  - AsymmetricPyramid::TransferBinaryOut at 0x006FEC30 (witness 0x006FECA0);
  - AsymmetricPyramid::TransferBinaryIn at 0x006FF540 (witness 0x006FF810).
- self_symbols: 14 replaced, through SELF_SYMBOLS.tsv and booking.
- Catalog, oracle and manifest: 0x008D0FB0 Module / name CGameScriptThingMethods -> CGameScriptThing, as 0x008D1130.

## Gates (`logs/land_check.log`, run 4)
- **1:** include_gate 16 paths, 1 includer line (the new thin row's include of 0x00700320), 0 not carried; 1e 0 gained warnings.
- **3c:** self_symbols symbols at 2+ addresses 1,026 -> 1,026; 14 respelt selves, 0 descriptive lines left on an old spelling.
- **3d:** 13 symbols lose their last address; each has 0 landed definers or references, so 0 are uncleared. 3b: 0 residual binders.
  Multi-target 44 -> 44.
- **4:** 14 / 14 RELOCATION_MATCH with PASS (strict headers and strict leaf; HDR_AS_HEAD for the 12 rows that keep HEAD's other local
  models).
- **5:** pk_all EQ 3, NOADDR 41, **NEQ 0**. Debt copies changed 0. The 4 NEQ copies the owners' HEAD objects already carry are the MsgIsHitBy rows'
  row-local `CTCEntityEventsNative::GetEvent` bodies, unchanged. No-home copies: 0 stopping, 2 listed, both unreached (`logs/NOHOME_gained.txt`): `?Clamp@@YAABMABM00@Z`
  in 0x00700320's unit, through the thin row, and the inline `?GetConstantFPS@CMainGameComponent@@SIJXZ`.
- **6:** vtgate2: no row object defines a `??_7`.
- **6b:** strong-definition 0 clashes, 0 HEAD debt. The definer census (N4_TOOLS3b) finds 0 landed objects outside the kit defining any of
  the 14 new selves. **OUTSIDE: 0 pre-existing outside copies.**
- **7d:** LEAFEQ PASS 14 / 14.
- **7b owner link:** kit LNK2005 / LNK1169 0, against **HEAD 2 lines (1 LNK2005 + LNK1169)**: HEAD's 0x007002A0 and 0x00700320 objects both
  defined `?Match@CReactionMatch_AsymmetricPyramidRetail@@QAEMABVCOpinionSet@@@Z` strongly. The Option S thin row removes that. Gained 0.
- **8:** moves 14 == expected 14; 0 addresses gain a spelling. 8b: 11 T3 lines.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0; listed 2; 3d uncleared 0.
- Multi-target and step 3c: unchanged (44, 1,026). LNK2005: 0 gained, and 1 removed (kept apart from LNK1169, which goes with it).

## T3
**Added (T3_ADD.tsv, 11 lines; sources `p4a_vft2`, `p4a_e3a`):**
- p4a_vft2, 5 slot-owner and opt-in families of the scope drops:
  - NThingShot ShotDefinition x7;
  - CMode* x3;
  - CTCScriptedControl actions x3;
  - the other 4: CAEnvironmentInteraction, CMessageOnMorphChanged, CUIStateDef, CMeshData;
  - CEventHitBy (cl hang on the CEventHitBase opt-in).
  - Each line names its blocking stand-in slot owners.
- p4a_vft2: the 11 anonymous-namespace vftables (R3 fails on the hash), and the 7 non-scope-drop vftables (class identity).
- p4a_vft2: CPhysicsForceModelBase, which closed in the pre-screen. It is held on the one-TU selection fix of 0x00850330, with its measured
  evidence and the lane source.
- p4a_e3a: the CScriptThing family (6 rows), StartMovieSequence (header add), and 0x00899C90 (ported and byte-EQ, held for the
  c32book catalog-block tools fix).

**For the coordinator (strikes, not T3_ADD):** the T3 lines of 0x006FECA0 and 0x006FF810 close with this kit: alias1 (both), nf318
(both), nf321 (both).

## Landing block
Queue subject: `land: E3 pilot, 14 member selves move onto their RTTI classes (CReactionMatch virtuals, CObstacleNavigatorExternalInterface getters, CGameScriptThing hit messages) (PLAN4 kit P4A_E3A)`

Body:
> The CReactionMatch Match / TransferBinaryIn / TransferBinaryOut bodies (0x006FEB50, 0x006FEBC0, 0x006FEC30, 0x006FECA0, 0x006FF540,
> 0x006FF810, 0x00700180, 0x00700200, 0x007002A0, 0x00700320), CObstacleNavigatorExternalInterface::GetConstantFPS /
> GetForwardNavigationWidthExtension (0x004DF48C, 0x004DF4A3) and CGameScriptThing::MsgIsHitBy / MsgIsHitByWithWeapon (0x008D0FB0,
> 0x008D1130) take the virtual member names their retail vftable slots and both PDBs give, on the class headers, with byte-identical bodies.
> 0x007002A0 becomes an Option S thin row of 0x00700320's unit, which removes HEAD's duplicate strong definition (LNK2005) of that body.
> The E3 pilot closes 12 of its 20 addresses (60 %, threshold 40 %), so E3 continues. The VFT route is done for scope drops (P4A_VFT2: 0 of 19 land). Tracker: 14 moves to agree_pdb.
