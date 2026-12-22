// SAL_CalcMacroFxGains(float fAzimuth, float fElevation, float fDistance, float fMacroFx, float* pfGains) -- GameCODA MacroFX: the near-field gain pair of a source
// Leaf: ?SAL_CalcMacroFxGains@@YAXMMMMPAM@Z
// Name (one source): GameCODA SDK SalMacroFx.obj (SalMacroFx.cpp) defines this symbol. The landed caller CSalSw3DVoice::CalcParams 0x00C54C10
//   already binds it. No symbol in Ego_r or FableWin. The tables are that object's statics itdTable, macroFXNearGain and macroFXFarGain; its
//   .rdata equals retail 0x012B9610..0x012BED78 in every byte.
// Retail-asm: 0x00C6BE89 fld dword ptr [esp] ; 0x00C6BE8C fistp dword ptr [esp+4] -- libpk FtoL via libpk/FtoL.h.
// TU: retail and the SDK object have 0x00C6BDC0 and 0x00C6BE60 in a row. The text stands in the file of 0x00C6BDC0, so the link has one
//   definition of each. Included below with no code of its own (Option S thin row, EXTRA_RULES).
#include "../src/compiled/00/c6/global_GetFrequencyTableEntry_00c6bdc0.cpp"
