// CASoundManager::CASoundManager(const CSoundManagerInit& init, bool exclusive) -- copies the settings of the init block and the inverse of its scale, switches sound, music and atmosphere on, then makes the resource bank and sets its memory limit
// Leaf: ??0CASoundManager@@QAE@ABUCSoundManagerInit@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00991910, 173 bytes.
// Name: the class is in the RTTI of Fable.exe; no PDB has the sound module (Ego_r.pdb, FableWin.pdb and Ego_d.pdb searched). The names of members and arguments are descriptive, as in engine/CASoundManager.h.
// Caller: the constructor of the derived manager, 0x00A3EF00.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0, operator new 0x00BFEA1A, CResourceBank::CResourceBank 0x009FC5F0, CCountedPointer<CResourceBank>::Reset 0x00992170,
//   CResourceList::SetMaximumMemory 0x009FC520.
// Class table: 0x0129A574, 54 slots; the compiler adds a copy of the deleting destructor 0x009937B0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_CTOR
#define FABLE_RETAIL_CRESOURCELIST_SETRESOURCEUNLOADDELAY
#define FABLE_RETAIL_CRESOURCE_SET_MAXIMUM_PASS33
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SETTINGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CASOUNDMANAGER_CTOR
#include "engine/CResourceBank.h"
#include "engine/CSoundManagerInit.h"
#include "engine/CASoundManager.h"

CASoundManager::CASoundManager(const CSoundManagerInit& init, bool exclusive)
    : Setting08(init.Setting08), Setting0C(init.Setting0C), Scale(init.Scale), InverseScale(1.0f / init.Scale), Setting04(init.Setting04), EmitterLimit(init.MaxEmitters),
      Volume(1.0f), ExclusiveMode(exclusive), SoundEnabled(true), MusicEnabled(true), AtmosEnabled(true)
{
    ResourceBank.Reset(new CResourceBank);
    ResourceBank->GetResourceList().SetMaximumMemory(init.ResourceMemory);
    ResourceBank->GetResourceList().SetResourceUnloadDelay(0);
}
