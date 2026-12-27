#ifndef FABLE_ENGINE_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEMULTIPLESTATICMESHES_H
#define FABLE_ENGINE_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEMULTIPLESTATICMESHES_H
// NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes : CTCBase, CAGraphicAppearanceComponent (+0x0C). Class tables 0x0126FFCC (28 slots) and
// 0x0126FFB4 (5 slots). Class records of Ego_r.pdb and FableWin.pdb, which are the same; members from Ego_r.pdb. Size 0x20 with the 12-byte vector of
// Fable.exe. Define FABLE_RETAIL_CTCBASE and FABLE_RETAIL_DEF_CLASS_BASE first.
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
class CMultiStaticMeshDef;
namespace NGraphicAppearance {
class CPrimitive;
class CTCGraphicAppearanceMultipleStaticMeshes : public CTCBase, public CAGraphicAppearanceComponent {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType();
    virtual ETCInterfaceType GetInterfaceType() const;                       // 21 0x007E1A70
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);
    static CCharString FABLE_FASTCALL StatGetClassTypeName();
    virtual CCharString GetClassTypeName() const;                            // 22 0x007E1A80
    CTCGraphicAppearanceMultipleStaticMeshes(CThing&);                       // 0x007E14C0
    virtual ~CTCGraphicAppearanceMultipleStaticMeshes();                     //  0 0x007E1AA0; 0x007E1510
    virtual void OnCreate();                                                 //  4 0x007E1570
    virtual void OnAppearanceClear();                                        // component base, 1 0x007E1590
    virtual bool OnAppearanceDraw(CTCGraphicAppearance&, const CGraphicAppearanceDrawInfo&);   // 0 0x007E15C0
    virtual void GetMeshesUsed(std::vector<CMeshInfo>&) const;               // 2 0x007E1990
private:
    std::vector<CPrimitive*> PrimHandles;                                    // +0x10
    CDefPointer<const CMultiStaticMeshDef> PDef;                             // +0x1C
};
}
FABLE_STATIC_ASSERT(sizeof(NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes) == 0x20);
#endif // FABLE_ENGINE_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEMULTIPLESTATICMESHES_H
