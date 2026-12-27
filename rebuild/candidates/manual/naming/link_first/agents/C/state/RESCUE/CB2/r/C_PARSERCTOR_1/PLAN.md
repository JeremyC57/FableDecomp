C_PARSERCTOR_1 (waits for A's MAY lines: 00404720 = lib_string_parser.hpp 134 inline; 00471a09 = compiler-generated ??4CAnimationEntry, "no lines" in FableWin 019f9efb)
- 00404720 pick-any through the header's inline ctor (FABLE_RETAIL_CSTRINGPARSER_INLINE_CTOR); text here is still the strong one.
- 00ae8d50 (claimed A/ED4, main asks): header's ctor instead of its own strong one.
- 005dcf70 text ready (inc CAnimationSet.h, CAnimationEntry.h claimed); its copy of ??4CAnimationEntry is byte-equal to 00471a09 (comdat_cmp), clash only because that home is strong.
- 00471a09 e/00471a09.cpp: shared header, implicit operator=, selection 2, bytes same as HEAD (comdat_cmp).
- controls of 005dcf70 to run again after the size switches.
