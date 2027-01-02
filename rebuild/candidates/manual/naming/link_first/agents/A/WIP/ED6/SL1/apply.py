import glob,re; W=__import__('os').environ['W']+'/rebuild/'
h=W+'include/engine/NAnimationEvents_CManager.h'; s=open(h).read(); a="class CManager {\npublic:\n"; assert s.count(a)==1
s=s.replace(a,a+"""#ifdef FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_CONSTRUCTOR
    // Opt-in (row 0x006FAA90 InitialiseManagers, which has it inline twice): FableWin.pdb ??0CManager@NAnimationEvents@@QAE@ABVCMeshDataBank@@ABVCWideString@@_N@Z.
    // Needs the full layout (FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29) and the virtual GetEvents (FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33).
    CManager(const CMeshDataBank& bank, const CWideString& event_symbols_path, bool use_embedded_events)
        : MeshDataBank(&bank), DifferentToSavedCopy(false), UseEmbeddedEvents(use_embedded_events)
    {
        EventSymbolMap.LoadFromFile(event_symbols_path);
    }
#endif
"""); open(h,'w').write(s)
f=glob.glob(W+'src/compiled/00/6f/*_006faa90.cpp')[0]; s=open(f).read(); i=s.index("void* __cdecl operator new(unsigned int size);"); j=s.index("void __fastcall InitialiseManagers(")
s=s[:i]+"""#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY              // only declared: Reset<NAnimationEvents::CManager> is 0x006FD460
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29                 // the layout behind EventSymbolMap
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33             // the virtual GetEvents, the only slot of table 0x01264974 (0x006F9BB0)
#define FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_CONSTRUCTOR
#define FABLE_RETAIL_NANIMATIONEVENTS_EVENTMANAGERS_INLINE        // PGameEventManager 0x013BABB4, PSoundEventManager 0x013BABBC
#include "fable_string.h"
#include "engine/NAnimationEvents_CManager.h"

void* __cdecl operator new(unsigned int size);            // 0x00BFEA1A

namespace NResourceDirectoryNames {
CWideString __fastcall GetDefDir();                       // 0x0041A080
}

namespace NAnimationEvents {
"""+s[j:]; open(f,'w').write(s)
