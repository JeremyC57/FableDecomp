// NGraphicAppearance::CPrimitive::CPrimitive(EPrimitiveType, long) -- construct a graphic-appearance primitive: its type, an empty engine primitive handle and its bank index
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00642390, length 47 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 (vtable 0x01231710). Vtable 0x0122F598 = CEnginePrimitiveHandle
// (RTTI). Ego_r.pdb ??0CPrimitive@NGraphicAppearance@@QAE@W4EPrimitiveType@1@J@Z.
// Layout (Ego_r.pdb, 16 bytes): Type +0, PrimitiveHandle (CEnginePrimitiveHandle: vptr + data pointer) +4,
// BankIndex +0xc.
// Shape: Type stored after the handle's `lea` (init-list order with scheduling), the handle's inline
// constructor = base call + vtable + zeroed pointer, BankIndex last.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/007542b0/respell/00642390 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
// Leaf: ??0CPrimitive@NGraphicAppearance@@QAE@W4EPrimitiveType@1@J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NGRAPHICAPPEARANCE_PASS22_PRIMITIVETYPE
#define FABLE_RETAIL_NGRAPHICAPPEARANCE_CPRIMITIVE_EYEDRAW_PASS24
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/NGraphicAppearance_CPrimitive.h"
NGraphicAppearance::CPrimitive::CPrimitive(EPrimitiveType type,long bank_index)
    : Type(type), BankIndex(bank_index)
{
}
