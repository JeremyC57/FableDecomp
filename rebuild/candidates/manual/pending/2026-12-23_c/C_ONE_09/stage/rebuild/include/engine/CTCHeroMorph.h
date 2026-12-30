#ifndef FABLE_ENGINE_CTCHEROMORPH_H
#define FABLE_ENGINE_CTCHEROMORPH_H
// Overlay header (chunk 1009b): there is no promoted engine/CTCHeroMorph.h (the generated flattened layout sits in
// engine/_quarantine/ with a reconciliation conflict). This file only carries a retail opt-in; without it the class is
// forward-declared.
#ifdef FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
// Retail opt-in (rows 0x0071C7C0 0x0071C9F0 0x0071D3B0 0x0071DBD0 0x0071DE80 and the sort helpers of CTextureLayerMap): the whole component with
// its real base, members and access. Layout Ego_r.pdb CTCHeroMorph / CHeroMorphDef / CTextureMorphEntry / CParticleMorphs::CEntry (retail
// offsets: vectors 12 bytes, lists 4). CTextureLayer's own members are not in the PDB; its shape is retail 0x00721A50 (a long, then
// CCompositeBlendDesc through its copy constructor 0x005BA48A). Method names and access: Ego_r.pdb and FableWin.pdb, both.
// Needs FABLE_RETAIL_ CTCBASE, CTCAPPEARANCEMORPHBASE, DEF_CLASS_BASE, CSUBDEF_CLASS_BASE and the complete CThing.
#ifdef FABLE_RETAIL_CPARTICLEMORPHS_CENTRY_CTOR_ONE
#include <string.h>
#endif
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroMorphType.h"
#include "engine/CCompositeBlendDesc.h"
#include "engine/CVectorMap.h"
#include "engine/CDefPointer.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDateAndTime.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CTCAppearanceMorphBase.h"
class CThingBaseDef;
class CTexture;
class CTextureMorphEntry {
public:
    EHeroMorphType MorphType;                           // +0x00
    long TextureLayer;                                  // +0x04
    long ReplacingTextureIndex;                         // +0x08
    long BankIndex;                                     // +0x0c
    ECompositeBlendType Blend;                          // +0x10
};
class CTextureMorphs {
public:
#ifdef FABLE_RETAIL_CTEXTUREMORPHS_CTOR_ONE
    // Opt-in (row 0x004E786C): declaration only.
    CTextureMorphs();
#endif
    bool GetAllMorphsOfType(EHeroMorphType type, std::vector<CTextureMorphEntry>& entries) const;   // 0x0081B0B0 family
#ifdef FABLE_RETAIL_CTEXTUREMORPHS_ADD
    // Opt-in (row 0x0081B2A0): declaration only.
    void Add(const CTextureMorphEntry& entry);
#endif
#ifdef FABLE_RETAIL_CTEXTUREMORPHS_TRANSFERBINARYIN
    // Opt-in (row 0x0081B300): declaration only.
    void TransferBinaryIn(class CMemoryDataInputStream& stream);
#endif
private:
    CVectorMap<EHeroMorphType, CTextureMorphEntry, CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry> > Morphs;
#ifdef FABLE_RETAIL_CHEROMORPHDEF_ASSIGN_DECL
    // Opt-in (row 0x004E6F0B CHeroMorphDef::operator=): the member-wise assignment expanded at the call, as FABLE_RETAIL_CVECTORMAP_ASSIGN
    // does for the map; left implicit, VC7.1 calls it out of line under optimize("s"), and Fable.exe has no such function.
public:
    FABLE_FORCEINLINE CTextureMorphs& operator=(const CTextureMorphs& other) { Morphs = other.Morphs; return *this; }
#endif
};
#include "engine/CSkeletalMorphs.h"
enum EMeshLocationPoint { MESH_LOCATION_NONE, MESH_LOCATION_POS, MESH_LOCATION_DUMMY, MESH_LOCATION_HELPER };
class CParticleMorphs {
public:
    class CEntry {
    public:
#ifdef FABLE_RETAIL_CPARTICLEMORPHS_CENTRY_CTOR_ONE
        // Opt-in (row 0x0081B510, expanded there): both PDBs have a constructor written by hand. Fable.exe clears all nine words, the padding of Blending too, then sets LocationName to -1.
        CEntry() { memset(this, 0, sizeof(CEntry)); LocationName = CDefString(); }
#endif
        EHeroMorphType MorphType;                       // +0x00
        bool Blending;                                  // +0x04
        EMeshLocationPoint Location;                    // +0x08
        CDefString LocationName;                        // +0x0c
        long LocationIndex;                             // +0x10
        long ParticleIndex;                             // +0x14
        long SecondParticleIndex;                       // +0x18
        float StartAtMorphStrength;                     // +0x1c
        float EndAtMorphStrength;                       // +0x20
    };
    bool GetAllMorphsOfType(EHeroMorphType type, std::vector<CEntry>& entries) const;               // 0x0081B160
#ifdef FABLE_RETAIL_CPARTICLEMORPHS_ADD
    // Opt-in (row 0x0081B490): declaration only.
    void Add(const CEntry& entry);
#endif
#ifdef FABLE_RETAIL_CPARTICLEMORPHS_TRANSFERBINARYIN
    // Opt-in (row 0x0081B510): declaration only.
    void TransferBinaryIn(class CMemoryDataInputStream& stream);
#endif
private:
    CVectorMap<EHeroMorphType, CEntry, CKeyPairCompareLess<EHeroMorphType, CEntry> > Morphs;
#ifdef FABLE_RETAIL_CHEROMORPHDEF_ASSIGN_DECL
    // Opt-in (row 0x004E6F0B CHeroMorphDef::operator=): the member-wise assignment expanded at the call, as FABLE_RETAIL_CVECTORMAP_ASSIGN
    // does for the map; left implicit, VC7.1 calls it out of line under optimize("s"), and Fable.exe has no such function.
public:
    FABLE_FORCEINLINE CParticleMorphs& operator=(const CParticleMorphs& other) { Morphs = other.Morphs; return *this; }
#endif
};
class CHeroMorphDef : public CSubDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CHeroMorphDef", -1); }
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    virtual void Transfer(CPersistContext&);
    CTextureMorphs TextureMorphs;                       // +0x28
    CSkeletalMorphs SkeletalMorphs;                     // +0x38
    CParticleMorphs ParticleMorphs;                     // +0x48
    CParticleMorphs IdleParticleMorphs;                 // +0x58
