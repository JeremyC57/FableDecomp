// CClassFactory::CanAllocateClassInfo(bool) const -- the class factory's allocation gate; this build always allows it (`mov al,1 ; ret 4`)
// Leaf: ?CanAllocateClassInfo@CClassFactory@@QBE_N_N@Z
// Respell (agent BEH10, NAME_FIXES_QUEUE PRIORITY beh9; landing beh9_b3 ruling 2): was the placeholder ?M@C00a36f70@@QAE_NH@Z. Ego_r.pdb +
//   FableWin.pdb name sets; Ego_r.exe's ??2CThing@@KIPAXI_N@Z (0x004C9020) calls 0x00B76780 = this symbol (body mov al,1 / ret 4), and
//   CThingManager's RTTI base is CClassFactory, so CThing::operator new (0x004C7380) and CThing::Create (0x004CA1D0) call it through
//   CThing::GetPCurrentThingManager(). FableWin S_GPROC32 `CClassFactory::CanAllocateClassInfo` type bool (bool), not marked inline.
//   Public const thiscall (QBE). Model: engine/CClassFactory.h (below).
// R522-7 (agent BEH11): the class comes from engine/CClassFactory.h's retail branch + the new add-only opt-in
//   FABLE_RETAIL_CCLASSFACTORY_CANALLOCATECLASSINFO (declaration), not from a local class.
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_CANALLOCATECLASSINFO
#include "engine/CClassFactory.h"
bool CClassFactory::CanAllocateClassInfo(bool flag) const { return true; }
