KW=dict(off=('CLEVELSCRIPTBASE','CDEFSTRINGTABLE','DEF_CLASS_BASE'),sep=SEP('namespace NScript { class CPersonalScript_EmptyScript; }'))
BUDGET='''// Inline-budget: /Og- with `#pragma optimize("g", on)` and /d2vol8 -- VC7.1's budget inliner, as in the landed 0x00CE15E0; without /d2vol8 this function has 791 bytes, without optimize 1679, with plain /O2 1019
// Inline-budget: __forceinline ~CPredicate_And of two terms -- expanded in the end of the predicate temporaries; Fable.exe calls ~CIsThingAlive 0x00E241B0 there; without it 983 bytes
// Inline-budget: CSpawnedFunc1 constructor specialised under inline_depth(0) -- its copy 0x004ABE90 and end 0x004AA840 of the by-value argument are calls; without it 1047 bytes
// Inline-budget: inline_depth(1) behind that constructor, then a declaration, then the reset -- ??_GCSpawnedFunc1 is compiled with this state and has the 40 bytes of 0x00EF8D00; with another state, or without the declaration, 30
// Inline-budget: inline_depth(0) at the three returns after the scripting wait -- the ends of object, marker5 and marker4 are calls there (0x007E74D0, 0x004AA840); without one of them 1148 to 1159 bytes'''
