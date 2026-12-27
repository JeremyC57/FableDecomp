#ifndef FABLE_ENGINE_CTCGRAPHICAPPEARANCEREPLACEABLEMESH_H
#define FABLE_ENGINE_CTCGRAPHICAPPEARANCEREPLACEABLEMESH_H
#ifdef FABLE_RETAIL_CTCREPLACEABLEMESH_PASS22
#include "engine/CTCBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#include "engine/CDefPointer.h"
#include "engine/CReplaceableMeshDef.h"
namespace NGraphicAppearance {
class CPrimitive;
class CTCGraphicAppearanceReplaceableMesh:public CTCBase,public CAGraphicAppearanceComponent {
public:
#ifdef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEREPLACEABLEMESH
// Opt-in (rows 0x007A66A0 and 0x007A66F0): the constructor, the destructor and every virtual function of the class records of Ego_r.pdb and FableWin.pdb;
// class tables 0x0126CB7C and 0x0126CB60. Declarations only.
 virtual ETCInterfaceType GetInterfaceType() const;                          // 21 0x007A6DA0
 virtual CCharString GetClassTypeName() const;                               // 22 0x007A6DB0
 CTCGraphicAppearanceReplaceableMesh(CThing&);                               // 0x007A66A0
 virtual ~CTCGraphicAppearanceReplaceableMesh();                             //  0 0x007A6DF0; 0x007A66F0
 virtual void OnCreate();                                                    //  4 0x007A6740
 virtual void OnAppearanceClear();                                           // component base, 1 0x007A6690
 virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance&, const NGraphicAppearance::CGraphicAppearanceDrawInfo&);   // 0 0x007A6760
 virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo>&) const;             // 2 0x007A6AB0
#endif
 bool Replaced;
 unsigned long MeshIndex;
 CPrimitive* PrimHandle;
 CDefPointer<const CReplaceableMeshDef> PDef;
#ifndef FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEREPLACEABLEMESH
 virtual bool OnAppearanceDraw(CTCGraphicAppearance&,const CGraphicAppearanceDrawInfo&);
#endif
#if defined(FABLE_RETAIL_CTCREPLACEABLEMESH_ONAPPEARANCECLEAR) && !defined(FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEREPLACEABLEMESH)
 // LF5 opt-in (link-first, row 0x007A6690): Ego_r.pdb 0x007AB440 + FableWin.pdb 0x026C4420 ?OnAppearanceClear@CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@UAEXXZ, the
 // CAGraphicAppearanceComponent slot override (`mov dword ptr [ecx+0Ch],0 ; ret`: PrimHandle +0x18 from the component base +0x0C). Declaration only:
 // an override of the base slot, no new slot, no layout change.
 virtual void OnAppearanceClear();
#endif
#ifdef FABLE_RETAIL_CTCREPLACEABLEMESH_REPLACEMESHBYINDEX
 // NF200 opt-in (2026-11-20, row 0x006412B0 CTCLight::SetActive): Ego_r.pdb 0x007AB780 + FableWin.pdb 0x026C4B30
 // ?ReplaceMeshByIndex@CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@QAEXK@Z, out of line in retail at 0x007A69F0 (landed).
 // Declaration only, no layout change.
 void ReplaceMeshByIndex(unsigned long index);                       // 0x007A69F0
#endif
};
}
FABLE_STATIC_ASSERT_AT(19, sizeof(NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh)==32);
#endif
#endif
// Retail opt-in (Codex pass22): both original TPI types,complete32-byte component with secondary base12.
