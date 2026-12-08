# Header overlay for row 0x00A57030 (b1208 run 18, B12B)
Copy of the current rebuild/include/engine/C2DLineF.h with one add-only section (0 lines removed; pin_asserts pinned 0).

| Header | Opt-in macro | What it adds | Evidence |
|---|---|---|---|
| engine/C2DLineF.h | `FABLE_RETAIL_C2DLINEF_INTERSECTS2D` | public `bool OnLeft(const C2DVector& point) const;` (0x00A56FF0) and `bool Intersects2D(const C2DLineF& line) const;` (0x00A57030), declarations only, after IntersectsWith(const C2DBoxF&). | FableWin.pdb ?OnLeft@C2DLineF@@QBE_NABVC2DVector@@@Z 0x0324CBE0 / ?Intersects2D@C2DLineF@@QBE_NABV1@@Z 0x0324CC70 (lib_line.obj, parameter names `point` / `line` from S_BPREL32); manifest rows 0x00A56FF0 / 0x00A57030. |
