#ifndef FABLE_ENGINE_CAPPEARANCEMODIFIERGRAPHICS_H
#define FABLE_ENGINE_CAPPEARANCEMODIFIERGRAPHICS_H
#ifdef FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#ifdef FABLE_RETAIL_CAPPEARANCEMODIFIERGRAPHICS_TRANSFERBINARYOUT_ONE
class CDataOutputStream;
#endif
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
#ifdef FABLE_RETAIL_CAPPEARANCEMODIFIERGRAPHICS_INLINE_CTOR
    // Opt-in (row 0x0046FECE): the default constructor, compiler-generated in Ego_r.pdb and FableWin.pdb. Its inline body stands in the unit of 0x004546AF.
    CAppearanceModifierGraphics();                                       // 0x0046FECE
#endif
#ifdef FABLE_RETAIL_APPEARANCE_MODIFIER_ASSIGN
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
#ifdef FABLE_RETAIL_CAPPEARANCEMODIFIERGRAPHICS_TRANSFERBINARYOUT_ONE
public:
    void TransferBinaryOut(CDataOutputStream&) const;
#endif
};
#endif
#endif
