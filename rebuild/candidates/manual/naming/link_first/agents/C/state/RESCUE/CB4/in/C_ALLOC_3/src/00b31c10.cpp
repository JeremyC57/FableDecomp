// std::vector::push_back(const CDebugScriptElement& x) -- STLport push_back of the camera's debug-script element vector: placement-copy at _M_finish when there is room, else _M_insert_overflow @ 0x00B31B10 (one element, at the end)
// Leaf: ?push_back@?$vector@UCDebugScriptElement@CEngineCamera@@V?$allocator@UCDebugScriptElement@CEngineCamera@@@std@@@std@@QAEXABUCDebugScriptElement@CEngineCamera@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B31C10, length 94 bytes, thiscall `ret 4`.
// Identity: the only caller is the landed CEngineCamera::ConsoleAddDebugScript 0x00B317A0 (call 0x00B31830), pushing one
//   CEngineCamera::CDebugScriptElement onto DebugScript (+0x208); the callee is the landed
//   std::vector<CEngineCamera::CDebugScriptElement>::_M_insert_overflow 0x00B31B10 (whose model this row shares).
//   Descriptive: no PDB symbol exists for this instantiation (the PDB name sets only hold CArray<CDebugScriptElement>'s ctor;
//   whether retail emitted CArray<T>::push_back or vector<T>::push_back is not decidable from the bytes). The catalog name
//   CRetailVector_SRecord32::PushBack and the manifest CScriptModuleTransitionBetweenPoints::OnInitLeaf were a shape name and
//   a propagation.
// Shape: STLport 4.6 `if (_M_finish != _M_end_of_storage._M_data) { _Construct(_M_finish, x); ++_M_finish; } else
//   _M_insert_overflow(_M_finish, x, __false_type(), 1, true);`. The element's C3DVector members have a user copy
//   constructor, so the placement copy is eight dword moves through esi (a POD element would be a `rep movsd`); the tag
//   temporary is homed in this function's dead argument slot (`lea edx,[esp+0Ch]` after the two `push 1`).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CEngineCamera {
public:
    struct CDebugScriptElement {                           // PDB sizeof 0x20
        C3DVector WorldPos;                                 // +0x00
        C3DVector LookVector;                               // +0x0C
        float     FOV;                                      // +0x18
        float     TimeToNextElement;                        // +0x1C
    };
};
template void std::vector<CEngineCamera::CDebugScriptElement>::push_back(const CEngineCamera::CDebugScriptElement&);
