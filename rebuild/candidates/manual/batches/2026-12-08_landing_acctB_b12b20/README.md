# B12B run-20 landing, 2026-12-08 (Account B): five rows

All five are RELOCATION_MATCH + test PASS under strict headers. Both pick-any checkers were run on each final vland object (PK_ALL_ /
PICKANY26_ files).
- **Includer recheck: all 117 PASS.** That is every includer of CAIStateGroup_TavernKeeper.h, CTCCrateStack.h, CThingCompare_Nearest.h and
  NParticleEngine_ParticleInterpolation.h, plus a seeded 40-row sample of CSurface.h's 471 includers (no `__LINE__` or assert text after its
  insertion). Under strict headers: 6 MATCH, 93 RELOCATION_MATCH, 18 HEADER_POLICY; the 18 PASS non-strict.
- **`__declspec(noinline)`:** 0x00914D80 uses the landed BESTTHING_BODY opt-in (21 landed users) and 0x009F39A0 the landed CSURFACE_LOCK_BODY
  opt-in (8 users). Both bodies carry it. That is an owner-listed inline control (EXTRA_RULES 2026-11-08, preference 3), and a shared-header
  noinline opt-in is established practice (GOTCHAS agentNF25b, GETSUBDEF_NOINLINE). These rows add none. The b1208 agent prompts that
  banned it outright were stricter than the rules.
- **Owner port queued** (T3, acctB_b12b20): 0x0065DA97 onto the size-pragma opt-in (nf184 pattern).
- **Bindings checked:**
  - FillStack and GetPBestThing<...> are in Ego_r and FableWin.
  - copy_if<_List_iterator...> is the STLport header spelling (EXTRA_RULES 2026-11-20: STL instances are descriptive-by-library).
  - The row-local IsCrateStackOfType / CThingFilter_IsChild are FableWin names.
- CSurface.h sample: 00b71880 00443cf0 009bef80 0041c9c0 0042ec7c 00417418 00b3bc90 00437840 0048fab6 00b63c00 0048e062 0042ebb6 00444e90 00b751f0 00f39a50 0043b570 00b891b0 00b54e30 00409b70 00437860 004375e0 00b640e0 0042df9e 00490494 0040c790 00439070 00494900 0048e0a2 00497b30 00445350 004167da 00415bf0 00b77370 00498490 0048e78e 00492381 004378d0 00437830 0041e6d3 00440730 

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
