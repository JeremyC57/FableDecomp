// std::map<CCharString, bool>::~map() -- STLport 4.6: clear, free the head node (the tree destructor, expanded)
// Leaf: ??1?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007ADD50.
// Identity: the script destructors 0x00D87AB0 and 0x00EA86C0 call it for a map<CCharString, bool>; its erase is 0x007ACC50.
// Form of the landed 0x004DF885. Was a stand-in named after its callee.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

void DestroyMap(std::map<CCharString, bool>* container) { container->~map(); }   // Fidelity: scaffolding, not retail: emits the implicit destructor
