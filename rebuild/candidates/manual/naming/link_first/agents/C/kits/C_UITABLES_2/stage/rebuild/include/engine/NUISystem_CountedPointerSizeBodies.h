#ifndef FABLE_ENGINE_NUISYSTEM_COUNTEDPOINTERSIZEBODIES_H
#define FABLE_ENGINE_NUISYSTEM_COUNTEDPOINTERSIZEBODIES_H
// Scaffolding of the UI class-table kits: ReleaseData and ~CCountedPointer of CCountedPointer<NUISystem::CAction> in the size state. Fable.exe holds each once, size-shaped:
//   0x00429160 (ReleaseData, 44 bytes) and 0x00429B72 (the destructor, `jmp ReleaseData`, 5 bytes). A UI row expands them in speed-shaped code (list clear 0x005356A0),
//   and its object also holds pick-any copies of them. VC7.1 gives every template member the state at the end of the file, so one state cannot give both shapes; an explicit
//   specialization takes the state at its own place. The texts are those of engine/CTCInventoryQuests.h (FABLE_RETAIL_QUEST_UI_SIZE_OWNERS_PASS33), which a file may include
//   as well: with that switch this header adds nothing. The same two for NUISystem::CComponent are in engine/CCountedPointer.h, FABLE_RETAIL_COMPONENT_COUNTED_POINTER_OWNERS_PASS32.
//   Off by default. Include it after the class's header and before the first use of the pointer.
#include "engine/CCountedPointer.h"
#if defined(FABLE_RETAIL_CCOUNTEDPOINTER_NUISYSTEM_CACTION_SIZE_BODIES) && !defined(FABLE_RETAIL_QUEST_UI_SIZE_OWNERS_PASS33)
#ifndef FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#error FABLE_RETAIL_CCOUNTEDPOINTER_NUISYSTEM_CACTION_SIZE_BODIES needs FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#endif
namespace NUISystem { class CAction; }
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline void CCountedPointer<NUISystem::CAction>::ReleaseData()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
template<> inline CCountedPointer<NUISystem::CAction>::~CCountedPointer() { ReleaseData(); }
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif
#endif // FABLE_ENGINE_NUISYSTEM_COUNTEDPOINTERSIZEBODIES_H
