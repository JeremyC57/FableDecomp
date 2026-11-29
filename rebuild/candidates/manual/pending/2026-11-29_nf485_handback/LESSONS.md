# NF485 lessons (2026-11-29)

- **Set `S` in every call that reads `$S/...`.** An overlap check against `$S/w22/agentNF484/batches/*/rows/` without `S` exported
  silently lists nothing. Redo such checks with `S` set (the advisor caught one).
- **A generator's positional casts can hide a reorder.** For 006ac910, `(float)(false), (bool)(-1.0f)` compiled and DIFFERed. The PDB
  parameter order was the retail frame, so pass the arguments in that order; never cast values across parameter positions.
- **An int-to-float parameter change is a code change.** On 008c6b20, `SetValue(long)` -> `SetLifeTimeSeconds(float)` with a `(float)`
  cast DIFFERed (442 v 439). Drop that line and keep the row partial.
- **The r449d strict check is cheap next to the census: run it right after the vland pair.** Every c1 row was already HEADER_POLICY
  at HEAD, so there was no flip. The new SHARED_HEADER_AVAILABLE warns are the r3 debt lines.
- **`-Wno-address-of-temporary` in the locator only.** The precheck stays plain clang, with the NF305 Q2 evidence (the same error on
  HEAD), plus a clang run with the flag to show it is the only error, plus cl /Zs on HEAD and new.
- **Identity research by script settles most suspects at once.** A destructor called from a derived `??_G` is normal when RTTI makes
  it a base and the body stores the base's vftable. When it is not a base, read the vftable the body stores; that named the CBossDef /
  CHeroMorphDef mislabel.
- **__fastcall puts only integral / pointer arguments in ecx / edx.** A class by value (even a 4-byte CCharString) and a float go on
  the stack. abicut481 had counted them as register arguments, which turned four `AddGossip*` lines into WITNESS_ONLY by mistake.