#ifdef FABLE_RETAIL_CHEROMORPHDEF_ALLOC
    static CDefClassBase* FABLE_FASTCALL Alloc();       // 0x004E4219. Opt-in (rows 0x004E4219 0x004E373B 0x004E424B 0x004E422F)
#endif
#ifdef FABLE_RETAIL_CHEROMORPHDEF_ASSIGN_DECL
    // Opt-in (row 0x004E6F0B, landed as a definition of its own): the declaration of CHeroMorphDef::operator=. No layout change.
    CHeroMorphDef& operator=(const CHeroMorphDef&);
#endif
};
FABLE_STATIC_ASSERT_AT(84, sizeof(CTextureMorphEntry) == 0x14);
FABLE_STATIC_ASSERT_AT(85, sizeof(CParticleMorphs::CEntry) == 0x24);
FABLE_STATIC_ASSERT_AT(86, sizeof(CHeroMorphDef) == 0x68);
class CTCHeroMorph : public CTCAppearanceMorphBase {
public:
    class CTextureLayer {
    public:
        long TextureIndex;                              // +0x00 (name descriptive: passed CTextureMorphEntry::ReplacingTextureIndex)
        CCompositeBlendDesc CompositeDesc;              // +0x04 (name descriptive)
        CTextureLayer(long texture_index, const CCompositeBlendDesc& composite_desc)
            : TextureIndex(texture_index), CompositeDesc(composite_desc) { }
    };
    typedef CVectorMap<long, CTextureLayer, CKeyPairCompareLess<long, CTextureLayer> > CTextureLayerMap;
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_APPEARANCE_MORPH; }
    float GetMorphStrength(EHeroMorphType morph_type) const;                                        // 0x0071BA60
    void KillIdleParticles();                                                                       // 0x0071C1F0
    void KillParticles();                                                                           // 0x0071C260
