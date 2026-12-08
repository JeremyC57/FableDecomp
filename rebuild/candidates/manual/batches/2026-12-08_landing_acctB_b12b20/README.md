# B12B run-20 landing, 2026-12-08 (Account B): five rows

All five are RELOCATION_MATCH + test PASS under strict headers. Both pick-any checkers were run on each final vland object (PK_ALL_ /
PICKANY26_ files). The includer recheck is recorded in the follow-up commit.

- **0x007B6B10 CTCCrateStack::FillStacks**, 1 grade. Declaration opt-in FABLE_RETAIL_CTCCRATESTACK_FILLSTACKS. All copies EQ.
- **0x00914D80 CAIStateGroup_KidWanderNearKids::Update**, 13 grades. New opt-in CThingCompare_Nearest.h
  FABLE_RETAIL_CTHINGCOMPARE_NEAREST_AICREATURE_SIZE_BODY.
  - This is size-pragma scaffolding (EXTRA_RULES 2026-11-20 / 11-25). The owner row 0x0065DA97 sets the same pragmas in its own source, and
    the opt-in ends with `#pragma optimize("", on)`. It makes the pick-any operator()<CThingAICreature> copy EQ.
  - The existing BESTTHING_BODY opt-in (A-area CThingSearchTools.h, only included) is used as landed.
  - All copies EQ.
- **0x00B22F30 NParticleEngine::GFInterpolateArray<unsigned long>**, 1 grade. New opt-in FABLE_RETAIL_NPARTICLEENGINE_GFINTERPOLATE_ULONG.
  All copies EQ.
- **0x00968650 CAIStateGroup_TavernKeeper::GetBar**, 8 grades. FableWin 0x02C46630's else-arm shape. Declaration opt-in (one size assert pinned
  _AT).
  - Every leaf-called copy is EQ.
  - Two NEQ copies the leaf does not reference are both already in the link: the CIntelligentPointer<CThingObject> ctor (0x0065E133) and its
    `??_G` (0x0065D7BA). A COFF compare (bytes, relocs, COMDAT) finds them identical to landed 0x007B90F0's and 0x007BA550's copies (the `??_G`
    also to 0x007B8230 / 0x008FFDCE). So they are existing debt, not new bodies.
  - Both have `// Pick-any:` lines.
- **0x009F39A0 CSurface::CopyToMemory**, 3 grades. The catalog label `_global::CSurface_CopySurfaceData` is wrong; the proven name comes from
  Ego_r 0x00B476B0 and FableWin 0x030C7BC0 (the payload is keyed to it). Declaration opt-in FABLE_RETAIL_CSURFACE_COPYTOMEMORY.
  - The leaf-called Lock 0x009F33E0 is EQ.
  - The NEQ GetWidth / GetHeight copies (0x00415BD0 / 0x00415BF0) are not leaf-referenced and are identical to the landed sibling
    0x009F3B00's copies (COFF compare). They are existing debt, with `// Pick-any:` lines.
