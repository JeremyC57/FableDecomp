// CWADBank::CWADBank() -- compiler-made: the constructor of CBankFileAsync, then the class table
// Leaf: ??0CWADBank@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0050B420, 18 bytes; stores the class table 0x012442DC.
// Name: FableWin.pdb and Ego_d.pdb.
// Form: Ego_r.pdb and FableWin.pdb mark the constructor and the destructor as compiler-made (type records), so the class declares neither.
// Callee: CBankFileAsync's constructor 0x009D5F80.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#include "fable_string.h"
#include "engine/CWADBank.h"

namespace {
// Scaffolding, not retail: MakeOne makes the class table and the deleting destructor 0x0050F070 with the destructor expanded, as retail has them. Never called.
void* MakeOne() { return new CWADBank; }
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CWADBank; }
#pragma inline_depth()
}
