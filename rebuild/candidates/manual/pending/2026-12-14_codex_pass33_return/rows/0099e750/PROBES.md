# GFHexCharStringToInt at 0099E750

Ego_r 00AFA060 and FableWin 02F63FE0 identify the parser.

The parser lies between the float and integer conversions. The first direct multiply-add expressed separately in each branch passed behavior tests but changed scheduling. Decoding the digit first and shifting the accumulator once matches all 152 bytes, including both NullChar references. Tests cover every possible byte, truncation by length, empty and absent blocks, both cases, overflow and early termination.


## Corrections for the two inline accessors

The frozen rows express both methods as free fastcall functions with explicit object pointers. The PDB publics and the original class declaration agree on public const members. The adjacent Ego_r functions identify their order. FableWin S_FRAMEPROC in module stream 548 is 0x28020 for each method, confirming inline definitions. Both replacements use the existing fable_string.h bodies. An anonymous self-address function materializes just its own leaf under the December 8 self-address rule. Removing that function emits neither accessor in an include-only translation unit.

| Retail | Member | Ego_r | FableWin | Bytes |
| --- | --- | --- | --- | --- |
| 00403A00 | CCharString::GetLength | 004037A0 | 0186D390 | 11 |
| 00403A10 | CCharString::GetAsCharArray | 004037B0 | 0186C770 | 15 |

At 00403A10 the old conversion label assumed an operator. Both symbols and the landed witness identify GetAsCharArray. Update the catalog display name from operator_char_const* to GetAsCharArray. The null case returns the address of CCharString::NullChar, the protected static char in the shared header. The old global array at 0129AAF4 was its placeholder. Rebinding the sole field at +7 gives the original address. The parser uses the same static at offsets +19h and +43h. Preserve other historical names on unrelated witnesses.

Apply both BINDINGS.tsv files and the two default-off declaration switches together. These switches let each test call the production object without emitting its own copy. Neither old free-function label has an incoming entry in the packet. The sole registered witness 00CBFB7D already uses both corrected labels. With the combined include tree all 488 of that caller's functions, 86,268 bytes, 4,987 fields and selection kinds agree. Its two copies agree exactly with the new owners and the parser object, including field names, addends and COMDAT selection.

Each owner passed 2,052 tests. The parser passed 8,712 checks standalone and again in both orders with the two owners. The integrated test also calls each accessor for every input, so the linker retains both bodies. ACCESS_SELECTIONS.tsv records the eight selections after reading the executable bytes and rebinding NullChar. The owner-first link selects both dedicated objects. The reverse link selects the parser's identical copies. No checker exceptions were added.
