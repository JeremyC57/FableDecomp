# Trial of account C for the unit of 0x00ACD960 (for B_QUADRICS_2)

Not a kit and not gated: a patch against `rebuild/` for account B, who has the three rows now.

- 0x00ACD960 defines Optimise, UpdateCost, PopFrontContraction and UpdateContractions on the shared headers. 0x00AC8A60 and 0x00AC96E0 are thin rows of it.
- engine/COptimisedPrimitive.h gets one opt-in, off by default: `FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_UPDATECONTRACTIONS`.
- Seen in C's trial tree: the three rows are byte-equal and their tests pass; no copy with a landed row differs. The stand-in of ComputeContraction in the object of 0x00AC96E0 (23 bytes for 1045) and the UpdateCost copies with 132 for 121 bytes are gone, and `_M_insert` equals 0x00AD4540.
- Not done: the build tool's pre-check, and the gate.
