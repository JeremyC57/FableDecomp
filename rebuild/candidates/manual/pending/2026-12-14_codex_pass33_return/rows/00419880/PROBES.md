# Ability lookup

The stock comparison helpers reproduce the 40-, 88- and 39-byte owners. The 1,051-byte primary has 64 fields. Each string was checked at the address reached by its actual operand, including the empty string. The nonempty comparisons call the existing CBasicString<char> equality at 004115A0. The owner and source spellings agree with the FableWin and Ego_r records in the packet.

The old test required the landed CCharString allocation and teardown routines. The new test borrows packed 32-bit inputs in the layout documented in fable_string.h. It supplies no engine functions. The link map selects the row object. The test checks 16 hits, non-abilities, truncation, added suffixes, null storage, allocated empty storage and high-byte substitutions. All 1,634 calls pass.
