# 00c780c0 NOTES (B12B run 16)
Identity: ?UpdateDiffusion@CFloatReverbParameterTranslator@@AAEXPAVCFloatReverbParameters@@PAVCHLRvbParams@@@Z (SDK name, bound by the
landed Translate 0x00C783F0; NF99 sdk_exact). Writes m_ShortReverb.m_aShortRvb[i].m_afInputGain[0/1] and m_LongReverb.m_aLongRvb[0/1]
.m_fInputGain/.m_fCrossfeedGain from m_fDiffusion (+0x34) and m_fDensity (+0x38). Table 0x012BF158 {1,-1},{-1,1},{1,1},{-1,-1} only used here.
Lessons (hand445): plain `for (i<4)` over [i][0]/[i][1] unrolls fully; step-2 loop shares IVs; retail has 4 IVs (edi table ptr, eax =
8i+4 counter+index, edx/esi store ptrs).

## Run 16 (B12B): parked after 11 grades -- best DIFFER(113v133) v/b6.cpp (copied to differ/)
- SDK form on shared headers (FLOATREVERB_CREATE + TRANSLATE opt-ins), extern "C" const float sc_fDefaultShortReverbInputGain[4][2]
  (0x012BF158; DESCRIPTIVE name in the style of its neighbours _sc_fDefaultLongReverbInputDelay 0x012BF138 /
  _sc_fDefaultShortReverbInputDelay 0x012BF178, same data block; only xref is this row). A static const table gets constant-folded (b1-b3).
- `for (i < 4)` (unsigned or int, [i][j] or flat [2i]/[2i+1]) is fully unrolled (197v133: b4 b5 b7 b8); do-while stays rolled (b6 b9 b10:
  113v133) but merges IVs (2 instead of retail's 4) and VC reorders the second product to table*diffusion*density (retail density,
  diffusion, table), even when written table*(density*diffusion) (b10).
- Retail IV reading: eax = 4*j with j = 1,3,5,7 (cmp 24h after +8) indexes table[j]; edi walks table[j-1]; edx/esi = the two
  m_afInputGain stores. Untested next ideas: two counters (i for modules, j += 2 for the table) in one for/do; inner j-loop over the
  two gains (fully unrolled inner, rolled outer); FableWin has no SDK code (vendor lib), CODAApiDbg CodeView (pass 22 had it: locals/
  statement order) would settle the spelling -- ask the coordinator whether that hand-back's CodeView dump exists.
