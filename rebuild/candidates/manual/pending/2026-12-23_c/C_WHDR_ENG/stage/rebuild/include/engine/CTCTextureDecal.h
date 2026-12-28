#ifndef FABLE_ENGINE_CTCTEXTUREDECAL_H
#define FABLE_ENGINE_CTCTEXTUREDECAL_H
#ifdef FABLE_RETAIL_CTCTEXTUREDECAL
// New shared header (row 0x0070A490): Ego_r.pdb layout (retail list 4 bytes, vector 12), names and access from Ego_r.pdb and FableWin.pdb.
// CEntry's members are not in the PDB; its constructor is FableWin.pdb ??0CEntry@CTCTextureDecal@@QAE@JJAAVCCompositeBlendDesc@@@Z.
// Needs FABLE_RETAIL_CTCBASE, _STLP_LIST and _STLP_VECTOR.
#include "engine/CTCBase.h"
#include "engine/CCompositeBlendDesc.h"
#include "stlport/fable_containers.h"
class CEngineTextureDecal;
#ifdef FABLE_RETAIL_VT_CTCTEXTUREDECAL
class CCharString; enum ETCInterfaceType;
#endif
class CTCTextureDecal : public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCTEXTUREDECAL
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCTextureDecal(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
#endif
public:
    class CEntry {
    public:
        long AllocEntryID;                             // +0x00
        long OriginalTextureIndex;                     // +0x04
        CCompositeBlendDesc Blend;                     // +0x08
        CEntry(long alloc_entry_id, long original_texture_index, CCompositeBlendDesc& blend)
            : AllocEntryID(alloc_entry_id), OriginalTextureIndex(original_texture_index), Blend(blend) { }
    };
    long AddDecal(long original_texture_index, CCompositeBlendDesc& blend);   // 0x0070A490
    void ChangeDecal(long alloc_entry_id, CCompositeBlendDesc& blend);
    void DeleteDecal(long alloc_entry_id);
#ifdef FABLE_RETAIL_CTCTEXTUREDECAL_PEEKENGINEDECALS
    // Opt-in (row 0x0070A570; caller 0x004BD6E0): Ego_r.pdb and FableWin.pdb ?PeekEngineDecals@CTCTextureDecal@@QAEABV?$vector@VCEngineTextureDecal@@..@std@@XZ.
    const std::vector<CEngineTextureDecal>& PeekEngineDecals();              // 0x0070A570
#endif
private:
    std::list<CEntry> Decals;                          // +0x0c
    std::vector<CEngineTextureDecal> EngineDecals;     // +0x10
    long CurrentAllocEntryID;                          // +0x1c
    bool Dirty;                                        // +0x20
};
FABLE_STATIC_ASSERT_AT(30, sizeof(CTCTextureDecal::CEntry) == 0x18);
FABLE_STATIC_ASSERT_AT(31, sizeof(CTCTextureDecal) == 0x24);
#endif
#endif // FABLE_ENGINE_CTCTEXTUREDECAL_H
