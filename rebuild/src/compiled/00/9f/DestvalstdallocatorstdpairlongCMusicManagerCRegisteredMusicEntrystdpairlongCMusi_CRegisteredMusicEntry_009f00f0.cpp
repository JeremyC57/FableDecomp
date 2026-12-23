// CCodeSectionManager::CDebugInfo::~CDebugInfo() -- the implicit destructor: LongName +4, then ShortName +0 (tail jump)
// Leaf: ??1CDebugInfo@CCodeSectionManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F00F0; unreferenced in retail (no call, no data).
// Identity: two CCharString members; it stands before 0x009F0110, the copy constructor of the same record (FableWin: ??0..ABU01 and ??1 for CDebugInfo).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCODESECTIONMANAGER_DEBUGINFO
#include "engine/CCodeSectionManager.h"
namespace {
// Fidelity: scaffolding, not retail: emits the implicit destructor (a template, one form with 0x009F0080).
template <class T> struct EmitDebugInfo { static void DestroyLocalInput(const T& other) { T input(other); } };
template struct EmitDebugInfo<CCodeSectionManager::CDebugInfo>;
}
