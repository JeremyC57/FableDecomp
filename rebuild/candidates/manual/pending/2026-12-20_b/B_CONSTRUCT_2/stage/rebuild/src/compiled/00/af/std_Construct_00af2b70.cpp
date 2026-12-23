// std::_Construct<T, T>(T*, const T&), T = std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo> -- STLport 4.6 _construct.h: null-tested placement copy of a registered particle component: key, allocator, type, GUI name
// Leaf: ??$_Construct@U?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF2B70, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same pair (0x00AF2BA0, 0x00AF2C00).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
namespace NParticleEngine {
class CPSCBase;
enum EPSCType { PSC_TYPE_NONE };                            // the enumerators are not recovered
class CRegisteredPSCInfo {                                  // Ego_r.pdb, 12 bytes
public:
    CPSCBase* (__fastcall *AllocFunc)();                    // +0x00
    EPSCType    ComponentType;                              // +0x04
    CCharString GUIName;                                    // +0x08
};
}
typedef std::pair<CCharString, NParticleEngine::CRegisteredPSCInfo> Value;
template void __fastcall std::_Construct(Value*, const Value&);
