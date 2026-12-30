// Leaf: ??_GCObject@CLevelLoader@@QAEPAXI@Z
// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELLOADER
#define FABLE_RETAIL_STLP_NAMES_DTOR
#include "engine/CLevelLoader.h"
void __cdecl operator delete(void* p);                  // 0x00BFE9BC
namespace { void DeleteLevelLoaderObject(CLevelLoader::CObject* object) { delete object; } }   // makes VC7.1 emit the compiler's function; not a row
