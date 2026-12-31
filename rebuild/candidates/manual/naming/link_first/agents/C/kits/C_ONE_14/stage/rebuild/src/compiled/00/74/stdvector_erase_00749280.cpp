// std::vector<std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus>>::erase(iterator first, iterator last) -- STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, destroy each vacated element, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@U?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@@2@@std@@QAEPAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@2@PAU32@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00749280, 76 bytes, thiscall, `ret 8`, returns first.
// Identity (proven): only caller CTCStealth::UpdateDangerInfo 0x00747C70 erases [remove_if result, end) of the vector at this+0x38 = Ego_r.pdb CTCStealth::DangerThings (vector<pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus> >, PDB +56); FableWin.pdb names the same element in ?_Move / _Remove_if<CDeadDangerThing> COMDATs; stride 0x10 and the pair's implicit destructor = the intelligent pointer's base destructor.
// Callees: std::__copy 0x00748AF0 (landed as the 16-byte {intelligent thing pointer, 8-byte record} __copy), CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (the pair's implicit destructor).
// Shape (family K020, representative 0x00749280): STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first,
//   _TrivialAss()); _Destroy(__i, _M_finish); _M_finish = __i; return __first;` -- __copy is the /Gr `__fastcall` out-of-line
//   template (last in ecx, finish in edx; first, the tag reference in a dead argument slot and `(ptrdiff_t*)0` on the stack),
//   then the __destroy_aux loop of direct destructor calls (0x10-byte stride). The landed H009 erase 0x00AD7C20 model.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
#include "engine/CTCStealth.h"
#include "stlport/fable_containers.h"
typedef std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus> DangerThing;
template DangerThing* std::vector<DangerThing>::erase(DangerThing*, DangerThing*);
