# B_CTRAITS_V_1: three STLport rows spell `char_traits` as a class, and the CTCShop row emits the real `assign`

Account B kit (B4), 3 rows. First part of the U -> V respelling that A approved on 2026-12-22; it does not finish it (see Left out). Built with `respell_batch.py prep / build`
(hand row edits; `logs/B_CTRAITS_V_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 34d6c067ce. Gated at 038dd02d61.

**Problem.** The engine is built on STLport, where `char_traits` is a class (V in a mangled name), and the landed rows and stlport/fable_string.h spell it so. A few rows still model it as a struct (U), so they name
the string functions differently from everyone else. libpk is the other way round: it uses the genuine Dinkumware headers, where `char_traits` is a struct, and keeps U.

**Rows.**

| Row | Function | Change |
|---|---|---|
| 0x007748E0 | CTCShop::AddSaleItemPlacesFromThing | `class char_traits`; its simplified `assign` body is replaced (below); the local wrapper `CIntelligentPointer<CThing>::GetPItem` takes its FableWin name `Get` |
| 0x00777F80 | std::basic_string<char>::push_back | self `?push_back@basic_string@std@@QAEXD@Z` (a non-template stand-in) becomes the template member under V, from stlport/fable_string.h |
| 0x0099B220 | CWideString::GetLength | `class char_traits`; self unchanged |

**The `assign` copy of 0x007748E0.** At HEAD the row held a shortened body of `basic_string<char>::assign`, hidden from its home 0x005693B0 by the U spelling. Under V it takes the home's name, so it has to be the home's function. The row
now holds STLport's own body, the text of 0x005693B0. That body calls the range `append` 0x00567D60. With `append` only declared, the row grades DIFFER (601 v 596 bytes), so its STLport body is in the row too, again
the text of the landed row. Both copies are comdat_cmp IDENTICAL to their homes, and the graded function is unchanged.
One difference from the text of 0x005693B0: `_Traits::copy` is written as the file-local function `__traits_copy`. Its home 0x00564D50 is a strong definition, so a member with a body in this row would define it twice (found by step 6b run alone).
The home cannot simply become pick-any: the copies that 0x008400B0, 0x00840740, 0x00841EE0 and 0x008F99A0 emit are DIFFERENT, because stlport/fable_string.h has a memmove body for `copy`. That header line is left for a header kit.
`logs/strongdef.log`: step 6b run alone on this kit.

**The form of 0x00777F80.** A had asked for a thin row of 0x007748E0, or else a strong row. A has since agreed to the explicit instantiation used here ("better than a thin row", 2026-12-22). Why neither of the first two was used:
- Thin row: the unit evidence is there. FableWin.pdb puts `push_back` and AddSaleItemPlacesFromThing in tc_shop.obj (Ego_r.pdb lists no `push_back` symbol), the address lies in that unit's run of retail code, the parent has no strong
  duplicate, and the thin row grades RELOCATION_MATCH. But it would take in the parent's local `CTCShop` model although engine/CTCShop.h exists, and the shared-header policy refuses a gained local model.
- Strong row: nine landed objects define pick-any copies of this function, eight of them under the V name at HEAD or with this kit. A strong home beside them would be a double definition (step 6b; read from the rule, not run).
- Used here: `#include "stlport/fable_string.h"` and an explicit instantiation of the member, the form the landed 0x005693B0 has. The copy is pick-any, the row has no local model, and it grades RELOCATION_MATCH.

| Object with a copy of `push_back` | comdat_cmp against 0x00777F80 |
|---|---|
| 0x007748E0 (this kit) | IDENTICAL |
| 0x0083ECF0, 0x0083EE10, 0x0083F420, 0x0083F650, 0x0083FCE0, 0x00840740, 0x00840B60 | IDENTICAL (7 of 7) |
| 0x0083EBD0 (still U; compared in a trial V form) | IDENTICAL |

**Home changes.** 0x00777F80, strong -> pick-any, as above.

**Proof.** Every graded function is byte- and relocation-identical to HEAD apart from the names (LEAFEQ.tsv, `logs/leafeq.txt`). No row has a NEQ copy: the two that 0x007748E0 had at HEAD (`assign`, `GetPItem`) are gone.

**Table.** The U line of `assign` 0x005693B0 and the stand-in line of `reserve` 0x00777DB0 go out; the V line of `push_back` 0x00777F80 comes in. The U line of `push_back` stays for now with 0x0083EBD0 as its witness, because that row
still defines the U spelling. It goes out with B_LHNET_1.

**Left out: 0x0083EBD0, 0x00841790 and 0x00777DB0 (LEFT.tsv).** Under V their functions meet copies that landed LHNetworkLib rows already emit, and many differ. The U name hides that at HEAD. B_LHNET_1 takes them with
the rows below. Their two U table lines stay too: `reserve` 0x00777DB0 (witness 0x0083EBD0) and `search` 0x00567120 (witness 0x00841790).

Clashes measured with comdat_cmp (trial compiles of 113 rows that use the string templates; not a census of the whole tree):

| Function, home | Row | Copy | Against the home |
|---|---|---|---|
| toLowerCase 0x0083EBD0 | 0x0083ECF0, 0x00840740 | strong | IDENTICAL |
| | 0x0083EE10, 0x0083F420, 0x0083F650, 0x0083FCE0, 0x00840B60 | strong | DIFFERENT |
| find 0x00841790 | 0x0083F420 (called there) | pick-any | DIFFERENT |
| | 0x0083F650, 0x0083FCE0, 0x00840B60 (not referenced there) | pick-any | DIFFERENT |
| reserve 0x00777DB0 (compared with the copy in 0x007748E0, which is EQ at the home) | 0x00840740 (called there) | pick-any | DIFFERENT |
| | 0x0083ECF0; 0x0083EBD0 in its trial V form | pick-any | IDENTICAL |

Two more homes already carry the V name at HEAD and have differing pick-any copies there; this kit does not touch those rows:

| Function, home | Rows with a DIFFERENT pick-any copy |
|---|---|
| assign 0x005693B0 | 0x0083FCE0, 0x008400B0, 0x00840740, 0x00841EE0, 0x008F99A0 |
| append 0x00567D60 | 0x0083FC00, 0x0083FCE0, 0x008400B0, 0x00840740, 0x00841EE0, 0x008F99A0 |

**Tests.** All three now link the row's object. The tests of 0x007748E0 and 0x00777F80 ran their own copy of the code before; they keep the same checks. The 0x00777F80 test also checks each request made of `reserve` and that a string with
room is not moved. `logs/kit_tests.log`: 3 rows, 0 not PASS.

**Headers.** None changed. **Descriptive names.** None.

**Gate lock.** The gate started at 04:20:49 UTC without taking gate.lock. The lock was free, and the process list showed no other gate at that moment. It was taken by hand before 04:21:18 and held to the end of the gate.

## Landing
- Queue subject: `land: std::basic_string<char>::push_back takes its STLport class spelling and the CTCShop row emits the real assign, 3 rows, 0 tracker moves (kit B_CTRAITS_V_1)`
- Body: `0x00777F80 becomes an explicit instantiation from stlport/fable_string.h; its nine other copies are identical to it. 0x007748E0 drops a shortened assign body for the text of 0x005693B0 and 0x00567D60, and 0x0099B220 spells char_traits as a class. 0x0083EBD0, 0x00841790 and 0x00777DB0 wait for the LHNetworkLib unit, whose rows emit differing copies.`
