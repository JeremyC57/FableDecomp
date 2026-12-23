// CGenericList<CDeferredCommand>::~CGenericList() -- strmbase wxlist.h: no body of its own, tail jump to ~CBaseList 0x00CB1890
// Leaf: ??1?$CGenericList@VCDeferredCommand@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAEEA0, 5 bytes.
// Name: the vendor object ctlutil.obj (strmbase-dxsdk-sum2004) holds it; its callers are the unwind funclets of CCmdQueue's constructor and
//   destructor (0x0121723B, 0x01217246, 0x0121726B, 0x01217276), whose list member holds CDeferredCommand.
#include "engine/CBaseList.h"
class CDeferredCommand;
namespace {
// Fidelity: scaffolding, not retail. Names the implicit destructor so that this unit emits it (the form of the landed 0x00C3D0E0).
void DestroyList(CGenericList<CDeferredCommand>* list) { list->CGenericList<CDeferredCommand>::~CGenericList(); }
}
