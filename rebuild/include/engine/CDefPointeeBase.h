#ifndef FABLE_ENGINE_CDEFPOINTEEBASE_H
#define FABLE_ENGINE_CDEFPOINTEEBASE_H
// Retail layout (hand-written; no Ego_r layout row: the class adds no members). RTTI: CDefPointeeBase : CResource.
// Vtable 0x01230BA0: slot 0 scalar deleting dtor 0x0042D9A0, slots 1-9 inherited from CResource unchanged.
// Only the FABLE_RETAIL_DEF_CLASS_BASE opt-in uses it (included by engine/CDefClassBase.h). The dtor is inline: 0x0042D9A0
// stores this vtable and calls ~CResource 0x009FC550; only FableWin.pdb (debug) has ??1CDefPointeeBase@@UAE@XZ.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CResource.h"

class CDefPointeeBase : public CResource {
public:
#ifdef FABLE_RETAIL_CDEFPOINTEEBASE_INLINE_COPY_PASS33
    CDefPointeeBase() {}
    CDefPointeeBase(const CDefPointeeBase& other);
#endif
#ifdef FABLE_RETAIL_DEFINITION_ORIGINAL_USER_CONSTRUCTORS_PASS22
    // Both original PDBs: user default constructor attr0x3.
    CDefPointeeBase();
#endif
    virtual ~CDefPointeeBase() { }                                       // slot 0  0x0042D9A0 (scalar deleting; inline dtor)
};
#ifdef FABLE_RETAIL_CDEFPOINTEEBASE_INLINE_COPY_PASS33
// 0046644C calls the original resource copy, 0046649A, directly.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
FABLE_FORCEINLINE CDefPointeeBase::CDefPointeeBase(const CDefPointeeBase& other) : CResource(other) {}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
FABLE_STATIC_ASSERT_AT(15, sizeof(CDefPointeeBase) == 0x1c);

#endif // FABLE_ENGINE_CDEFPOINTEEBASE_H
