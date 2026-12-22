#ifndef FABLE_ENGINE_SALMACROFX_H
#define FABLE_ENGINE_SALMACROFX_H
// MacroFX (near-field effect) tables of the GameCODA SDK: SalMacroFx.obj (SalMacroFx.cpp). Names, types and sizes from the SDK's CodeView and symbol
// tables (one source, no PDB has them); the bytes are identical to retail's. In the SDK they are file statics. They are external here because
// their users 0x00C6BDC0 and 0x00C6BE60 are separate rows; `extern "C"` gives the SDK's own symbols.
extern "C" const unsigned char itdTable[61][31];                // 0x012B9610: interaural delay, 3-degree azimuth by 6-degree elevation steps
extern "C" const float macroFXNearGain[32][80];                 // 0x012B9D78
extern "C" const float macroFXFarGain[32][80];                  // 0x012BC578
#endif
