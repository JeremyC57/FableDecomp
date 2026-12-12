# C32X run lb1: unit FAM:lowerbound-tcinterface part 1, with LNK:0064bfba folded in (lands before runs/lb2)

Five landed rows change in place. Each TU emitted `CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound` (non-const 0x0040F020 and/or
const 0x004365B0) as a strong copy (COMDAT selection 1). The retail owners and every Codex row that uses these functions emit them as
pick-any (selection 2), so a link of these TUs gives LNK2005.

| row | head | change |
|---|---|---|
| 0x00577AC0 CTCInventoryExperience::OpenInventoryInternalPC | strong `template<>` non-const, 60 B | removed; `#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER` (engine/CVectorMap.h's pick-any /O2 body) |
| 0x005A6769 CTCInventoryTrade::ConstructNormalShopListPC | strong non-const + const, 60 B | removed; both header opt-ins (`..._LOWERBOUND_SPEED_OWNER`, `..._CONST_LOWERBOUND_SPEED_OWNER_PASS27`) |
| 0x005AECC0 CTCInventoryTrade::SellItem | strong non-const + const, 60 B | same as 0x005A6769 |
| 0x0064BFBA NPlayerGui::CDrawHighlightingTargetingCursor::Draw | strong non-const + const, 60 B (LNK:0064bfba) | same as 0x005A6769 |
| 0x0089F300 CGameScriptInterface::CreateCreatureNearby | strong const, **55 B** (wrong body) | local definition made `inline __declspec(noinline)` with the header's default const body (signed `count / 2`): 60 B, EQ to retail |

The header opt-ins are the shared-header spelling of the owner bodies: `template<> inline __declspec(noinline)` under
`#pragma optimize("ty", on)`. All copies are now selection 2, 60 bytes, sha1 7fc0626bb2fd (the owners' bytes).

## Gates
- Grades (RESULTS.tsv): 0x00577AC0, 0x005A6769, 0x005AECC0 and 0x0064BFBA are RELOCATION_MATCH in strict and plain, at head and new.
  0x0089F300 is plain RELOCATION_MATCH; strict stays HEADER_POLICY as at HEAD (pre-existing SHARED_HEADER_AVAILABLE). All five landed
  tests pass unchanged.
- Purity: genuine (GATES.tsv). Banned-token scan of runs/lb1: clean. strong_extra (GATES_head.tsv vs GATES.tsv): the LowerBound
  symbols are gone from 00577ac0, 005a6769, 005aecc0 and 0064bfba; the rest is pre-existing and passed to AUDIT:lnk2005-owners
  (GetOriginalExperience in 00577ac0, GetMenuBranchFromDefIndex and a `??$__distance` in 005aecc0, GFAnchorToTopRight and
  GetSubDef<CDoorDef> in 0064bfba). The gates field is capped at 300 characters, so the last two only show at new; their head objects
  carry the same selection-1 copies (same size and sha1).
- pk (landing form, evidence/PKLAND_*):
  - 0x00577AC0, 0x005A6769, 0x005AECC0, 0x0064BFBA: identical to head. The NEQ lines in them (0x004118C0 `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z`,
    0x0041C88F `??_GCActionParam@NUISystem@@UAEPAXI@Z`, 0x0047CEBD `??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z`) are pre-existing and unchanged.
  - 0x0089F300: one line moves NEQ -> EQ (const LowerBound 0x004365B0). The two EQ_AMBIG lines (`??_GCBaseClass@@UAEPAXI@Z` at
    0x004371F0 / 0x0099A470) are identical at head.
  - Gained-copy holds: 0 on every row (evidence/GAINED.txt).
- Link (evidence/LINK_lb1.txt): the five row objects + both owners + the nine Codex rows that use LowerBound
  (00701010 008e28f0 00957c30 00961ca0 0096ac20 009216e0 00621f70 007a76f0 007e0f20). Head: 2 duplicates (both LowerBound symbols).
  New: 0 duplicates; every LowerBound copy is selection 2, 60 B, sha1 7fc0626bb2fd.
- Census (evidence/CENSUS_lowerbound.txt): by object, not by text. Every landed file whose source defines a LowerBound body naming
  ETCInterfaceType was compiled with its flags and both symbols read. 33 files emit a strong copy: the five here, and 28 that use a local
  explicit specialization (`template <> class CVectorMap<ETCInterfaceType, CTCBase*, ...>`, the 0x0074EE90 idiom) whose LowerBound is
  defined out of class without `inline`. The header opt-ins do not reach those TUs, so they are part 2 (runs/lb2). Neither text index
  returned all of them: 23 are typedef-qualified (`CInterfaceMap::LowerBound`, now indexed by fx/strongidx2.py) and 5 more (three plain
  `template<>` spellings with the default-argument form `CVectorMap<ETCInterfaceType,CTCBase*>`, and typedef + `template<>`) were found only
  by compiling. The files that switch on the header's own specializations were compiled too (all pick-any, 60 B). So the sizes of the
  other families (GetSubDef, Compare, GetEffectFromString, GetTCDriver) are index lower bounds until both indexes are fixed and re-run.
  Three more TUs already emit pick-any copies with non-retail bodies (0x0064A060 const 64 B, 0x004B0B90 const 55 B, 0x005E4860
  non-const 55 B). They are not LNK2005 and are queued as PICKANY:lowerbound-wrongbody (a lower bound: generic-template
  instantiations were not all compiled).
- Tracker: no increment. The standard sim (evidence/TRACKER_SIM.tsv) shows 004bffc0 agree_pdb -> split_pdb_multi. The same sim on the
  head sources shows the same move (evidence/TRACKER_SIM_head.tsv), so it is pre-existing, not caused by this run. It comes from a
  table line that gates derives from 0x0064BFBA: the row's inline ClearHighlighted model calls
  `?ClearMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z` -> 004bffc0, the line z2 deleted. This run adds no table lines.
  The sim without derived adds shows 0 moves (evidence/TRACKER_SIM_noadds.tsv). Queued as RESPELL:0064bfba-clearhighlighted.
- T3_PORT_QUEUE (case-insensitive): no line for any of the five rows or the owners. The only hit, nf321 (0x00904EE0), mentions
  0x004365B0 as a callee.

SELF_SYMBOLS / relabel / TABLE / CATALOG / DESCRIPTIVE / EXPECTED_MOVES / DEBT: header only.

Landing order: lb1, then runs/lb2, then the six Codex rows LowerBound alone held (00701010 008e28f0 00957c30 00961ca0 0096ac20 009216e0).
