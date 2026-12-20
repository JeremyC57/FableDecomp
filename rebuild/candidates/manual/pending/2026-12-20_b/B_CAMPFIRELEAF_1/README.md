# B_CAMPFIRELEAF_1: rows 0x009395F0 / 0x00939A50 / 0x00939AF0 become one Option S unit (CAIStateGroup_SitRoundCampfire::GetPNearCampfire owner) on the shared headers, and the strong stand-in of GetPBestLeafThing<CIsNearCampfireWithSpace,...> is gone

Account B link-first kit (B3, group 2 split_fixable, "binders with same-TU stand-ins"). Built with `respell_batch.py prep / build --headers`
(hand row edits; `logs/B_CAMPFIRELEAF_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 4294e9d769. Gated at 4294e9d769: `KIT_B_CAMPFIRELEAF_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x00939AF0 (116 bytes) defined its leaf as the row-local, non-const
`??$GetPBestLeafThing@...@CThingSearchToolsMethods@@QAE...` over local CThing / list / filter / comparator models. The PDB spelling
`??$GetPBestLeafThing@VCIsNearCampfireWithSpace@@VCThingCompare_Nearest@@VCThingObject@@@CThingSearchTools@@QBE_N...@Z` was defined
**strongly** in its caller 0x009395F0's TU. That definition was an "analysis context only" stand-in that read the filter and comparator bytes,
not a reconstruction, so the leaf bound there (rem_fix `W_nonrow_copy_strong`). The filter row 0x00939A50 was landed as
`??RCIsNearCampfireWithSpace@@QBE_NPAVCThing@@@Z` (a CThing* local model). Its PDB spelling takes `const CThingObject&`.

**Why a unit with visible bodies (finding).** Built on the shared headers with the search template only declared,
GetPNearCampfire grades DIFFER(122v122): the three C3DVector copy stores interleave with the loads, where retail loads all three first.
The same happens in these cases:
- with only the search template body visible;
- with the template plus a strong template body;
- with the template, filter body and comparator declared.

The caller is retail's only when the search template, CIsNearCampfireWithSpace::operator() and
CThingCompare_Nearest::operator()<CThingObject> all have bodies in the TU. Then VC7.1 sees that the callees only read the filter and
comparator. A trivial strong stand-in makes VC7.1 drop the argument set-up altogether (74v122), so the compiler uses same-TU callee
bodies here. Pick-any (inline + noinline) bodies suffice; nothing has to be strong.

Both PDBs list the three functions in one object:
- GetPNearCampfire: Ego_r 0x0095C9C0, FableWin 0x02B7A690
- operator(): Ego_r 0x0095CEA0, FableWin 0x02B7A940
- GetPBestLeafThing<...>: Ego_r 0x0095CF70, FableWin 0x02B7A7E0

So the fix is an Option S unit. The owner is the lowest address, 0x009395F0. This is the committed 0x0093AB70 / 0x0093B640 pattern; that unit is the BanditSitRoundCampfire sibling with the same filter.

**Rows (3).**
- **Owner 0x009395F0:**
  - Ported onto the shared headers (CAIStateGroup_SitRoundCampfire.h PASS27, CAIStateGroupBase / CAIBrain, CThingObject,
    CIsNearCampfireWithSpace with RANGE_SCOPE_PASS26, CThingCompare_Nearest OUTOFLINE, CThingSearchTools BESTLEAF body).
  - The layout-alias local models and the strong stand-in are gone.
  - The filter and comparator bodies are copied verbatim from the committed 0x0093AB70 unit, as inline + `__declspec(noinline)`.
  - The template is explicitly instantiated, followed by GetPNearCampfire.
  - The opt-ins are those of 0x0093AB70 and 0x00939670 (header opt-ins only). `FABLE_RETAIL_C3DVECTOR_INITIALISE_SUB` (as 0x0093AB70) makes the
    shared `??GC3DVector@@QBE?BV0@ABV0@@Z` pick-any copy identical to 0x0093AB70's (comdat_cmp 39 shared / 0 differ).
  - Result: RELOCATION_MATCH (was RELOCATION_MATCH), 0 NEQ.
- **Thin row 0x00939AF0:** respelt to the PDB template spelling. It is the thin form: comments plus the one `#include` of the owner. RELOCATION_MATCH, 0 NEQ.
  - The callee respells to `??RCIsNearCampfireWithSpace@@QBE_NABVCThingObject@@@Z` (0x00939A50).
  - PeekTypeList respells to `?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z` (0x0049C780).
  - Both are HAND lines with leafeq.
- **Thin row 0x00939A50:** respelt to the PDB `??RCIsNearCampfireWithSpace@@QBE_NABVCThingObject@@@Z`. Thin form. RELOCATION_MATCH (was RELOCATION_MATCH), 0 NEQ.

**Names.** Each spelling was grep -F'd in ghidra_out/egor_pdb_names.tsv / fablewin_pdb_names.tsv / egod_carved_names.tsv. Proven, so there is no DESCRIPTIVE line:
- GetPNearCampfire, the operator() and the GetPBestLeafThing instance: Ego_r + FableWin.
- PeekTypeList: Ego_r 0x004A6630.

**Old spellings (A rule 2657).**
- `??RCIsNearCampfireWithSpace@@QBE_NPBVCThing@@@Z`: its only binder 0x00939AF0 is respelt (TABLE_CHANGES delete line).
- `??RCIsNearCampfireWithSpace@@QBE_NPAVCThing@@@Z` (the old self of 0x00939A50) and the CThingSearchToolsMethods spelling: no binder at HEAD (bind index).

**Pick-any copies.** The owner emits these:
- `??RCIsNearCampfireWithSpace@@QBE_NABVCThingObject@@@Z`: home 0x00939A50, now this unit. 0x0093B640's unit already emits an identical pick-any copy.
- `??$?RVCThingObject@@@CThingCompare_Nearest@@QBEPAVCThingObject@@PAV1@0@Z`: home 0x00916B10, a pick-any explicit instantiation, also emitted by 0x0093AB70.
- `??$GetPBestLeafThing<...>`: the self of 0x00939AF0.

No strong home receives a new pick-any copy.

**Headers.** None changed.

**Includers.** No landed source or test includes the three files except the two thin rows.

**Link items cleared (group 2).** 0x00939AF0 (split_fixable -> agree_pdb) and 0x00939A50 (split_fixable -> agree_pdb).

**Rows touched that are in band, not on B_LIST / out of band.** 0x009395F0 and 0x00939A50 are in band and in no pause file. Nothing is out of band.

**Moves.** EXPECTED_MOVES.tsv (2): 0x00939A50 and 0x00939AF0, both split_fixable -> agree_pdb.

**Left.** 0 lines.

## Landing
- Queue subject: `land: GetPNearCampfire 0x009395F0 becomes the Option S owner of its compiland with CIsNearCampfireWithSpace::operator() 0x00939A50 and GetPBestLeafThing<CIsNearCampfireWithSpace,...> 0x00939AF0 on the shared headers, 3 rows, 2 tracker moves`
- Body: `Link-first group 2 (account B, B3): the caller's TU defined the PDB template spelling strongly as an input-reading stand-in, while the row itself used a local non-const spelling. Retail's caller schedules its argument copies as VC7.1 does only with the search template, filter and comparator bodies all in the TU; both PDBs put the three in one object, so they become one unit owned by the lowest address.`
