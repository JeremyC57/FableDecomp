// CSalOpenAL::CheckError() -- read the AL error (GetError, expanded in line) and translate it: AL_NO_ERROR -> C_OK, AL_OUT_OF_MEMORY -> C_ERR_OUTOFMEMORY, anything else -> C_ERR_NORESOURCES
// Leaf: ?CheckError@CSalOpenAL@@QAEHXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4DBE0, 85 bytes, thiscall, plain ret. Seven retail call sites: 0x00C4DC40 (2), 0x00C4DE00, 0x00C4E1B0, 0x00C72930, 0x00C72A40, 0x00C72C40.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALBuffer.obj ?CheckError@CSalOpenAL@@QAEHXZ (an SDK header inline emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (85 bytes both, 27 / 27 instructions, 0 structural differences,
//   1 layout-only difference). No PDB set names it. Was the stand-in ?CheckError@CAudioContext@@QAEJXZ on a row-local platform
//   model (NFB33 run buf).
// Callees: the header inlines GetError ("alGetError" 0x012B87E8, slot +0xE0; resolved through ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 when m_bRouter (+0x104) is set, else kernel32 GetProcAddress
//   (IAT 0x0143FE44) on the module handle +4) and EnumToCRESULT, both
//   expanded in line.
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_CHECKERROR_OUTOFLINE of NFB33 run buf turns B's inline CheckError into a declaration for this row), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_CHECKERROR_OUTOFLINE
#include "engine/CSalOpenALVoice.h"

int CSalOpenAL::CheckError()
{
    return EnumToCRESULT(GetError());
}
