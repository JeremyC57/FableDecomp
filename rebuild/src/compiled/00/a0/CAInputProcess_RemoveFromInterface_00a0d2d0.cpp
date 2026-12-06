// CAInputProcess::RemoveFromInterface() -- if attached to an input-process manager: Cleanup (virtual slot 3), leave the manager, clear the link
// Leaf: ?RemoveFromInterface@CAInputProcess@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0D2D0, 33 bytes: push esi ; mov esi,ecx ; mov eax,[esi+4] ; test eax,eax ; je R ; mov eax,[esi] ;
//   call [eax+0Ch] ; mov ecx,[esi+4] ; push esi ; call CInputProcessManager::RemoveInputProcess ; mov dword ptr [esi+4],0 ; R: pop esi ; ret
// Name: Ego_r.pdb + FableWin.pdb ?RemoveFromInterface@CAInputProcess@@QAEXXZ (NAME_FIXES_QUEUE land1123nf295); the landed CPlayer
//   UninitMode<X> binders (reloc_bindings.tsv witness 0x00633420) already bind it. Was ?RemoveFromInterface@CAInputProcess_Methods@@QAEXXZ
//   on a local alias with a made-up slot-3 name (OnRemovedFromInterface).
// Header route: the real class of engine/CAInputProcess.h (FABLE_RETAIL_INPUTPROCESS + the landed _REMOVEFROMINTERFACE declaration),
//   as the landed AddToInterface 0x00A0D2B0. Slot 3 is Cleanup (retail vftable 0x0129CA10 slot 3 = 0x00486370, FableWin.pdb
//   ?Cleanup@CAInputProcess@@UAEXXZ; the landed destructor 0x00A0D3D0 expands this body with the same call), declared by
//   FABLE_RETAIL_INPUTPROCESS_VTABLE (which needs _ADDTOINTERFACE and _INIT).
// Callee: ?RemoveInputProcess@CInputProcessManager@@IAEXAAVCAInputProcess@@@Z 0x00A0D780 (Ego_r.pdb, protected, by reference: the friend
//   opt-in FABLE_RETAIL_CINPUTPROCESSMANAGER_FRIEND_CAINPUTPROCESS; reloc_bindings.tsv binds it under 0x00A0D3D0). Was the stand-in
//   ?RemoveInputProcess@CInputProcessManagerCalls@@QAEXPAVCAInputProcess@@@Z.
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#define FABLE_RETAIL_CINPUTPROCESSMANAGER_FRIEND_CAINPUTPROCESS
#include "engine/CAInputProcess.h"
class CEnginePrimitivePrepareInfo;   // engine/CInputProcessManager.h names it undeclared (PreparePrimitivesForEngine); declared before the include
#include "engine/CInputProcessManager.h"

void CAInputProcess::RemoveFromInterface()
{
    if (PPlayerInterface) {
        Cleanup();
        PPlayerInterface->RemoveInputProcess(*this);
        PPlayerInterface = 0;
    }
}
