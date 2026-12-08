# 00c0b7b0 -- MATCHED (RELOCATION_MATCH, 14 grades), B12B run 16
## What made it match
- Int finishing paths (eax/edx swapped in both): one shared `m_time = m_duration;` after the inner if/else (common tail, VC7.1
  duplicates it into both paths) + `m_value = m_target;` before `m_rate = m_targetRate;` (p4).
- x87 copy of c (`fld st0 ... fstp st0`, +8 bytes): the c and h terms of the value in ONE statement:
  `value += m_coef[3] * c + m_coef[2] * h;` (y1); separate `+=` statements keep c alive, a single expression reassociates.
- Self-check: vland strict RELOCATION_MATCH PASS, no WARN/RELOC_; vt PASS (FAIL with the h term dropped); pick-any: TU emits only the leaf.
- Name: ?Update@CRampedParam@@QAEXM@Z from libpk/CFader.h (APPLYGAINTOFRAME opt-in, existing; no header change), descriptive libpk,
  already bound by landed callers. No NAME_FIXES.

# 00c0b7b0 NOTES (B12B run 16)
Identity: ?Update@CRampedParam@@QAEXM@Z (bound by landed callers CFader::Update 0x00C25F40, CAmbientCube::UpdateLevel 0x00C45980;
declared in libpk/CFader.h FABLE_RETAIL_CRAMPEDPARAM_APPLYGAINTOFRAME; descriptive libpk name). Manifest label propagated.
Lessons (hand431): statement-sequenced sums stop reassociation; left 175v167 = c copied (fld st0) and popped at end where retail
multiplies in place; one-expression value reorders. Retail value = h*h*(1/6)*c4 + t*c1 + c*c3 + h*c2 + c0, all in place (last uses).

- Run 16 addendum: NAME_FIXES.tsv written after all: landed 0x00C38550 binds this address as `@SubPeek@8` (extern "C" fastcall); correct ?Update@CRampedParam@@QAEXM@Z. A's NFB5 hand-back (ramped-parameter binders, done, not yet landed) covers libpk ramp headers: recheck this row after it lands.
