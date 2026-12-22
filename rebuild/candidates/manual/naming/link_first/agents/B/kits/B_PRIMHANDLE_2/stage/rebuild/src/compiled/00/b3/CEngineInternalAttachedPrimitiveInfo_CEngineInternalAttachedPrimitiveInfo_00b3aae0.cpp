// Leaf: ??0CEngineInternalAttachedPrimitiveInfo@@QAE@XZ
// CEngineInternalAttachedPrimitiveInfo::CEngineInternalAttachedPrimitiveInfo() -- base, this vtable, an empty primitive handle
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B3AAE0, length 43 bytes (+ int3 padding).
// Callees: CBaseClass::CBaseClass() @ 0x0099A2D0 twice (on this, then on the handle member at +0x4).
// Vtables: 0x012A1AB8 CEngineInternalAttachedPrimitiveInfo, 0x0122F598 CEnginePrimitiveHandle
// (rtti-vtables.tsv). The manifest's "CAIStateGroup_SummonerCharge" label is propagated.
// Shape: the member CEnginePrimitiveHandle (vptr + a primitive pointer zeroed by its inline
// constructor) sits at +0x4; the member's address is formed into edi before this class's vtable
// store, the handle's base call, vtable and null store follow in init order.
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0

// The shared handle in place of a local model without a destructor body: that model left a copy of ~CEnginePrimitiveHandle 0x0041C4A0 here that released nothing.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/CEnginePrimitiveHandle.h"

class CEngineInternalAttachedPrimitiveInfo : public CBaseClass { public:                // own vtable 0x012A1AB8, one slot
    CEnginePrimitiveHandle Handle;              // +0x04
    CEngineInternalAttachedPrimitiveInfo();
    virtual ~CEngineInternalAttachedPrimitiveInfo();   // 0x00B3AB10
};

CEngineInternalAttachedPrimitiveInfo::CEngineInternalAttachedPrimitiveInfo()
    : CBaseClass(), Handle()
{
}