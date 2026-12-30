// CTCWillLightning::GetTargets(std::list<CCountedPointer<CLightningBeam> >&, long, CThing*, std::list<CThing*>&, float, float, float, bool) -- pick the lightning targets around a source thing (the player's targeted or override thing, else the living, lightningable, hostile creatures in range sorted nearest first) and either retarget every beam of the list at each new target or add one new beam per target up to the beam limit; each target is appended to the targeted list; true when any beam was set
// Leaf: ?GetTargets@CTCWillLightning@@AAE_NAAV?$list@V?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@V?$allocator@V?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@@std@@@std@@JPAVCThing@@AAV?$list@PAVCThing@@V?$allocator@PAVCThing@@@std@@@3@MMM_N@Z
// Inline-budget: `#pragma inline_depth(0)` around two statements of the new-beam arm -- retail CALLS GFRandom (0x004CDAE0) and
//   list<CCountedPointer<CLightningBeam> >::push_back (0x007A3870) there (0x007A12FA / 0x007A1310) while it EXPANDS GFRandom in the retarget
//   loop (0x007A11B9..0x007A11D8) and list<CThing*>::push_back in both arms, and expands vector<CThing*>::push_back at its first site
//   (0x007A0EFC calls _M_insert_overflow) but calls it at the second (0x007A0F20). c2 inline trace (tmp/inl, c2.dll 0x1078D1AA): the
//   new-beam sites sit at static frequency 0.536 (GFRandom c1 42 sc 47, CCountedPointer push_back c1 51 sc 57, list<CThing*> push_back c1 37
//   sc 41) and the first vector push_back at 0.199 (c1 39 sc 61, expanded in retail): no uniform /d2inlT<N> splits them (N > 61 and N <= 47).
//   Plain-C++ shapes traced first (18 variants, no grade spent): for / while / for(;;) / do-while / flag-condition target searches, `||` and
//   nested-if forms of the skip tests, if / else / continue forms of the two arms, both list size() spellings -- the new-beam sites only ever
//   took 0.536 or 0.0715 (retail's split needs 0.125 < f <= 0.158). The expression's sum is formed inside the region (`call ; add eax,
//   [edi+0DCh]`, as retail).
// Retail: Fable.exe (TLC, VC7.1 RTM) @ 0x007A0D90, 1517 bytes, `ret 20h`, 8-aligned ebp frame (the 8-byte CIntelligentPointer<CThing> and
//   CCountedPointer locals of the loops). Ego_r.pdb / FableWin.pdb ?GetTargets@CTCWillLightning@@AAE_NAAV?$list@..@std@@JPAVCThing@@AAV?$list@PAVCThing@@..@3@MMM_N@Z
//   (private); callers InitialiseBeams 0x007A16F0 and MakeRandomBeam 0x007A1870 (landed, same TU).
// Callees (each checked against retail with tmp/rel.py): CThing::GetPos 0x004C73D0, __ftol2 0x00BFEA70, CBaseIntelligentPointer ctor 0x00A01B10 /
//   GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / dtor 0x00A01C10, CVectorMap::LowerBound 0x0040F020 (GetTC<CTCTargetingBase>, interface 8),
//   CTCTargetingBase::GetPTargetedThing (vtable slot 33, +0x84), NTargeting::IsThingVulnerableToMeleeStrikesFromThing 0x007F59F0,
//   NCreatureMode::IsLightningable 0x0085FAA0 / IsUnderground 0x0085F120, CTCEnemy::AreThingsEnemies 0x0076D2F0, vector<CThing*>
//   _M_insert_overflow 0x00436AC0 / push_back 0x00436C80, CTCBase::GetThingSearchTools 0x00686D80 / GetWorld 0x00686A70,
//   CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase, vector<CThing*>, CFilter_Bind4<IsNot, IsNot, IsTargetable, In2DRange> >
//   0x007A3CA0 (same TU), std::sort<CThing**, CThingCompare_NearestToPos> 0x007A4260 (__fastcall), CWorld::GetWorldSeed 0x0049D810,
//   GFFloatRandom 0x004978A0, GFROR13 0x00497890, GFRandom 0x004CDAE0, malloc 0x00BFEA0E / free 0x00BFEA14, operator new 0x00BFEA1A,
//   CLightningBeam(CThing*, CThing*) 0x007A0630, CCountedPointer<CLightningBeam>(CLightningBeam*) 0x007A4210 / ~CCountedPointer 0x007A3200,
//   list<CCountedPointer<CLightningBeam> >::push_back 0x007A3870. Vtable CIntelligentPointer<CThing> 0x01238C6C.
// Shape: `float area = m_fAreaEffect;` copied first (the integer copy to the frame, 0x007A0D9E), the box from GetPos().ToC2DCoordI() (X then Y)
//   and (long)area; `else return false` when neither the override nor the targeted thing is alive (the one shared `xor al,al` exit);
//   the filters as GFFilter_Bind4 temporaries; CThing type 2 (the player creature) read through CClass::GetType; the CIntelligentPointer
//   member assignments through the ASSIGN opt-in (GetPItem then SetPItem); the counted pointer's ctor / dtor visible but called
//   (VISIBLE_CALLED_CTOR / _DTOR: retail calls the same-TU COMDATs).
// Layout: shared headers plus the chunk 2015 overlay (hdr/README.md): the retail CTCWillLightning class (CTCWILLLIGHTNING_CLASS), new
//   CThingFilter_IsTargetable / CFilter_Bind4 headers.
// TU: tc_will_lightning.cpp 1081-1268 (FableWin.pdb). InitialiseBeams 0x007A16F0 of the same file needs the body in sight, so both stand in the file of
//   0x007A16F0, which is included below with no code of its own (Option S).
#include "../src/compiled/00/7a/CTCWillLightning_InitialiseBeams_007a16f0.cpp"
