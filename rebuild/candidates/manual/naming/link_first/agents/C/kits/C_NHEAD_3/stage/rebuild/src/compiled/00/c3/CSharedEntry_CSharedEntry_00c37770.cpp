// CSoundResource::CSoundResource(CResourceRegistry* registry, unsigned int number) -- nothing plays yet, peak and reference count zero; the sound puts itself into the registry's list
// Leaf: ??0CSoundResource@@QAE@PAVCResourceRegistry@@I@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37770, 46 bytes (+2 int3 padding), thiscall, `ret 8`.
// Names: descriptive (libpk has no PDB or RTTI). The class is CSoundResource, the item of the resource registry's sound list (libpk/CAmbientSoundList.h): registry +0,
//   playing event +4 (-1: none), number +8, peak +0xc, reference count +0x10.
// Caller: CResourceRegistry::AcquireSound 0x00C2A3D0 (`new`, 20 bytes). The catalog label CWStringParser::Init is propagated (the real Init is 0x00A0C8E0, landed).
// Callee: Add of the list of the sounds (registry +0x38), virtual slot 9 (+0x24).
// Shape: the member initialisers (number and the shared zero register first, then registry and the -1 around the list address), then the virtual call with `this` pushed.
#define FABLE_RETAIL_CSOUNDRESOURCE_MEMBERS
#include "libpk/CResourceRegistry.h"

CSoundResource::CSoundResource(CResourceRegistry* registry, unsigned int number)
    : m_pRegistry(registry), m_voice(-1), m_number(number), Peak(0.0f), m_refCount(0)
{
    registry->m_sounds.Add(this);
}
