// CThingComponentSet::~CThingComponentSet() -- compiler-generated: the destructor of the member Entries gives the block back with delete[] and clears the pointer and the size
// Leaf: ??1CThingComponentSet@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00450BA0, 26 bytes, thiscall. Callee: operator delete[] 0x00BFEB1C.
// Callers: ~CThingBaseDef 0x00454B4C on its member Components, and 0x00677360.
// Name: Ego_r.pdb and FableWin.pdb, definition_manager.obj.
// A compiler-generated destructor is pick-any; the function below makes VC7.1 write it here. Other objects hold equal copies (0x00676BE0).
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES
#include "fable_string.h"
#include "engine/CThingComponentSet.h"

namespace {
void UseSet() { CThingComponentSet set; }
typedef void (*FunctionPtr)();
FunctionPtr AddressOfUseSet() { return &UseSet; }
}
