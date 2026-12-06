#ifndef FABLE_ENGINE_CTEXTUREREPLACEMENTDEF_PASS29_H
#define FABLE_ENGINE_CTEXTUREREPLACEMENTDEF_PASS29_H
#ifdef FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "engine/CSubDefClassBase.h"
#include "engine/CArray.h"
#include "fable_string.h"
class CTextureReplacementDef : public CSubDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CTextureReplacementDef", -1); }
    class CEntry {
    public:
        long OriginalTexture;
        long NewTexture;
    };
    CArray<CEntry> Entries;
#ifdef FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29
    long GetNoEntries() const { return Entries.size(); }
    const CEntry& GetEntry(long index) const { return Entries[index]; }
#endif
#ifdef FABLE_RETAIL_CTEXTUREREPLACEMENTDEF_VIRTUAL_DECLS
    // Opt-in (wfh5 F-WN3A-1; unit 0x00454673 the implicit constructor + 0x004563AD the scalar deleting destructor): declarations only, no
    // layout change. The overrides retail's vftable 0x01233074 holds in slots 18 / 19 / 20 (rebuild/manifest/rtti-vtables-full.tsv:
    // Transfer 0x00469C2E, Copy 0x00456244, GetSizeofClass 0x00454690), in the
    // spellings of the pure virtuals of engine/CDefClassBase.h: each overrides a base virtual, no new slot. Without them the class is
    // abstract and VC7.1 cannot emit its vftable or its deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CTEXTUREREPLACEMENTDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x00456397 CTextureReplacementDef::Alloc): the static allocator ?Alloc@CTextureReplacementDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
#endif
#endif
