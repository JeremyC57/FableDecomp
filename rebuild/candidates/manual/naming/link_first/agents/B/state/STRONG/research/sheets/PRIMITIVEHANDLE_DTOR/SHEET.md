# PRIMITIVEHANDLE_DTOR: ~CEnginePrimitiveHandle 0041c4a0 and its copies

Written by reading; since then every draft was compiled with one.py and every leaf is RELOCATION_MATCH (sheet PRIMITIVEHANDLE_LOCAL_2, section 3). READ = seen in objects, sources or retail bytes. INFERRED = follows from them, to be confirmed by the first compile.
Objects read: p9_b7/defobj (508 rows; a row outside that scan is not covered). Per row: rows.tsv. All definers: definers.tsv.

## Can 0041c4a0 stay strong? Yes, for the two tree rows (part 1)
- READ: retail _M_erase 004e35d4 calls ~pair 004dd728. Landed 005bbaf9 (erase of the same tree) does it with a local pair whose `~pair();` is declared only.
- READ: B7's trial with only the handle's destructor declared failed (~pair 8 bytes, _M_erase 55 instead of 53).
- INFERRED: with a row-local `template<> struct pair<const long, CEnginePrimitiveHandle>` whose destructor is declared only, neither row emits ~pair,
  ~CEnginePrimitiveHandle or the handle's ??_G. The symbol names stay. No header edit. Precedent for such a specialization: landed 005b12f4.
- The seven opt-ins that only shaped the destructor copies are gone from B7's drafts.
- (00839940, listed in definers.tsv as differing, calls Delete twice: see sheet PRIMITIVEHANDLE_LOCAL.)
- Limit: strong is only a stopover. 139 landed rows hold a COMDAT copy (definers.tsv: 53 equal, 63 differing, 23 wrong) and still meet the
  strong home in a full link (LNK2005).

## Why the ten copies differ
READ: none is a local model. All ten expand the DEFAULT destructor of engine/CEnginePrimitiveHandle.h (notify, then one release): 47 bytes in size mode,
60 in speed mode. The home is Clear() and then the member's own release: 93 bytes. Behaviour is the same, only the bytes differ.

## Cure
- Part 2, no header edit (0064e978 006507d5 006509f8 00650e98 00651b04 00652fa4): vector::resize(n) 00443f90 declared only, in 00652fa4 also erase(first, last)
  00440d70. INFERRED: the handle's constructor, vftable, ??_G and ??1 then leave these objects, and the wrong 40-byte resize copies with them.
  Precedent: landed size rows 0064ed4f 0064fdb4 006541d1 use the resize opt-in.
- 00652fa4 was the only user of FABLE_RETAIL_STLP_VECTOR_CENGINEPRIMITIVEHANDLE_SPEED_BODIES (READ: grep of src, tests, include); both header
  parts can be retired in a later header pass. Left in place here.
- Not cured, outside this question: 00651b04 keeps a 52-byte erase(first, last) (home 77). FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE would remove it too.
- Part 3, header.patch first (005bbba5 005bbcbe 00b012e0 00b1dfd0): new opt-in FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY. Other rows see no change.
  Declaring it for all includers was not chosen: rows where retail expands the destructor need the body.
  005bbcbe also takes the existing _COPY_DECL, as its sibling 005bbba5 does (its copies of _Construct and _M_create_node differ today for that reason).

## Part 4, before 0041c4a0 turns pick-any (no drafts)
READ: 23 further rows hold a 5-byte copy (`jmp ~CBaseClass`) from local models without a destructor body: it never releases the primitive. If the linker took
one, that would be wrong code; 0041b800 even precedes the home in address order. INFERRED cure: `virtual ~CEnginePrimitiveHandle();` in the local model.
0041b800 004c0050 004dc737 004dc991 004df14b 005482d0 00548350 0054f5c0 0057cdb5 00651a7e 0071afe0 0076e620 007ca830 00953630 00af0380 00afb7c0 00b1a640 00b3a180 00b3a910 00b3aae0 00bfbbc0 00bfbc80 00bfbd80
The other 53 differing copies: 41 are the default body (47 or 60 bytes) and behave like the home; the other 12 are judged in sheet PRIMITIVEHANDLE_LOCAL (00839940
deletes twice, 11 behave like the home).

## Risks
- First compile of each row: leaf bytes and relocations. Most at risk: 00652fa4 (4653 bytes, two callees no longer visible; three thin rows include it:
  00645292 0064546f 00643cda, re-check them) and 00651b04 (5126 bytes). The vectors are class members, so little should move (INFERRED).
- 005bbcbe: the leaf only calls _M_create_node, so _COPY_DECL should not touch it (INFERRED).
- Tests: none of the ten rows' tests includes the row source or names an object file (READ), so no test edit is drafted.

## STATUS
Drafts for 12 rows, header.patch, edits.patch (dry run on wt_coord clean). Compiled, not gated. Apply header.patch before part 3; parts 1 and 2 stand alone.
CHECKED AT 11b723c571e283829eec86ac9782dfb4a99f7f02
