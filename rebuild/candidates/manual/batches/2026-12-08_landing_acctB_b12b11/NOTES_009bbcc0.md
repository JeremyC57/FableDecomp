# 0x009BBCC0 CPersistContext::TransferSubComponentLoadText (run 11, B12B) - RELOCATION_MATCH

## What made it match
1. The draft hung cl.exe (c0 TIMEOUT after 300 s; I killed my own orphan cl) and included a header that does not exist
   (engine/CPersistContext_TransferableSubComponentGenericType.h). I rebuilt it on the matched sibling 0x009BC120's
   configuration: CPARSEDITEM / CCHARSTRING / CSTRINGPARSER / CSTRINGPARSER_INLINE_CTOR / CPERSISTCONTEXT, strong in-TU bodies of
   CPersistContext(CStringParser&, ...) and CleanOutLine, and a row-local subcomponent interface with the PDB virtual spellings.
   That gave c1 DIFFER(1124v1106).
2. No GETASCHARARRAY_SELECT. Retail's inline parser ctor uses the ?: accessor, and CleanOutLine indexes `[eax+ecx]`. c2 was then
   structurally identical to retail apart from the stack frame (1140v1106, longer displacements).
3. Frame order is fixed by block weights, not declaration order: c3/c4 reordered the declarations and nothing moved. The non-'.'
   exit is `break`, not `return`. FableWin proves it: 0x02FEC385 jumps to the after-loop `found_something` test 0x02FEC4C9, after
   an assert that release drops. With `break`, the /FAs `_sym$` map equals retail (parser on top, name_length, context, sub_parser,
   text_end below the temps). The behaviour is the same, because found_something is already true there. c5: RELOCATION_MATCH.
   - Tool: fs/asm.py + fs/map.sh compile with /FAs (not a grade) and print the frame map. Of the probes x1-x7, only `break` moved it.

## Checks
- fg c5 RELOCATION_MATCH (5 grades: c1-c5; c0 was a TIMEOUT, not a grade). vland strict: `009bbcc0 RELOCATION_MATCH PASS`, no WARN / RELOC_.
- vt: 009bbcc0_test.cpp PASS. It is a self-contained model; the blanking-newline mutant fails it, checked natively.
- Pick-any (pickany_vs_retail.py): the ctor 0x009BADD0, CleanOutLine 0x009BB0D0, GetAsCharArray 0x00403A10, _List_base ctor/dtor
  0x00404690/0x004046B0, CStringParser(const CCharString&,..) 0x00404720 and ~CStringParser 0x004047A0 are all EQ. One copy reads NEQ:
  ??1?$list@VCStringParserCommentBoundaries..@@QAE@XZ against its folded binding 0x004046B0. Our copy is `E9 rel32`, retail's own
  ~list at 0x00404710 is `E9 9BFFFFFF` (jmp 0x004046B0), so it is EQ at its real address (the landed 0x009BBA40 notes the same).

## For the coordinator
- R3: CPersistContext(CStringParser&, ...) 0x009BADD0 and CleanOutLine 0x009BB0D0 are strong same-TU definitions in the row (EQ),
  as in the landed sibling 0x009BC120.
- No shared header exists for CPersistContext_TransferableSubComponentGenericType (Ego_r TPI class, size 4). The row declares the
  3-slot interface locally: Transfer(CPersistContext&), AreDefaultValsApplied(), and SetDefaulValsApplied(bool), which is the PDB
  spelling, typo included. A shared header would be a new file, which is not an add-only opt-in, so it is not mine to make.
- Header opt-ins: none. NAME_FIXES: none.

## Pick-any, the full pass (pkall.py)
- Every function COMDAT in the object, compared with relocations masked:
  - The copies with a retail address in reloc_bindings.tsv are EQ: ctor 0x009BADD0, CleanOutLine 0x009BB0D0, GetAsCharArray 0x00403A10,
    _List_base ctor/dtor 0x00404690/0x004046B0, CStringParser(const CCharString&,..) 0x00404720 and ~CStringParser 0x004047A0.
  - ~list is EQ at its real address, 0x00404710 (see above).
- The other NEQ lines pkall printed come from egor_pdb_names.tsv. Those are Ego_r.exe addresses, not retail ones: 0x00B0F7E0,
  0x00403E70, 0x00403F20, 0x00403F80 and 0x004037B0. They are not comparisons against Fable.exe.
- These copies have no retail address in the repo tables (NOADDR): ??8CCharString@@QBE_NPBD@Z, ??1CPersistContext, ??_GCStringParser,
  the CStringParser getters, SetAsSingleTransfer, PeekData, _List_base::clear and the allocator / alloc_proxy members.
