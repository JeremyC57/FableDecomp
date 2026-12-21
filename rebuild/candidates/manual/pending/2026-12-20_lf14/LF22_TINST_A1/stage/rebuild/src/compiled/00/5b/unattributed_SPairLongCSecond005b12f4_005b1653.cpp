// public: __thiscall std::pair<class NUISystem::CComponent *const, struct std::pair<class CWideString, long>>::pair<class NUISystem::CComponent *const, struct std::pair<class CWideString, long>>(struct 
// Leaf: ??0?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@QAE@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B1653; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x005B204B (long>>>>::_M_create_node) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??0SPairLongCSecond_005b12f4@@QAE@ABU0@@Z.
// Model: the caller 0x005B204B's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#pragma optimize("s",on)
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
namespace NUISystem {
class CComponent;
}
template  std::pair<NUISystem::CComponent *const, std::pair<CWideString, long> >::pair<NUISystem::CComponent *const, std::pair<CWideString, long> >(std::pair<NUISystem::CComponent *const, std::pair<CWideString, long> > const &);
