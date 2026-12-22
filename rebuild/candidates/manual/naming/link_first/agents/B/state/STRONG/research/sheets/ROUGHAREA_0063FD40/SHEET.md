# ROUGHAREA_0063FD40: 0063e950 calls 0063fd40 by its right name
## Names (home right, not edited)
- 0063fd40 CThingSearchTools::GetAllThingsInRoughArea<CThing, list<CThing*>, CFilter_Bind2<CThingFilter_OverlappingCircle, CWorldMap::CThingFilterBase> >: Ego_r.pdb, landed explicit instantiation. It is strong; a caller copy makes it pick-any.
- 0063e950 CWorldMap::GetHeightZBelowAt: only row to edit, self unchanged.
## What was tried (graded by SR5 and SR14; compared from the objects)
| spelling | 0063e950 | copy of 0063fd40 | copy of 0063ef50 | copy of 0063f2c0 |
|---|---|---|---|---|
| SR5/recipes/0063e950.cpp (filter body, one-expression sum) | EQUAL | EQUAL | 4 bytes differ | 49 v 118 |
| the same without FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23 | EQUAL | 4 bytes differ | EQUAL | 49 v 118 |
| that plus a forced filter body (SR14/recipes/partial_0063e950_forced.cpp) | EQUAL | 574 v 661 | EQUAL | EQUAL |
| filter only declared | 491 v 463 | - | - | - |
- 0063fd40 squares dy first where it expands the filter; 0063ef50 squares dx first. No single spelling gives both in one object.
- The landed 0063fd40 object already holds the same two differing copies.
- Ego_r.pdb places the out-of-line 0063ef50 in thing_creature_base.obj and 0063fd40 in world_map_tools.obj (note in engine/CThingFilter_OverlappingCircle.h), so the linker probably dropped a differing copy in retail too (inferred, not shown).
## Question for the owner
May 0063e950 land with the first spelling and two pick-any debt lines (0063ef50, 0063f2c0; not referenced by 0063e950 or its copy of 0063fd40), although both homes come later in the catalog? It is only safe if the link order puts the two homes first; with the plain address order the linker would keep the 0063e950 copies, and four bytes of 0063ef50 and all of 0063f2c0 would be wrong.
Recommendation: yes if the link plan can order these objects, otherwise leave 0063e950 as it is.

STATUS: SETTLED, no edit (main, 2026-12-22: 0063e950 stays as at HEAD; landing it would depend on the link order)
