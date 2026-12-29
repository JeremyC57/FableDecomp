// CSoundResource::DropFinishedVoice() -- forget the playing event once it has played out: a zero state and a position at or past 1.0 clear the handle to -1
// Leaf: ?DropFinishedVoice@CSoundResource@@QAEXXZ
// Names: descriptive (libpk has no PDB or RTTI). The class is CSoundResource, the item of the resource registry's sound list (libpk/CAmbientSoundList.h): registry +0,
//   playing event +4 (-1: none), number +8, peak +0xc, reference count +0x10.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C377F0, 69 bytes (+ int3 padding), __fastcall, plain `ret`.
// Callers: Update 0x00C37840 and the destructor 0x00C37930, first thing. The manifest's "Fastcall_PlayerActivityCheck" is propagated.
// Callees: GetEventManager 0x00C377E0 and CSoundEventManager::EventGetPosition (slot 28, +0x70: the position from 0 to 1, the state through the reference). Float 1.0f @ 0x0122DED8.
// Shape: the handle is read once into edi; the state word is the `push ecx` frame word; the float result stays on the
//   x87 stack across the state test (`fstp st(0)` on the non-zero arm), `>= 1.0f` is `fcomp ; test ah,1 ; jne`.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDRESOURCE_MEMBERS
#include "libpk/CSoundEventManager.h"
#include "libpk/CAmbientSoundList.h"

void CSoundResource::DropFinishedVoice()
{
    long voice = m_voice;
    if (voice != -1) {
        int state;
        float position = GetEventManager()->EventGetPosition(voice, state);
        if (state == 0 && position >= 1.0f)
            m_voice = -1;
    }
}
