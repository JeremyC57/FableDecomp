#ifndef FABLE_ENGINE_CAPPEARANCEMODIFIERGRAPHICS_H
#define FABLE_ENGINE_CAPPEARANCEMODIFIERGRAPHICS_H
#ifdef FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "engine/CArray.h"
#include "engine/EEngineGraphicType.h"
#include "engine/EHeroMorphType.h"
class CAppearanceModifierGraphics {
public:
#ifdef FABLE_RETAIL_APPEARANCE_MODIFIER_LIFETIME
    // Opt-in (rows 0x0046FECE / 0x0046FEDB): FableWin.pdb ??0CAppearanceModifierGraphics@@QAE@XZ / ??1CAppearanceModifierGraphics@@QAE@XZ,
    // out of line in retail (called by CPersistContext::Transfer<CAppearanceModifierGraphics> 0x0046FE40). Declarations only, no layout change.
    CAppearanceModifierGraphics();                                       // 0x0046FECE
    ~CAppearanceModifierGraphics();                                      // 0x0046FEDB
#endif
#if defined(FABLE_RETAIL_APPEARANCE_MODIFIER_ASSIGN) && !defined(FABLE_RETAIL_APPEARANCE_MODIFIER_GRAPHICS_IMPLICIT_ASSIGN)
    // Opt-out (row 0x0045CC04): the assignment is the compiler's, and the call it makes is vector<CEntry>::operator= 0x0045CC79.
    CAppearanceModifierGraphics& operator=(const CAppearanceModifierGraphics&);
#endif
    struct CEntry {
        EEngineGraphicType Type;
        EHeroMorphType MorphType;
        long BankIndex;
        float RenderSizeX, StartMorphStrength, EndMorphStrength;
    };
    long GetNoGraphics() const { return Graphics.size(); }
    const CEntry& GetGraphic(long n) const { return Graphics[n]; }
#ifdef FABLE_RETAIL_APPEARANCE_MODIFIER_TRANSFERBINARYIN
    // Opt-in (row 0x0046FEE9): Ego_r.pdb and FableWin.pdb ?TransferBinaryIn@CAppearanceModifierGraphics@@QAEXAAVCMemoryDataInputStream@@@Z. Declaration only.
    void TransferBinaryIn(class CMemoryDataInputStream& stream);         // 0x0046FEE9
#endif
protected:
    CArray<CEntry> Graphics;
};
#endif
#endif
