# THEMEWEIGHT_ASSIGN: std::vector<CEnvironmentThemePriorityStackEntry::CThemeWeight>::operator=

## Names
- 00888ee0 ??4?$vector@UCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@V?$allocator@UCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@@std@@@std@@QAEAAV01@ABV01@@Z. STLport vector of the element that 00889010 and 006b56f0 are landed with; Themes is CArray<CThemeWeight> in Ego_r.pdb and in engine/CEnvironmentThemePriorityStackEntry.h. No PDB has the assignment itself (STLport): the name is proven by form and element type.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00888ee0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THEMEWEIGHT_ASSIGN/src/00888ee0.cpp): the real element type; new self.
- 00889650 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THEMEWEIGHT_ASSIGN/src/00889650.cpp): the shared element class (the same step as SR19's draft of 008893d0).

## Settled: do not decide again
- Order: THEMEWEIGHT, THEMESTACK, then this sheet (or all three as one kit).
- 00885ed0 has the self ?Copy_SElement12_00885ed0@@..; its right name is ??$__copy@PBU<CThemeWeight>@@PAU..@@H@std@@..: respell it in this kit only if no other sheet holds it (cov.py found none).
- If the header class expands the assignment in 00889650, use the vector assignment declaration opt-in of stlport/fable_containers.h (about line 1108).

## Read or inferred
- Read: both rows, 008895f0, SR19's sheets and drafts.
- Inferred: that CArray's implicit assignment calls the vector's directly in 00889650.

STATUS: READY TO TRY (after THEMESTACK; compile 00888ee0 and 00889650)
