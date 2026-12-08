# 0x005FE840 CTCInventoryMap::ConstructRegionExitMarkers -- MATCHED (RELOCATION_MATCH, B12A run 14, 10 grades)

## What made it match (symptom -> source form)
- find split (hand851's blocker: 4 expanded / called mixes) -> FableWin.pdb re-author on the 0x0082AFA0 sibling forms: FableWin locals
  and S_BLOCK32 nesting (if-nesting, no continue), IS_THING_ALIVE, PeekTC / PeekTCDriver success asserts as plain calls, and the TU's
  `#define for if (0) {} else for` (without it 2696v2379). b1: 2427v2379, calls identical to retail, slot / register residue only.
- relative_pos reloaded after AddChild, pthing / this register swap in loop 3 (60 hunks) -> the same-TU bodies of
  IsThingAsPosBeingDrawn 0x005FABA0 and GetRelativePosOnMiniMap 0x005FBAA0 (landed texts, as 0x00603000 carries them): the out-param
  does not escape. b3: 2395v2379, 23 hunks.
- DefNameLength select (`xor eax,eax` arm, 0x005FEC97 / 0x005FF008) -> FableWin's if / else text of CCharString::GetLength
  (FableWin 0x0186D390) as nested opt-in FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE in fable_string.h. b4: RELOCATION_MATCH.
  (Overlaying fable_string.h needs an unchanged copy of fable_definition_table.h in hdr/ too: that top-level header includes
  "fable_string.h" from its own directory, which MSVC searches before the INCLUDE path.)
- Pick-any: NF352 CComponent Reset / ReleaseData size bodies + CUIState map owners PASS28 set (as 0x00533D30): every leaf-reached
  copy EQ; NEQ left = ~CCountedPointer<CComponent> 0x00429C53 and vector<CUIMiniMapMarker>::_M_insert_overflow 0x006182F0, not
  leaf-referenced, bound at HEAD (debt). vt PASS; vland strict PASS, no warnings.
- Coordinator: R3 strong duplicates of 0x005FABA0 / 0x005FBAA0 (both EQ at their owners; declaration-only = DIFFER 2427v2379; same as
  landed 0x00603000). reloc_bindings binds 0x00616580 to ?find@CAnimSet@@ (table line), while this row's leaf calls the set<long> const
  find<long> COMDAT there; vland reports nothing, but the address has two spellings (ICF fold or a table slip): check.


## Lessons that apply (read first)
- hand851 (2026-11-08): residue = set<long> const find<long> (0x00616580) split. Retail CALLS it at both exit-loop sites and at the
  hook-loop optional site, and EXPANDS only the hook-loop core test (0x005FEE6D-0x005FEE9A). /d2inlT68-72 expand all four,
  T75+ three; /d2inlS10-13 nothing. Do not repeat those.
- Sibling 0x0082AFA0 CMiniMapDisplay::InitialiseRegionExitMarkers (same three loops, same FableWin shape) is RELOCATION_MATCH
  (park50 research/0082afa0/continuation): FableWin locals, `if (false) {} else for`, IS_THING_ALIVE, PeekTC/PeekTCDriver, the
  CONSTFIND_TEMPLATE_BODY find. Port its forms.
- FableWin.pdb module 265 tc_inventory_map.obj: scopes in fw/scopes.txt (psprite / pmanager / psprite_real at function scope;
  marker, connected_region_id, relative_pos in the innermost block of each loop).
- GOTCHAS 729 (run 13): budget inliner vs heuristic; tracer at ../00ee91e0/binl/tr.sh for mixed splits.
