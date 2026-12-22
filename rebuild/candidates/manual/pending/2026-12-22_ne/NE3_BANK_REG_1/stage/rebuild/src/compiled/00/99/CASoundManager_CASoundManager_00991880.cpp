// CASoundManager::~CASoundManager() -- sound manager base destructor: restore the CASoundManager vtable, destroy the bank map (each {key, CRegisteredBank} entry, then free the storage) and release the resource-bank counted pointer, then the CBaseClassNonCopyable base
// Leaf: ??1CASoundManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00991880, 104 bytes, thiscall, tail `jmp ??1CBaseClassNonCopyable@@MAE@XZ` (0x0099A300).
// Callees: ~CRegisteredBank 0x00992510 (element +4), free 0x00BFEA14 (STLport allocator), operator delete 0x00BFE9BC
//   (count block), ~CBaseClassNonCopyable 0x0099A300.
// Identity: stores vtable 0x0129A574 first (RTTI .?AVCASoundManager@@, bases CBaseClassNonCopyable : CBaseClass); callers are that vtable's slot-0 deleting destructor
//   0x009937B0 and the derived CSoundManagerLH destructor's tail jump 0x00A3EE43.
// Shape: an empty virtual destructor; the members' destructors run in reverse order: the bank map at +0x30 (STLport ~vector), then the counted resource bank at +0x28.
// Name (NE3, 2026-12-22): the bank record is the nested class CASoundManager::CRegisteredBank (public symbol of the Fable Anniversary 360 PDB, lib_sound_manager_base.cpp; the
//   landed 0x009919C0 has it), was the descriptive CSoundBankRecord; the row-local models go, engine/CASoundManager.h has the class.
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_SOUND_BANK_ASSIGN_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CASoundManager.h"

CASoundManager::~CASoundManager()
{
}