private:
    void CreateAlphaChannel(CTexture& texture, CTexture& alpha) const;                              // 0x0071BCD0
    void AddParticles(EHeroMorphType type, float strength);                                         // 0x0071C7C0
    void UpdateIdleParticles();                                                                     // 0x0071C9F0
    void UpdateTattoos(CTextureLayerMap& layers) const;                                             // 0x0071D3B0
    void AddCompositeTexture(EHeroMorphType type, float strength, CTextureLayerMap& layers) const;  // 0x0071DBD0
    void UpdateTextureMorphs();                                                                     // 0x0071DE80
    CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet> PMeshMorphSet;                           // +0x0c
    std::list<CIntelligentPointer<CThing> > ParticleEmitters;                                       // +0x14
    std::list<CIntelligentPointer<CThing> > IdleParticleEmitters;                                   // +0x18
    std::vector<CDefPointer<const CThingBaseDef> > Tattoos;                                         // +0x1c
    mutable std::map<CCharString, std::pair<long, CDateAndTime> > CustomToBankIndex;                // +0x28
    long FrameTattoosChanged;                                                                       // +0x34
    long FrameHeroBecameIdle;                                                                       // +0x38
    bool IdleParticlesAdded;                                                                        // +0x3c
    bool Changed;                                                                                   // +0x3d
    float Strength, Berserk, Will, Skill, Age, Morality, Fatness, Tan;                              // +0x40
    bool Teenager;                                                                                  // +0x60
};
FABLE_STATIC_ASSERT_AT(120, sizeof(CTCHeroMorph::CTextureLayer) == 0x14);
FABLE_STATIC_ASSERT_AT(121, sizeof(CTCHeroMorph) == 0x64);
#ifdef FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYER_UNINIT_BODIES
// Nested opt-in (rows 0x00721A50 0x0071D3B0 0x0071DBD0 0x0071DE80): STLport's __uninitialized_copy (0x00720270) and __uninitialized_fill_n
// (0x00720310) of the texture-layer pair, visible and out of line. Fidelity: scaffolding, not retail: retail expands CCompositeBlendDesc's
// copy inside these two only and calls 0x005BA48A everywhere else, so _Construct's copy is written out member by member here.
namespace std {
template<> __declspec(noinline) inline pair<long, CTCHeroMorph::CTextureLayer>* FABLE_FASTCALL __uninitialized_copy(
    pair<long, CTCHeroMorph::CTextureLayer>* first, pair<long, CTCHeroMorph::CTextureLayer>* last,
    pair<long, CTCHeroMorph::CTextureLayer>* result, const __false_type&)
{
    pair<long, CTCHeroMorph::CTextureLayer>* cur = result;
    for (; first != last; ++first, ++cur)
        if (cur) {   // placement new's null test
            cur->first = first->first;
            cur->second.TextureIndex = first->second.TextureIndex;
            cur->second.CompositeDesc.TextureIndex = first->second.CompositeDesc.TextureIndex;
            cur->second.CompositeDesc.BlendType = first->second.CompositeDesc.BlendType;
            const CRGBColour& diffuse = first->second.CompositeDesc.DiffuseColour;
            cur->second.CompositeDesc.DiffuseColour.Initialise(diffuse.R, diffuse.G, diffuse.B, diffuse.A);
            const CRGBColour& specular = first->second.CompositeDesc.SpecularColour;
            cur->second.CompositeDesc.SpecularColour.Initialise(specular.R, specular.G, specular.B, specular.A);
        }
    return cur;
}
template<> __declspec(noinline) inline pair<long, CTCHeroMorph::CTextureLayer>* FABLE_FASTCALL __uninitialized_fill_n(
    pair<long, CTCHeroMorph::CTextureLayer>* first, unsigned n, const pair<long, CTCHeroMorph::CTextureLayer>& x, const __false_type&)
{
    pair<long, CTCHeroMorph::CTextureLayer>* cur = first;
    for (; n > 0; --n, ++cur)
        if (cur) {   // placement new's null test
            cur->first = x.first;
            cur->second.TextureIndex = x.second.TextureIndex;
            cur->second.CompositeDesc.TextureIndex = x.second.CompositeDesc.TextureIndex;
            cur->second.CompositeDesc.BlendType = x.second.CompositeDesc.BlendType;
            const CRGBColour& diffuse = x.second.CompositeDesc.DiffuseColour;
            cur->second.CompositeDesc.DiffuseColour.Initialise(diffuse.R, diffuse.G, diffuse.B, diffuse.A);
            const CRGBColour& specular = x.second.CompositeDesc.SpecularColour;
            cur->second.CompositeDesc.SpecularColour.Initialise(specular.R, specular.G, specular.B, specular.A);
        }
    return cur;
}
}
#endif
#ifdef FABLE_RETAIL_CTCHEROMORPH_SKELETAL_UNINIT_INLINE
// Nested opt-in (rows 0x0071CF70 / 0x0071DE80): with FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N (the texture-layer vector's form), the same two
// STLport helpers for the skeletal-morph pair stay inline: retail's _M_insert_overflow 0x00720F40 of that vector expands them.
namespace std {
template<> inline pair<CSkeletalMorphs::CEntry, float>* FABLE_FASTCALL __uninitialized_copy(
    pair<CSkeletalMorphs::CEntry, float>* first, pair<CSkeletalMorphs::CEntry, float>* last,
    pair<CSkeletalMorphs::CEntry, float>* result, const __false_type&)
{
    pair<CSkeletalMorphs::CEntry, float>* cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
template<> inline pair<CSkeletalMorphs::CEntry, float>* FABLE_FASTCALL __uninitialized_fill_n(
    pair<CSkeletalMorphs::CEntry, float>* first, unsigned n, const pair<CSkeletalMorphs::CEntry, float>& x, const __false_type&)
{
    pair<CSkeletalMorphs::CEntry, float>* cur = first;
    for (; n > 0; --n, ++cur)
        _Construct(&*cur, x);
    return cur;
}
}
#endif
#ifdef FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYER_SORT_DECL
// Nested opt-in (row 0x0071DE80): that TU calls the layer map's sort (0x00721FE0) and expands the skeletal one. Declaration only.
// Needs FABLE_RETAIL_STLP_SORT_FASTCALL.
namespace std {
template<> void FABLE_FASTCALL sort(pair<long, CTCHeroMorph::CTextureLayer>*, pair<long, CTCHeroMorph::CTextureLayer>*,
                                    CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer>);
}
#endif
#elif defined(FABLE_RETAIL_CTCHEROMORPH) || defined(FABLE_RETAIL_CTCHEROMORPH_TATTOOTHINGS) || defined(FABLE_RETAIL_CTCHEROMORPH_TATTOONAMES)
// Retail opt-in (chunk 1009b, row 0x0059FC17 CTCInventoryTrade::AlreadyHaveSpecial): the hero's morph component as the trade
// screen reaches it. RTTI .?AVCTCHeroMorph@@ : CTCAppearanceMorphBase : CTCBase (ghidra_out/rtti_bases.tsv); no
// CTCAppearanceMorphBase header exists, so the class derives CTCBase directly (both single-inheritance at offset 0). The GetTC key
// is CTCAppearanceMorphBase's interface (Ego_r.pdb ?StatGetInterfaceType@CTCAppearanceMorphBase@@SI?AW4ETCInterfaceType@@XZ:
// TCI_APPEARANCE_MORPH = 3, `push 3 ; pop edi` 0x0059FC99). Members (Ego_r.pdb / FableWin.pdb, out of line, both landed):
// ?GetTattoos@CTCHeroMorph@@QBEXAAV?$vector@V?$CDefPointer@$$CBVCTattooDef@@@@V?$allocator@V?$CDefPointer@$$CBVCTattooDef@@@@@std@@@std@@@Z
// 0x0071DD50 and ?HasAPermanentTattooCoveringArea@CTCHeroMorph@@QBEJXZ 0x0071C2D0. Members not modelled. Needs
// FABLE_RETAIL_DEF_CLASS_BASE + FABLE_RETAIL_CTATTOODEF (the vector element).
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CTattooDef.h"
#include "stlport/fable_containers.h"
class CThingBaseDef;
#ifdef FABLE_RETAIL_HERO_PARTICLE_MORPHS_PASS33
#include "engine/EHeroMorphType.h"
#include "engine/CVectorMap.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CIntelligentPointer.h"

// EMeshLocationPoint and the entry layout come from FableWin TPI 26d69, 26d6d.
enum EMeshLocationPoint {
    MESH_LOCATION_NONE,
    MESH_LOCATION_POS,
    MESH_LOCATION_DUMMY,
    MESH_LOCATION_HELPER
};
class CParticleMorphs {
public:
    class CEntry {
    public:
        EHeroMorphType MorphType;
        bool Blending;
        EMeshLocationPoint Location;
        CDefString LocationName;
        long LocationIndex;
        long ParticleIndex;
        long SecondParticleIndex;
        float StartAtMorphStrength;
        float EndAtMorphStrength;
    };
    bool GetAllMorphsOfType(EHeroMorphType, std::vector<CEntry>&) const;
private:
    typedef CVectorMap<EHeroMorphType, CEntry, CKeyPairCompareLess<EHeroMorphType, CEntry> > TMorphMultiMap;
    TMorphMultiMap Morphs;
};
FABLE_STATIC_ASSERT_AT(54, sizeof(CParticleMorphs::CEntry)==0x24);
FABLE_STATIC_ASSERT_AT(55, sizeof(CParticleMorphs)==0x10);

class CHeroMorphDef : public CSubDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CHeroMorphDef", -1); }
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    virtual void Transfer(CPersistContext&);
    unsigned char _unmodelled_25[0x48 - 0x25];
    CParticleMorphs ParticleMorphs;
    CParticleMorphs IdleParticleMorphs;
};
FABLE_STATIC_ASSERT_AT(67, sizeof(CHeroMorphDef)==0x68);
#endif
#ifdef FABLE_RETAIL_CTCHEROMORPH_TATTOONAMES
class CWideString;
#endif
#ifdef FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#include "engine/CTCAppearanceMorphBase.h"
#ifdef FABLE_RETAIL_CTCHEROMORPH_GETMESHTEXTUREMORPHS
#include "engine/CCountedPointer.h"
#endif
class CPersistContext;
class CTCHeroMorph : public CTCAppearanceMorphBase {
public:
    virtual void OnSerialise(CPersistContext& context, bool in_game);
#ifdef FABLE_RETAIL_CTCHEROMORPH_GETMESHTEXTUREMORPHS
    // Opt-in (row 0x007223A0): ?GetMeshTextureMorphs@CTCHeroMorph@@UBEPAVCMeshMorphSet@CTCAppearanceMorphBase@@XZ, the slot-29 override
    // (vftable 0x01265CF4). Both PDBs list it; the counted pointer it returns is PMeshMorphSet (+0x0C). Same size and layout.
    virtual CMeshMorphSet* GetMeshTextureMorphs() const;                // 29 0x007223A0
#endif
private:
#ifdef FABLE_RETAIL_HERO_PARTICLE_MORPHS_PASS33
    void AddParticles(EHeroMorphType type, float strength);
    unsigned char _unmodelled_0c[8];
    std::list<CIntelligentPointer<CThing> > ParticleEmitters;
    std::list<CIntelligentPointer<CThing> > IdleParticleEmitters;
#else
#ifdef FABLE_RETAIL_CTCHEROMORPH_GETMESHTEXTUREMORPHS
    CCountedPointer<CMeshMorphSet> PMeshMorphSet;                       // +0x0c
    unsigned char _unmodelled_14[8];
#else
    unsigned char _unmodelled_0c[0x10];
#endif
#endif
    std::vector<CDefPointer<const CThingBaseDef> > Tattoos;
#ifdef FABLE_RETAIL_CTCHEROMORPH_TATTOO_CHANGE_MEMBERS
    // Row 0x0071D7C0 AddTattoo(const CThing&) writes both: FrameTattoosChanged +0x34, Changed +0x3d (Ego_r.pdb members). No layout change.
    unsigned char _unmodelled_28[0x0c];
    long FrameTattoosChanged;
    unsigned char _unmodelled_38[5];
    bool Changed;
    unsigned char _unmodelled_3e[2];
#elif defined(FABLE_RETAIL_HERO_APPEARANCE_UPDATE_PASS30)
    unsigned char _unmodelled_28[0x0c];
    long FrameTattoosChanged;
    unsigned char _unmodelled_38[8];
#else
#ifdef FABLE_RETAIL_HERO_ACTIVATE_PASS33
    unsigned char _unmodelled_28[0x15];
    bool Changed;
    unsigned char _unmodelled_3e[2];
protected:
    void InitialiseCustomTattoos() const;
public:
    virtual void OnInitialActivate();
private:
#else
    unsigned char _unmodelled_28[0x18];
#endif
#endif
    float Strength, Berserk, Will, Skill, Age, Morality, Fatness, Tan;
    bool Teenager;
#else
class CTCHeroMorph : public CTCBase {
#endif
public:
#ifdef FABLE_RETAIL_HERO_APPEARANCE_UPDATE_PASS30
    long GetFrameTattoosLastChanged() const { return FrameTattoosChanged; }
#endif
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_APPEARANCE_MORPH; }
#ifdef FABLE_RETAIL_SCRIPT_HERO_TATTOO_PASS33
    void AddTattoo(const CThing& tattoo);
#endif
#ifdef FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
    float GetMorphStrength(EHeroMorphType morph_type) const;
#endif
#ifdef FABLE_RETAIL_CTCHEROMORPH_KILLPARTICLES
    // p25Q opt-in (row 0x0051F0E0 CThingManager::CopyHeroToHero): Ego_r.pdb ?KillParticles@CTCHeroMorph@@QAEXXZ, out of line in retail at
    // 0x0071C260 (`mov ecx,<morph> ; call 0071C260h`, 0x0051F17B). Declaration only.
    void KillParticles();                                                 // 0x0071C260
#endif
#ifdef FABLE_RETAIL_CTCHEROMORPH
    void GetTattoos(std::vector<CDefPointer<const CTattooDef> >& tattoos) const;   // 0x0071DD50
    long HasAPermanentTattooCoveringArea() const;                                   // 0x0071C2D0
#endif
#ifdef FABLE_RETAIL_CTCHEROMORPH_TATTOOTHINGS
    // Nested opt-in (w22 agent2012 / acctB r3019, row 0x006D1250 CTCWife::CheckAppearanceChanges): Ego_r.pdb / FableWin.pdb
    // ?GetTattooThings@CTCHeroMorph@@QBEXAAV?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@...@std@@@std@@@Z (Ego_r 0x00568D50
    // after GetTattoos 0x005686C0 = retail 0x0071DE20 after 0x0071DD50), out of line in retail (`lea eax,<vector> ; push eax ;
    // mov ecx,morph ; call 0x0071DE20`, 0x006D1691). The class block above with this opt-in alone gives the interface key only.
    // Declaration only.
    void GetTattooThings(std::vector<CDefPointer<const CThingBaseDef> >& tattoos) const;   // 0x0071DE20
#endif
#ifdef FABLE_RETAIL_CTCHEROMORPH_ADDTATTOO
    // Nested opt-in (egod e04, row 0x005AD305 CTCInventoryTrade::ApplyTattooCard): Ego_r.pdb ?AddTattoo@CTCHeroMorph@@QAEXAAV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z
    // (Ego_r 0x00568390) and ?AddTattoo@CTCHeroMorph@@QAEXJ@Z (Ego_r 0x005684E0), out of line in retail at 0x0071D940 / 0x0071DA70 (same
    // order; the trade row calls them with the morph in ecx: `push ebx ; mov ecx,edi ; call 0x0071D940`, `push [ebp+8] ; call
    // 0x0071DA70`). Declarations only.
    void AddTattoo(CDefPointer<const CThingBaseDef>& tattoo_thing);    // 0x0071D940
    void AddTattoo(long tattoo_def_index);                              // 0x0071DA70
#endif
#ifdef FABLE_RETAIL_CTCHEROMORPH_SETBERSERKSKIN
    // Nested opt-in (hand3c3, row 0x0078D250 CTCBerserk::FrameUpdate): FableWin.pdb / Ego_d.pdb ?SetBerserkSkin@CTCHeroMorph@@QAEXM@Z,
    // out of line in retail at 0x0071BEE0 (landed; FrameUpdate calls it with the morph in ecx at 0x0078D66D / 0x0078D856).
    // Declaration only.
    void SetBerserkSkin(float berserk);                                 // 0x0071BEE0
#endif
#ifdef FABLE_RETAIL_CTCHEROMORPH_TATTOONAMES
    // Nested opt-in (chunk 4006 / acctC agentC1, rows 0x005D1F0C / 0x005CE0E6 CTCInventoryStats::ConstructPersonalityListPC /
    // ConstructPersonalityList): Ego_r.pdb / FableWin.pdb ?GetTattooNames@CTCHeroMorph@@QAEXAAV?$vector@VCWideString@@V?$allocator@
    // VCWideString@@@std@@@std@@@Z (non-const), out of line at 0x0071CE80 (landed). Declaration only.
    void GetTattooNames(std::vector<CWideString>& names);                // 0x0071CE80
#endif
};
#else
class CTCHeroMorph;
#endif
#endif // FABLE_ENGINE_CTCHEROMORPH_H
