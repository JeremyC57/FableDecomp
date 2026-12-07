# Landing BEH50 (2026-12-07): the GetDef definers, CastPhysicalShieldSpell `??_G`, the WillForcePushLongRange factory, the beh48 base-slot lines and CModeStandBase `??_G`

Landing order uWL, uSG, uFC, uDS, uSB (9 rows).

| record | rows | kind |
|---|---|---|
| this (uWL) | 0x008BC790 / 0x008BCA00 / 0x008BCBE0 on the shared headers with the uLS GetDef<T> form; 0x008BCA00 / 0x008BCBE0 from the pointer form to the PDB reference form (Ego_r + FableWin); the made-up same-TU GetDef stand-in line deleted; T3 nf306 retired | port |
| `..._beh50_uSG` | 0x008BDDC0 to `??_GCCreatureAction_CastPhysicalShieldSpell@@UAEPAXI@Z` (FableWin, one PDB), R48-3 copy-ctor form | port |
| `..._beh50_uFC` | 0x008B6450 to `?Create@CCombatSequence_WillForcePushLongRange@@SI...` (Ego_r + FableWin); its binder 0x008B0D10 on engine/CCombatSequenceBase.h (new `_STATREGISTERCLASS`); 1 replace; relabel | port |
| `..._beh50_uDS` | the eleven landing-beh48 base-slot lines: 0x006F5C10's prototype vftables now bind each slot to the override's own PDB spelling (plus SummonerFlameSlice FinishAction 0x008CAD10); 0x008C9FC0 from `Die` (0x008ED830's name) to `?FinishAction@CCreatureAction_NymphGetHitDie@@UAEXXZ` | port |
| `..._beh50_uSB` | 0x00863110 to `??_GCModeStandBase@@UAEPAXI@Z` (Ego_r, one PDB) | port |

## Rulings
1. **R50-1, accepted (R48-4 terms):** 0x006F5C10 keeps only its pre-existing vtgate2 BADs. There are 981 against HEAD's 996, none new. Its
   one NEQ (`_Rb_global<bool>::_M_decrement`) is the same as at HEAD.
2. **R50-2, accepted (R49-1 case):** uDS's new `FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_ISALWAYSPHYSICSPUSHABLE` reads DIFF
   on its own because it is the class's own new opt-in. The default and every existing macro are `=same`.
3. **R50-3, accepted:** CModeStandBase is abstract in retail (slot 1 is `_purecall`), so uSB emits its `??_G` through a concrete derived
   class's implicit copy ctor: the landed 0x008CC310 helper, verbatim. The row bytes match and no symbol is invented (R48-3's reasoning).
4. **R50-4, waived (R-WFB1-AMBIG + NF532-4):** uSB's post pk gate listed 7 gained pick-any copies at table addresses: `??_GCAnimFilterBase`
   ×3 and `CIntelligentPointer<CThing>` copy ctor ×4. Each is EQ_AMBIG with an equal-length EQ target, and all are symeq-identical to the
   copies the landed 0x008CC310 object already emits (`..._uSB/evidence/symeq_vs_008cc310.tsv`). uSB's witness ran alone and passed.

## Coordinator checks
Header bases are unchanged since the agent's worktree; all 11 header changes are add-only. land_check pre PASS x5; land 3 + 1 + 2 + 2 + 1,
0 held. pk OK on uWL / uSG / uFC / uDS (uDS's one debt line is ruling 1); uSB as ruling 4. Witness OK on all five.

Derived slot lines: 150. slotscreen skipped the CONFLICT lines (134 from 0x006F5C10's base model) and the `??_E` lines. The 11 kept are the
landing-beh48 base-slot lines, now spelled with each override's own name. They were applied (`DERIVED_TABLE_CHANGES_applied.tsv`) with no new
multi-target symbol, which closes that queue line.

Tracker: exactly the 6 expected moves before and after the derived lines, all to agree_pdb. agree_pdb is now 33,952.

## Open (`PRIORITY beh51`)
- 0x00525CD0, unblocked by landing def42 hb.
- BEH50's NAME_FIXES leads.
- The other 62 CreateSeq* / Create factories (uFC form).
- The 0x00859A20 FinishAction callers.
- The older queue lines.
- The scope-4 leads.
- The pool (57).
