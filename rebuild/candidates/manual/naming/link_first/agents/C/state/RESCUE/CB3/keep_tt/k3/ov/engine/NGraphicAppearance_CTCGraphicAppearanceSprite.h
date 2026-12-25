#ifndef FABLE_ENGINE_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESPRITE_H
#define FABLE_ENGINE_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESPRITE_H
#ifdef FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_PASS22
// Retail opt-in (Codex pass22): both original PDBs and native primary/component bases+0/+0x0c, size0x30.
#include "engine/CTCBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#ifdef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESPRITE
#include "stlport/fable_containers.h"
class CCharString; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CMeshInfo; class CTCGraphicAppearance; }
#endif
namespace NGraphicAppearance {
class CPrimitive;
class CTCGraphicAppearanceSprite:public CTCBase,public CAGraphicAppearanceComponent {
#ifdef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESPRITE
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCGraphicAppearanceSprite(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCGraphicAppearanceSprite();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnCreate();
    virtual void OnAppearanceClear();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
    virtual bool IsAppearanceSentEveryRenderFrame();
#endif
public:
#ifndef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESPRITE
 virtual bool OnAppearanceDraw(CTCGraphicAppearance&,const CGraphicAppearanceDrawInfo&);
#endif
#ifdef FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_ROTATION
 // Opt-in (agent BEH27, 2026-12-06, row 0x007032F0 CThingObject::OnCreate, through CThing::GetTCOfLeafType<CTCGraphicAppearanceSprite>,
 // FableWin.pdb ??$GetTCOfLeafType@VCTCGraphicAppearanceSprite@NGraphicAppearance@@@CThing@@QAE_NPAPAVCTCGraphicAppearanceSprite@NGraphicAppearance@@@Z
 // 0x01D87B00): FableWin.pdb ?StatGetInterfaceType@CTCGraphicAppearanceSprite@NGraphicAppearance@@SI?AW4ETCInterfaceType@@XZ (inline: the key
 // 0x5C = TCI_GRAPHIC_APPEARANCE_BASIC_COMPONENT, retail `test dword [esi+28h],10000000h` / `mov [esp+0Ch],5Ch`, 0x00703397 / 0x007033AE),
 // ?StatGetClassTypeName@CTCGraphicAppearanceSprite@NGraphicAppearance@@SI?AVCCharString@@XZ (inline: CCharString("CTCGraphicAppearanceSprite")
 // built in place, `push -1 ; push 0x0123BCA0`, 0x007033CD) and Ego_r + FableWin ?SetRotationAngle@CTCGraphicAppearanceSprite@NGraphicAppearance@@QAEXM@Z
 // (out of line at 0x0077C490). Needs FABLE_RETAIL_CCHARSTRING. No layout change.
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_GRAPHIC_APPEARANCE_BASIC_COMPONENT; }
 static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCGraphicAppearanceSprite"); }
 void SetRotationAngle(float angle);                                    // 0x0077C490
#endif
#ifdef FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_ONAPPEARANCECLEAR
 // LF5 opt-in (link-first, row 0x0077C350): Ego_r.pdb 0x00785BF0 + FableWin.pdb 0x0263D740 ?OnAppearanceClear@CTCGraphicAppearanceSprite@NGraphicAppearance@@UAEXXZ, the
 // CAGraphicAppearanceComponent slot override (`mov dword ptr [ecx+20h],0 ; ret`: PrimHandle +0x2C from the component base +0x0C). Declaration only:
 // an override of the base slot, no new slot, no layout change.
#ifndef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESPRITE
 virtual void OnAppearanceClear();
#endif
#endif
#ifdef FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_GETMESHESUSED
 // LF5 opt-in (link-first, row 0x0077C3D0): Ego_r.pdb 0x00785C80 + FableWin.pdb 0x0263E0F0
 // ?GetMeshesUsed@CTCGraphicAppearanceSprite@NGraphicAppearance@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z,
 // the CAGraphicAppearanceComponent slot override (empty: `ret 4`). Declaration only: an override of the base slot, no new slot, no layout change.
#ifndef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESPRITE
 virtual void GetMeshesUsed(std::vector<CMeshInfo>&) const;
#endif
#endif
#ifdef FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_ISSENTEVERYFRAME
 // Opt-in (row 0x0077C7D0): Ego_r.pdb / FableWin.pdb ?IsAppearanceSentEveryRenderFrame@CTCGraphicAppearanceSprite@NGraphicAppearance@@UAE_NXZ, the
 // CAGraphicAppearanceComponent slot-4 override. Declaration only: no new slot, no layout change.
#ifndef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESPRITE
 virtual bool IsAppearanceSentEveryRenderFrame();                          // 4 0x0077C7D0
#endif
#endif
protected:
 float GetInterpolatedAnimStage(float)const;
 float RotationAmountPerFrame,RotationAngle,OldRotationAngle,AnimStage,LastAnimStage,AnimSpeed;
 bool FadeOutWithAnim;
 CPrimitive* PrimHandle;
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CTCGraphicAppearanceSprite)==0x30);
}
#endif
#endif
