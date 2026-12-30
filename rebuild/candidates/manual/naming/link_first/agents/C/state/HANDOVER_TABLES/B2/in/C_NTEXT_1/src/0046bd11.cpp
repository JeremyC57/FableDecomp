// std::uninitialized_fill_n<CMusicSetEntry*> -- copies one entry into n raw places
// Leaf: ??$uninitialized_fill_n@PAVCMusicSetEntry@@IV1@@std@@YIPAVCMusicSetEntry@@PAV1@IABV1@@Z
// Inline-budget: __uninitialized_fill_n is __forceinline (switch of the shared header) -- Fable.exe has it expanded; with plain inline the size unit calls it: 19 bytes instead of 32.
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types. Retail: Fable.exe (TLC, VC7.1) @ 0x0046BD11, 32 bytes.
// Flags: /Gr
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSoundDef.h"
#pragma optimize("s", on)

template CMusicSetEntry* FABLE_FASTCALL std::uninitialized_fill_n<CMusicSetEntry*, unsigned int, CMusicSetEntry>(CMusicSetEntry*, unsigned int, const CMusicSetEntry&);
