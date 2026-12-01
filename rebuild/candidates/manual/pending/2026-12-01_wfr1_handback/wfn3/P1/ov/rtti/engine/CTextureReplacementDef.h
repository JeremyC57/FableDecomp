#ifndef FABLE_ENGINE_CTEXTUREREPLACEMENTDEF_PASS29_H
#define FABLE_ENGINE_CTEXTUREREPLACEMENTDEF_PASS29_H
#ifdef FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "engine/CSubDefClassBase.h"
#include "engine/CArray.h"
#include "fable_string.h"
class CPersistContext;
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
    // Opt-in (wfn3 F-B1-4, row 0x004563AD the scalar deleting destructor): declarations only, no layout change. The overrides retail's
    // vftable 0x01233074 holds in slots 18-20 (rtti-vtables-full.tsv), in the base-class spellings; without them the class is abstract
    // and VC7.1 cannot emit its vftable / deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
#endif
#endif
