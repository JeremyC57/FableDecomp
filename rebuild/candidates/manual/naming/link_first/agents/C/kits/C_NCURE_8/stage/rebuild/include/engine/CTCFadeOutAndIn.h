#ifndef FABLE_ENGINE_CTCFADEOUTANDIN_H
#define FABLE_ENGINE_CTCFADEOUTANDIN_H
// New header (wfE11, row 0x004A3740 CWorld::UpdateRegionLoad). Retail opt-in only: FABLE_RETAIL_CTCFADEOUTANDIN.
// Class: Ego_r.pdb CTCFadeOutAndIn : CTCBase (struct_layouts_egor.tsv: FadingOut +0x0C, FadingIn +0x0D, Alpha +0x10, FramesLeftForFade +0x14,
// FadingThings vector<CIntelligentPointer<CThing> > +0x18); interface TCI_FADE_OUT_AND_IN (249: UpdateRegionLoad's PeekTC key 0xF9 at 0x004A4025).
// Methods: Ego_r.pdb ?FadeOut@CTCFadeOutAndIn@@QAEXM_N@Z (0x006C3B70, called 0x004A3BD3), ?AddThingToFade@CTCFadeOutAndIn@@QAEXAAVCThing@@@Z
// (0x006C3DF0, called 0x004A3D84), ?IsFading@CTCFadeOutAndIn@@QBE_NXZ (inline body: COMDAT 0x0049D310 `FadingIn || FadingOut`, called).
#ifdef FABLE_RETAIL_CTCFADEOUTANDIN
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
class CTCFadeOutAndIn : public CTCBase {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_FADE_OUT_AND_IN; }
#ifdef FABLE_RETAIL_CTCFADEOUTANDIN_CTOR
    // Opt-in (row 0x006C3C30): the constructor, out of line in retail. Declaration only: no layout change.
    CTCFadeOutAndIn(CThing& thing);                                      // 0x006C3C30
#endif
#ifdef FABLE_RETAIL_CTCFADEOUTANDIN_VIRTUALS
    // Opt-in (row 0x006C3C30): the overrides in the retail vftable 0x0125DA0C, declared as CTCBase declares the slots (Ego_r.pdb).
    // Declarations only; overrides, no layout change.
    virtual void OnRemove();                                             //  2 0x006C3B50
    virtual bool HasFrameUpdate() const;                                 //  8 0x006C4420
    virtual void FrameUpdate();                                          //  9 0x006C3F40
    virtual ETCInterfaceType GetInterfaceType() const;                   // 21 0x006C43F0
    virtual CCharString GetClassTypeName() const;                        // 22 0x006C4400
#endif
    void FadeOut(float time, bool);                                      // 0x006C3B70
    void FadeIn(float time, bool);                                       // 0x006C3BD0
    void AddThingToFade(CThing&);                                        // 0x006C3DF0
    bool IsFading() const { return FadingIn || FadingOut; }              // COMDAT 0x0049D310
#ifdef FABLE_RETAIL_CTCFADEOUTANDIN_UPDATEFADINGTHINGS
    // Opt-in (row 0x006C3E80): Ego_r.pdb / FableWin.pdb ?UpdateFadingThings@CTCFadeOutAndIn@@AAEXXZ and
    // ?AddCarriedThingsOfThingToFadeList@CTCFadeOutAndIn@@AAEXABVCThing@@@Z (private). Declarations only: no layout change.
private:
    void UpdateFadingThings();                                           // 0x006C3E80
    void AddCarriedThingsOfThingToFadeList(const CThing& thing);         // 0x006C3CA0
public:
#endif
#ifdef FABLE_RETAIL_CTCFADEOUTANDIN_SDD_FRIEND
    // NF75 opt-in (round 7, land1117fu q10936, row 0x006C4430): the landed free-function stand-in for the compiler-generated
    // ??_GCTCFadeOutAndIn@@UAEPAXI@Z (it expands the implicit destructor: ~vector FadingThings 0x004406D0, then ~CTCBase) reaches the
    // protected FadingThings by name as a friend, instead of an offset cast. Declaration only; no layout change.
    friend void* FABLE_FASTCALL CTCFadeOutAndIn_CompositeScalarDeletingDestructor(void* andIn, int, unsigned int flags);
#endif
protected:
    bool FadingOut;                                                      // +0x0c
    bool FadingIn;                                                       // +0x0d
    float Alpha;                                                         // +0x10
    long FramesLeftForFade;                                              // +0x14
    std::vector<CIntelligentPointer<CThing> > FadingThings;              // +0x18
};
#endif
#endif // FABLE_ENGINE_CTCFADEOUTANDIN_H
