// std::__uninitialized_copy(CCountedPointer<CGuiVarTransferBase>* first, last, result, const __false_type&) -- the copy loop of the vector growth 0x00AF0FA0
// Leaf: ??$__uninitialized_copy@PAV?$CCountedPointer@VCGuiVarTransferBase@@@@PAV1@@std@@YIPAV?$CCountedPointer@VCGuiVarTransferBase@@@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x00AF0A60, `ret 8`: __fastcall, first ecx, last edx, result and the empty tag on the stack. The linker folded the
// instance of CCountedPointer<NParticleEngine::CParticleSystem> (callers 0x00AF0EF0, 0x00AF0F3B) onto it.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CGuiVarTransferBase;
namespace std {
typedef CCountedPointer<CGuiVarTransferBase> _Elem;
template _Elem* __fastcall __uninitialized_copy(_Elem*, _Elem*, _Elem*, const __false_type&);
}
