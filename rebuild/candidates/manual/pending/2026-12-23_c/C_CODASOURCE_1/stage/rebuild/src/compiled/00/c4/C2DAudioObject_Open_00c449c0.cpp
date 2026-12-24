// CCoda2DSource::Create(unsigned int ffCaps) -- create the source, clear the 2D parameters (reverb level 0 with C_CAPS_REVERB, else -10000), take a software
//   voice at once when no hardware voice fits and software voices are unlimited, then set up the speaker lists
// Leaf: ?Create@CCoda2DSource@@UAE_NI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C449C0, 178 bytes, thiscall `ret 4`, returns bool; slot 3 of the CCoda2DSource vftable 0x012B7B88.
// Name: GameCODA SDK 2.10, CODAApi.lib Coda2DSource.obj (one source, descriptive_names line); the 3D source's Create 0x00C41060 has the same voice block.
// Callees: CCodaSource::Create 0x00C42DD0, CSalContext::AllocateSw2DVoice 0x00C4D520, CCodaContext::SetError 0x00C3D090, Release (slot 4),
//   CCoda2DSource::CreateParams 0x00C448D0.
// Shape: the clear is the memset intrinsic, then the store of the first word through the same register; the level is an if/else.
#include <string.h>
#pragma intrinsic(memset)
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#define FABLE_RETAIL_CSALCONTEXT_ALLOCATE
#define FABLE_RETAIL_CCODA2DSOURCE_CREATEPARAMS
#include "engine/CCoda2DSource.h"
#include "engine/CCodaContext.h"
#include "engine/CSalPlatform.h"
#include "engine/CodaCaps.h"

bool CCoda2DSource::Create(unsigned int ffCaps)
{
    if (!CCodaSource::Create(ffCaps))
        return false;
    memset(&m_2D, 0, sizeof(m_2D));
    m_2D.fPan = 0.0f;
    m_2D.iDirectLevel = 0;
    if (ffCaps & C_CAPS_REVERB)
        m_2D.iReverbLevel = 0;
    else
        m_2D.iReverbLevel = -10000;
    if ((!g_SalCaps.HW2DVoice.nFreeVoices || (ffCaps & ~g_SalCaps.HW2DVoice.ffCaps)) && g_SalCaps.SW2DVoice.nFreeVoices == -1) {
        int error = CODA.GetSal().AllocateSw2DVoice(this, &m_pVoice);
        if (error) {
            CODA.SetError(error);
            Release();
            return false;
        }
        m_ffStatus |= 0x20000;
    }
    return CreateParams();
}
