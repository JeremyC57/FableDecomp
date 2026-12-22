# STLSTRING_HELPERS: scope of _String_base<char>::_M_throw_length_error in three STLport helpers

## Names
- 00565a30 ?_M_throw_length_error@?$_String_base@DV?$allocator@D@std@@@std@@QBEXXZ (right at HEAD). Sources: STLport 4.6 _string.h (_String_base::_M_throw_length_error), landed 00560920 005672d0 00567400 00567d60. Self right.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 00568e70 (draft, NOT compiled: /opt/fable_lane/sr/sheets/STLSTRING_HELPERS/src/00568e70.cpp): make _String_base and basic_string templates (they are plain classes); the source iterator is string*, not const string*: _M_insert_overflow passes its own pointers and 00560920 already binds this name; new self.
- 00568f10 (draft, NOT compiled: /opt/fable_lane/sr/sheets/STLSTRING_HELPERS/src/00568f10.cpp): the same; new self.
- 00567d00 (draft, NOT compiled: /opt/fable_lane/sr/sheets/STLSTRING_HELPERS/src/00567d00.cpp): the length-error thrower moves to a _String_base template under basic_string; self unchanged.

## Settled: do not decide again
- Take these three rows in the same kit as 00569e30 of HDR_STLSTRING_1, or before it; the alias table maps the old names of 00568e70 / 00568f10 until 00569e30 is edited.
- VC7.1 finds the base members without `this->` (no two-phase lookup).
- desc lines: 00568e70 and 00568f10 keep their basis, only the symbol changes.

## Read or inferred
- Read: sources and binders.
- Inferred: no byte moves, the types are the same words.

STATUS: READY
