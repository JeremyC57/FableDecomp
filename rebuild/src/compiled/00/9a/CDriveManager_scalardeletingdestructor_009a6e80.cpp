// CDriveManager::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the drive manager
// Leaf: ??_GCDriveManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A6E80: calls the destructor 0x009E4D90 (??1CDriveManager@@UAE@XZ), frees the object when bit 0 of
//   the flag is set (operator delete 0x00BFE9BC) and returns `this`; slot 0 of CDriveManager's vftable 0x0129AFF4.
// Name: FableWin.pdb ??_GCDriveManager@@UAEPAXI@Z (0x02F8A240; one PDB set; Ego_r has the ??_E twin at 0x00AF4B50, --fold-eg).
// HP37 (F567-2 unit 009a6610): was the free stand-in ?CDriveManager_scalar_deleting_destructor@@YIPAXPAVCDriveManager@@HI@Z (a row-local
//   CDriveManager view with a __fastcall wrapper). Now engine/CDriveManager.h's PATH class (Ego_r complete type), whose vftable and ??_G
//   VC7.1 emits in a translation unit that constructs the object (the landed 0x009A6B70 / MakeOne form); the base template's destructor
//   inline and empty (FABLE_RETAIL_SINGLETON_INLINE_DTOR) as 0x009A6B70, so the base ??_G copy this object also emits is 0x009A6B70's body.
#define FABLE_RETAIL_SINGLETON_INLINE_DTOR
#define FABLE_RETAIL_CDRIVEMANAGER_PATH
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CDriveManager.h"

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation unit that constructs the object; this
// helper is that construction, nothing more.
void* MakeOne_009a6e80()                                 // forces the vtable (and so the scalar deleting destructor) into the object; not part of the retail body
{
    return new CDriveManager;
}
