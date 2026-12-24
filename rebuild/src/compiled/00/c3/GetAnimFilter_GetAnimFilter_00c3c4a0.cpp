// CSalBufferBase::GetDesc() const -- the description of the buffer
// Leaf: ?GetDesc@CSalBufferBase@@QBEABU_CBUFFERDESC@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C4A0, 4 bytes (`lea eax,[ecx+10h] ; ret`).
// Name: GameCODA SDK 2.10: CODAApi.lib calls this name where Fable.exe calls 0x00C3C4A0 (for example in CCodaSource::CanPlayBuffer 0x00C43D30; one source,
//   descriptive_names line). The manifest's GetAnimFilter is a label that was passed on between equal bodies.
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#include "engine/CSalBuffer.h"

const _CBUFFERDESC& CSalBufferBase::GetDesc() const
{
    return m_Desc;
}
