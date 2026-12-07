# runs/ba (DEF26, BRIEF_DEF26 scope 1): 0x00531BA0 NUISystem::CComponent::AddPositionChild onto the shared headers

Worktree HEAD c7b0be0b03. One row, port. Header: engine/C2DVector.h (granted to DEF26, add-only; HEADERS/ + C2DVector.h.diff).

| row | kind | old self | new self |
|---|---|---|---|
| 0x00531BA0 AddPositionChild | port | `?AddPositionChild@CComponent@NUISystem@@QAEXPAV12@@Z` (row-local model, Leaf `AddPositionChild`) | `?AddPositionChild@CComponent@NUISystem@@UAEXPAV12@@Z` (Ego_r + FableWin; virtual) |

- Form: DEF23's v6 (engine/NUISystem_CComponent.h, engine/NUISystem_CUIScreenUnitConverter.h, FABLE_RETAIL_STLP_TREE_MINSERT_NOINLINE +
  _MAP_ORIGINAL_INSERT_BODY so `child` stays in a register) with the new C2DVector.h opt-in FABLE_RETAIL_C2DVECTOR_ADD_Y_FIRST_COPY_RHS_X:
  `C2DVector operator+(const C2DVector& vector) const { const float y=Y+vector.Y; return C2DVector(C2DVector(vector).X+X,y); }`
  (ADD_COPY_RHS_X with Y summed first into a local). Unlike the grant's wording it is an alternative arm to ADD_COPY_RHS_X (dead
  if both are defined) and copies the right-hand X; the row needs no second form because this one gives both sums. Both operator+ sums then match: ParentPosition + Position (0x00531CFA, Position read
  first in both components) and ConvertVector(Position) + RelativeParentPosition (0x00531D83, the returned temporary read in place, Y first,
  then the right-hand X with no hoisted copy). Named locals (v6), so the setters' non-const C2DVector& parameters bind (clang gate passes).
- Search (x/ba/keep/mat*.out: 8 forms x 4 operand orders, then 6 x 2 and 6 x 2, plus about 25 single compiles): VC7.1 orders the two memory operands of each component sum
  by its own canonical order, not the source text (`X+v.X` and `v.X+X` give the same bytes); plain, const-reference alias (the
  CDRAWHEALTH form), named-result and this-alias forms each fix one sum and break the other; only the copied right-hand X with Y summed
  first fixes both with no hoist.
- Test: HEAD's standalone test unchanged (prints its registered `00531ba0_TEST PASS`).
- Grades (evidence/): strict RELOCATION_MATCH PASS, no WARN (HEAD strict: HEADER_POLICY). relsym 0 problems. vtgate: no `??_7`.
- pk: new 1 NEQ, the pick-any `?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` (0x004294E2); identical to the copy the
  landed 0x005331A0 CComponent::GetDataFromDef object carries (its catalog entry has no CompilerFlags: base flags, as compiled) (evidence/SYMEQ_M_decrement.txt, symeq db9123bd6f8f both). HEAD's pk is NOOBJ
  (strict HEAD grade HEADER_POLICY).
- TABLE_CHANGES: 2 deletes, both made-up binders whose only emitter (census) is this row: `?insert_unique@CComponentSet@NUISystem@@...`
  (-> 0x00535240) and `?ConvertToScreen@@YI?AVC2DVector@@V1@@Z` (-> 0x0052E580).
- Derived line to expect at the witness step: `add <0x00535240's self, STLport _Rb_tree<CComponent*,...>::insert_unique> 00535240 00531ba0`
  (the call target's own self spelling, not yet bound). EXPECTED_MOVES measured with it too: identical (evidence/MOVES_with_derived.txt).
- hdrcheck2: CHANGED engine/C2DVector.h default=same and every pre-existing macro =same; landed includers 14,206 src + 1,679 tests preprocess identically
  (evidence/PPINCLUDERS.txt, 0 differ).
