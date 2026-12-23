// CCodeSectionManager::CSectionDesc::~CSectionDesc() -- the implicit destructor: LongName +4, then ShortName +0 (tail jump)
// Leaf: ??1CSectionDesc@CCodeSectionManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F0080; unreferenced in retail (no call, no data).
// Identity: two CCharString members; it stands before 0x009F00A0, the assignment of the same record (both PDBs: ??4 for CSectionDesc only).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#include "engine/CCodeSectionManager.h"
namespace {
// Fidelity: scaffolding, not retail: emits the implicit destructor (a template, as CSectionDesc is private).
template <class T> struct EmitSectionDesc { static void DestroyLocalInput(const T& other) { T input(other); } };
template struct EmitSectionDesc<CCodeSectionManager::CSectionDesc>;
}
