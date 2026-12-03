# P50STREAM notes (2026-12-03)

## 0x00C12E50 byte work (owner method note: divergence -> edit -> result)
The predecessor's row already graded RELOCATION_MATCH (leaf 741 bytes) at HEAD with its overlay; no byte divergence was left to chase. The
remaining work was naming: every name_gate FAIL was a callee spelling the landed owners did not share. Steps taken in this round:
1. divergence: none in bytes. name_gate FAIL 9 at HEAD (self, 00c265b0 / 00c266e0 / 00c27c10 splits, three `_012b4098` lines, two RELOC_NAMEs).
   edit: UNITS/pooled -- 0x00C266E0 / 0x00C26550 / 0x00C265B0 ported onto libpk/CPooledResource.h (+ CPKVoiceParams FIELDS_P50 layout with
   the inline 0x00C10A30 ctor, IsActive / Free declarations). result: all three leafs raw EQUAL on the first compile (probe 1), landed.
2. edit: UNITS/load -- 0x00C27C10 onto LHA::CEventPlayOptions (LOAD_P50 declarations). result: raw EQUAL on the first compile, landing.
3. edit: NEW row and tests switch from the overlay's PLAYEVENT Load overload to FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50 (one declaration per
   address). result: 00c12e50 and both funclets RELOCATION_MATCH PASS ns + st; name_gate FAIL 3 (the RT-1 lines only).

## GOTCHA candidates
- A float member initialised with 0.0f in a ctor initialiser list stores through the shared zero register exactly like a long (VC7.1
  RTM, 0x00C266E0 `mov [esi+40h],ebx`): retyping a stand-in long as float did not move a byte. Float-to-float member copies stay integer
  moves (0x00C27C10).
- mkshadow.py replaced src only; land-faithful shadows need the unit tests too (added --test).
