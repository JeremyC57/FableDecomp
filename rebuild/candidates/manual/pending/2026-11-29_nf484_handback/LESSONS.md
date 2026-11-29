# NF484 lessons
- namegate438 graded a self-flipped row against the OLD self (self_symbols.tsv): name_gate.py stops at `LEAF_MISMATCH` before the
  FAIL lines, so the counted new FAIL total is 0 and NO_WORSE is vacuous. Gate the new row with its new self (namegate484.py) and count
  the `row does not match` verdict as a FAIL; then a flip shows as HEAD - 1 (the self's agree_unverified line goes).
- A define / include block inserted "before the derived class" lands inside `namespace X {` for a namespaced class: the CRT headers then
  fail (`'ptrdiff_t' ... did you mean '::X::ptrdiff_t'`). Insert at file scope (walk back to brace depth 0, outside #pragma pack(push)).
  The same applies where a stand-in base sat inside a namespace.
- clang dumps the layout of a record only when something needs it: probe the base with `int z = sizeof(Base);`, never rely on the
  derived class pulling it in (a base-header-only TU dumped nothing for CAEnvironmentInteraction).
- `-Xclang -fdump-record-layouts` is two argv items: dropping only the second leaves a dangling `-Xclang` that eats the next flag.
- A HEAD model can be an empty class (`class X { public: void M(); };`): its "layout" is sizeof 1 with no fields, so a sizeof-equal
  rule cannot hold. Count those apart (R484-2) instead of failing them as layout differences.
- Many B-nobase models give themselves the vfptr with a placeholder `virtual void v00();`, not a `void* __vftable` field: deriving them
  adds a slot. Compare the derived vftable's entry count with `struct Z : Base {}` (same TU) to catch it.
- The header-chain route (drop the row's local duplicate) is rarely the last blocker: after the drop the row's code uses its stand-in's
  members the header lacks (`Normalise`, `Length`, private `POwner`) or the header's inline bodies differ (00a4e150: C3DVector
  operator* / += emitted with other signatures, objgate NOT_EQ). 1 of 76 attempted rows reached a clean layout and it failed objgate; the optin483 pass
  (landed opt-ins for the missing members) unblocked none of the 6 rows it found opt-ins for.
- RESULTS reasons must not contain `; target ` (land_scripted's binder mark); finalize482's template ended with `; target <callees>`
  even when no callee was renamed.
