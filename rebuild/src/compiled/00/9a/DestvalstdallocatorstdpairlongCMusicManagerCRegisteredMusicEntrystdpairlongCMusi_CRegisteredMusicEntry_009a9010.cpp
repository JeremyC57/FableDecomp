// std::pair<const CCharString, CCharString>::~pair() -- the implicit destructor: second, then first (tail jump)
// Leaf: ??1?$pair@$$CBVCCharString@@V1@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009A9010; unreferenced in retail (no call, no data).
// Identity: two CCharString members; it stands in the bank file object among the members of its string map; 0x009AA470 (_Destroy) and
//   0x009AA570 (_Construct) are the same pair's. The key is const as in FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
typedef std::pair<const CCharString, CCharString> Value;
namespace {
// Fidelity: scaffolding, not retail: emits the implicit destructor.
void DestroyLocalInput(const Value& other) { Value input(other); }
}
