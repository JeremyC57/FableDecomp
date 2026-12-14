// ~vector<T>: destroy every element through its vtable slot 0 (flag arg 0, stride 8),
// then release the block. __fastcall this=ecx, no args.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00440c40 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CEnginePrimitiveHandle.h"
#include "stlport/fable_containers.h"

template std::vector<CEnginePrimitiveHandle>::~vector();
