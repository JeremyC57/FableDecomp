# 0x007B6B10 CTCCrateStack::FillStacks -- b1208 run 20 (B12B): RELOCATION_MATCH, 1 grade
What made it match: the old draft (343v333, physics pointer spilled to its own frame word) was a local model of every class. Rewritten
as FableWin.pdb 0x026E8A00 says (locals per Ego_d: crate_stacks, crate_stack, tc_crate_stack, tc_physics) on the shared headers:
PeekVillageMarkers().begin()/end() into std::copy_if with back_inserter and IsCrateStackOfType(type); both component pointers declared
in the loop body; GetTC<T> from the default CThing.h branch; one FillStack call with GFRandom(2, Get()->GetWorld().GetWorldSeed()) + 1,
GetPos(), GetRHSet().GetForward(). First grade RELOCATION_MATCH. (The GETTC_EXPANDED variant a2 was not graded: fg stops at the first match.)
Self-check: vt PASS; vland strict RELOCATION_MATCH PASS, no WARN / RELOC_ lines.
Pick-any: pass26 checker 5/5 bound copies EQ (list iterator base 0x0041C780, GFRandom 0x004CDAE0, LowerBound 0x0040F020 (leaf-referenced),
bitset test 0x00410DE0, HasTC 0x004118C0); pk_all: 3 EQ, the rest NOADDR (no retail address bound). No NEQ copy.
Header: new add-only opt-in FABLE_RETAIL_CTCCRATESTACK_FILLSTACKS on engine/CTCCrateStack.h (hdr/README.md).
Row-local: class IsCrateStackOfType (TU functor, no header; Ego_r struct 4 bytes long Type) and a declaration of Lionhead's std::copy_if
(no shared-header declaration; definition is landed row 0x007B7140's local model; vland shows no RELOC_NAME, so the spelling agrees).
