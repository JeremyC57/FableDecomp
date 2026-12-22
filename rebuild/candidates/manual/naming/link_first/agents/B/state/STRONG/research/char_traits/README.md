# Where landed code spells STLport's char_traits as U (read at 3008db6cd4; nothing edited)

STLport declares `class char_traits` (V). `CTRAITS_V_LIST.tsv` lists every live place that has the U form or a `struct char_traits`.

## To fix
- Selves: 0083ebd0, 00841790.
- Binding lines: 4. Delete U at 00567120, 00777db0, 005693b0 (V line exists). Replace U by V at 00777f80 (no V line exists).
- Rows that emit U copies without a U self: 007748e0 (source and test), 0099b220 (source and test).
- Optional, consistency only: 00558170 (source), 00568440 (test).
- descriptive_names has no U line. Leaf lines: only 0083ebd0 has the U form.
- Held by A: 00567120, 00777f80, 007748e0.

Three homes have a self that is neither U nor V, a stand-in: 00567120 (`char_traits_char`), 00777db0 and 00777f80
(non-template `basic_string@std@@`). One name per address needs those selves respelt to V too.

## To keep as U
- The msvcp imports and their three thunks.
- 00c108e0 / 01211400 and the other libpk rows. Evidence for Dinkumware: 00c108e0 copies its string member through the MSVCP71
  import 0x0143FFA0 and its base through the MSVCR71 `exception` import, and sits in libpk's address range next to vector::_Xlen.
- Separate finding: the class name CCardPositionsDef looks wrong. The rows' vtable 0x012B263C is already bound as
  `??_7logic_error@std@@6B@` (witness 00c13840); the ThrowInfo 0x0136AA24 used there lists length_error, logic_error, exception; the
  PDB sets give CCardPositionsDef only a default and a copy constructor. So 00c108e0 should be std::logic_error's constructor
  from a string. The same applies to 00c10940, 00c109b0, 00c13a00. Not worked out further.

## Groups
| Group | After the V fix |
|---|---|
| 0083ee10 | Own row fixed with one more step: declare toLowerCase instead of defining it (a new opt-in in LHStringFunctions_bodies.h). Trial: RELOCATION_MATCH, 0 NEQ. No fable_string.h change. |
| 0083ebd0 | Needs more. 0083ecf0 and 00840740 also take the declaration (trials: RELOCATION_MATCH; NEQ 0 and 6, HEAD 0 and 7). 0083f420, 0083f650, 0083fce0 and 00840b60 do not: SR6 measured DIFFER with a declaration, so they need the body in the TU (Option S). I did not repeat those four. |
| 0055ecb0 | Not a key problem: its self is already V. Still needs the Option S unit with 005615c0 and 00561dc0, which use a stand-in LHString. |

## How checked
- Text: git grep for the U form and for `struct char_traits` over rebuild/src, tests, include, oracles, manifest and the label files.
- Objects: symbol names in orphan_cache (38,565 of 58,955 rows) and census cache (58,911 rows). The census cache does not hold every
  symbol of an object, so an emitter that neither the text nor these caches show is possible, though none is expected.
- Trials: copies in `ct/vtry`, graded with one.py. No behaviour tests, no links, no gate.
- The cancelled V -> U patches are `ct/CANCELLED_*.patch`.

## 0x012B263C is std::logic_error, not CCardPositionsDef (checked by the coordinator in Fable.exe)
- `.?AVlogic_error@std@@` has its type descriptor at 0x0139C920. The only reference to it is the CatchableType at 0x0136A9DC: object size 0x28, copy constructor 0x00C13A00.
- So 0x00C13A00 is logic_error's copy constructor. It stores vtable 0x012B263C, as 0x00C108E0 and 0x00C10940 do; reloc_bindings.tsv already binds that vtable as `??_7logic_error@std@@6B@` (witness 0x00C13840).
- Vtable slots: 0x00C109B0, 0x00C109A0, 0x00C109F0. The names of the slots are not worked out here.
- Landed names to correct: 0x00C108E0, 0x00C10940, 0x00C13A00 and their unwind rows 0x01211400, 0x01211420, 0x012118C0. The CCardPositionsDef rows at 0x004Dxxxx to 0x004Fxxxx are the real class and stay.
