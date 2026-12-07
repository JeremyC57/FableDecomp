# runs/cw: 0x00AD94F0 CVertexGroupBlockOptimiser::FindBestStartingBlock, row-local pick-any fix (R45-1; ruling R46-1)

This is one row, split from runs/cv so that R46-1 decides this row alone. It is independent of cv: it never includes stlport/fable_map.h.

## Change
The row keeps its row-local `namespace std` model, so cv's fable_map.h opt-in cannot reach it. After the model's map block it carries the
same three explicit specializations, on the local model's text, under `#pragma optimize("s", on)` ... `#pragma optimize("", on)`. They
compile map<unsigned long,long>'s `_M_erase` 0x004507A1, `clear` 0x00451046 and `~_Rb_tree` 0x004518E1 as the owner rows do: each owner row
sets `optimize("s",on)`. There is a `// Pick-any:` note in the row.

## Gates
- **Grades** (evidence/GRADES.txt):
  - Non-strict: RELOCATION_MATCH PASS before and after.
  - Strict headers + strict leaf: HEADER_POLICY, with the verdict and WARN lines identical to HEAD's. This is a narrow fix that fails in no
    new way.
- **COMDAT compare** (evidence/COMDAT_CMP.txt): only the three tree members change; the leaf and the 52 other COMDATs are the same.
- **pk_all** (evidence/CARRIERS_PK.txt): NEQ 4 -> 2. The remaining `_M_increment` 0x004292C0 and `map(const map&)` 0x00A96E40 are untouched.
  With sd's respell simulated, `~_Rb_tree` is EQ at 0x004518E1.
- **relsym / ppcheck:** 0 problems / same.
- **R52-1** (evidence/LINK_R52.txt): link.exe over cv + cw + sd plus the landed definers 0x00A90AE0 / 0x0045C79E, in both orders: 0 LNK2005.
- **land_check pre (stock):** stops only at the coordinator's DEF46 claim line. lcrest PASSes.

## Ruling R46-1
This is size-pragma scaffolding in a row rather than a shared header. The full port onto CVertexGroupBlockOptimiser.h was tried once: 216
instructions against 186. It is HELD.

If cw is not accepted, sd still lands after cv. 0x00AD94F0 then gains one NEQ `~_Rb_tree` copy (4 -> 5 at HEAD), the R42-2 debt DEF45
described, for this one object only.
