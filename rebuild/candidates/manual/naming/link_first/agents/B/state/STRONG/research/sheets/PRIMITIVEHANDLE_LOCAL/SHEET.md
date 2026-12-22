# PRIMITIVEHANDLE_LOCAL: 23 local CEnginePrimitiveHandle models whose destructor releases nothing

Written by reading; since then every draft of src/ and equal/ (not one_line/) was compiled with one.py and every leaf is RELOCATION_MATCH (sheet PRIMITIVEHANDLE_LOCAL_2, section 3). READ = seen in objects, sources or retail bytes. INFERRED = to be confirmed by the first compile. Per row: rows.tsv.

## What is wrong today (READ)
- The models have no destructor, so the compiler makes one: 5 bytes, `jmp ~CBaseClass`. The handle's ??_G copy in the same objects (28 to 31 bytes) calls ~CBaseClass
  too. ??_G is a pick-any copy already, so this wrong code can be linked now, while 0041c4a0 is still strong. 0041b800 stands before the ??_G home 0041c500.
- Ten of the 23 models also have an extra virtual (v001 / Release). Their ??_7CEnginePrimitiveHandle copy has two slots, the second an undefined name; retail
  0122f598 has one slot (0041c500). The drafts drop the extra virtual. The same two-slot table is in 13 further landed rows, not drafted here:
  00442350 00485d30 004c5690 004dc9d2 004dd728 004de44d 004e160c 0079d110 00b1ffc0 00b32e90 00bbcf70 00bbdcb0 00bdfd80.

## The cure
src/ (edits.patch), after header.patch of sheet PRIMITIVEHANDLE_DTOR:
- 19 rows: the shared header with FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY. The four size units among them (004dc737 004dc991 004df14b 00651a7e) also take
  FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29, which forces the handle's constructor inline as their local models did.
- 4 rows: the one line `virtual ~CEnginePrimitiveHandle();` in the local model, because the leaf leans on it: 004c0050 0057cdb5 00b3a180 00bfbc80.
one_line.patch holds the one-line form for the other 19: take it for a row whose leaf moves. It needs no header change.
Mechanism READ: 0057cdb5 declares ~CTCHeroStats only; its object has ??_GCTCHeroStats calling the undefined ??1 and no copy of the destructor.

## What stays, and the better end state
- With the destructor declared only, ??_GCEnginePrimitiveHandle calls 0041c4a0: right behaviour, but about 28 bytes against 114 at its home 0041c500 (INFERRED).
- equal.patch (19 rows) gives the destructor its real body through existing opt-ins. READ in landed objects with these sets (speed 0054eac0, 0043a570; size 00652f0a,
  005b7049): ~CEnginePrimitiveHandle 93 bytes and ??_G 114 bytes, both equal to the homes. It needs no new opt-in, but brings a copy of 0041c4a0, so use it
  only once that home is pick-any. The same holds for the rows of PRIMITIVEHANDLE_DTOR part 3 whose object keeps a ??_G (00b012e0 00b1dfd0).

## Leaves, tests, thin rows (READ)
- No leaf calls the destructor: none of the 23 retail bodies has a call to 0041c4a0. After the edit, five objects call it from a copy of their own class's
  destructor or ??_G (column in rows.tsv); those copies skip the handle today.
- Tests: 15 define a class of that name for themselves, 8 do not. None includes the row source or uses FABLE_TEST_LINK_SUBJECT. No test edit.
- Thin rows: none; no source or test includes one of the 23.

## The 12 differing copies (twelve.tsv)
11 behave like the home (READ, disassembled). 00839940 does NOT: at the last release its copy calls Delete twice. Cause: FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_
RELEASE_ORIGINAL_SCOPES_PASS22 (the pointee deletes itself) with the default CIVCountedPointer::Release (which deletes too). The same double call is expanded in that
object's exit destructors of hit_pos and hit_dir (_$E2, _$E5); retail 01229fc0 calls Delete once. No other CIVCountedPointer Release or destructor copy in the 508 objects does it. Sheet
PRIMITIVEHANDLE_DTOR lists it as a local model; it is the shared header. INFERRED cure: define FABLE_RETAIL_CIVCOUNTEDPOINTER and _RELEASE_MEMBER, or the
destructor declared only. Drafted since, in sheet PRIMITIVEHANDLE_LOCAL_2.

## Risks
- Compile first: 00af0380 (656 bytes) and 00afb7c0 (1038), then 00953630 00b3a910 00b3aae0: their models hold a plain scalar where the shared handle holds an object.
  Retail's stores have the same shape there as in the object-member rows, so no move is expected (INFERRED).
- 0057cdb5: the one line should leave the leaf alone, but it is a 1007-byte size leaf; check it.
- 00b3a180 and 00b3aae0 also give CEngineInternalAttachedPrimitiveInfo an extra virtual Release (retail 012a1ab8 has one slot). Same fault, other class; untouched.

## STATUS
Drafts for 23 rows in src/, 19 fallbacks in one_line/, 19 end-state forms in equal/. All three patches dry-run clean on wt_coord. The 23 rows are the same at
the claiming commit. Compiled, not gated.
CHECKED AT 11b723c571e283829eec86ac9782dfb4a99f7f02
