# Run b12b18 (NFB13): account B's B12B run 18 requests (acctB_b12b18 + the R-NFB12-2 getters port)

Serves B's `batches/2026-12-08_landing_acctB_b12b18`. **Needs B's run 18 on HEAD** (it is on main): the getters opt-in in
engine/CTCCameraPointGeneralCase.h, the FABLE_RETAIL_C2DLINEF_INTERSECTS2D opt-in in engine/C2DLineF.h, and the reloc_bindings line
`?OnLeft@C2DLineF@@QBE_NABVC2DVector@@@Z 00a56ff0 00a57030`. Graded with the main checkout's headers in the overlay.

## Rows (2, both ACCEPT; RELOCATION_MATCH non-strict and strict at new and after; tests PASS)
| row | change |
|---|---|
| 0x0069E2E0 SwitchIntoGeneralCase | R-NFB12-2: lines 44-50 (GetFOV + the five general-case getters, strong) dropped, `#define FABLE_RETAIL_CTCCAMERAPOINTGENERALCASE_GETTERS_INLINE` added. One definition shared with 0x0069A2A0; R3 debt closed. Strict MATCH as at HEAD. Test unchanged |
| 0x00A577B0 | self `?IntersectsWith@C2DLineF@X_00a577b0@@QBE_NABUC2DBoxF@2@@Z` -> `?ContainedBy@C2DLineF@@QBE_NABVC2DBoxF@@@Z` (Ego_r 0x00BAF7C0 + FableWin 0x0324DB30; lib_line.obj order GetSquaredDist 0x00A57770 / ContainedBy / IsWithinDist 0x00A57A40). Ported from its row-local namespace onto engine/C2DVector.h, C2DBoxF.h, C2DLineF.h; calls OnLeft by its PDB spelling (acctB_b12b18 line 2). HEAD strict HEADER_POLICY -> MATCH. Test rewritten for ContainedBy (+ OnLeft cases) |

## Header opt-in (HEADERS/engine/C2DLineF.h = main's copy + one add-only block)
- `FABLE_RETAIL_C2DLINEF_FLOAT_CTOR`: `C2DLineF(float x1, float y1, float x2, float y2) : Point1(x1, y1), Point2(x2, y2) { }` (FableWin
  ??0C2DLineF@@QAE@MMMM@Z 0x031E0AB0, one PDB set; inline in retail). The existing `Initialise()` spelling of the four edges is DIFFER
  (the second inlined OnLeft's fmul pair, 0x00A57883); the ctor is what the HEAD row used.
- ppid proof: evidence/PPID_C2DLineF.txt, all 109 landed includers (closure over 6 headers) preprocess identically with and without it.
- During the evidence stage HEADERS also held main's CTCCameraPointGeneralCase.h (B's run 18, absent from the worktree); removed at hand-back.

## Names
- 0x00A56FF0 `?OnLeft@C2DLineF@@QBE_NABVC2DVector@@@Z`: Ego_r 0x00BAED90 **and** FableWin 0x0324CBE0 (two PDB sets, not one), already
  0x00A56FF0's self. 0x00A577B0 now binds it; the stand-in line goes (TABLE_CHANGES.tsv: 1 delete, no add: B's line exists).
- 0x0143BDB0 g_OpenAL: not done here. A 27-row family port (HELD.tsv H-NFB13-1, DESCRIPTIVE_NAMES.tsv line). Neither spelling is in a PDB set.

## Tables
- TABLE_CHANGES.tsv: delete `?OnLeft@C2DLineF@X_00a577b0@@QBE_NABUC2DVector@2@@Z 00a56ff0` (witness 0x00A577B0; census: only this row
  and the binding name the `X_00a577b0` namespace). No HAND_TABLE_CHANGES. relabel.tsv: 0x00A577B0 C2DLineF ContainedBy.
- evidence/SLOT_TABLE_CHANGES_1.tsv: the witness derive's HP26 slot lines for ??_7CStringAndCage (0x0069E2E0), as before this run.

## Gates (evidence/)
relsym 0 problems; pk: 0x0069E2E0 as at HEAD (8 EQ / 1 NEQ ??0CStringAndCage, F-NFB13-6), 0x00A577B0 OnLeft strong copy NEQ -> EQ, gained
only pick-any header inlines (??0C2DVector(MM), operator-, Dot, ??0C2DLineF(MMMM)); no ??_G / ??_E / ??1 gained, so no symeq. ppcheck: 0x0069E2E0
DIFF (worktree v main header, B's opt-in), the rest same. vtgate2 / vtmi: 0x00A577B0 OK; 0x0069E2E0 GATE2 BAD identical at HEAD (F-NFB13-6).
purity genuine x2. Tracker (with B's binding line in the sandbox): 0x00A56FF0 / 0x00A577B0 split_fixable -> agree_pdb. Witness stage 1/1
reproduced. land_check pre stops only at the claim check; lcrest PASS. After-table grade 2/2 (the STANDIN_LEAF warning is the payload's
old catalog name; the after catalog reads C2DLineF::ContainedBy).

## Debt
D-NFB13-3: 0x00A577B0 keeps a strong OnLeft copy (R3, as B's 0x00A57030), EQ to retail.
