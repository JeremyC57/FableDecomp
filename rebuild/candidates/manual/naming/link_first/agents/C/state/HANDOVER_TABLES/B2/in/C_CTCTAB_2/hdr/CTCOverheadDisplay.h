#ifndef FABLE_ENGINE_CTCOVERHEADDISPLAY_H
#define FABLE_ENGINE_CTCOVERHEADDISPLAY_H
// CTCOverheadDisplay : CTCBase, 0x28 bytes, class table 0x0126DA94 (RTTI .?AVCTCOverheadDisplay@@). Members: Ego_r.pdb, at retail's offsets (an STLport list is 4 bytes in
// retail, 12 in Ego_r.pdb). Functions: Ego_r.pdb and FableWin.pdb (HasFrameUpdate: one of them); which are virtual, their order and access: FableWin.pdb class record.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
class COverheadDisplayDef;
class CEnginePrimitivePrepareInfo;
class CEnginePrimitiveHandle;                                            // engine/CEnginePrimitiveHandle.h: needed where the constructor or the destructor is made
class CTCOverheadDisplay : public CTCBase {
public:
    CTCOverheadDisplay(CThing& thing);                                   // 0x007B7BC0
#ifdef FABLE_RETAIL_CTCOVERHEADDISPLAY_DTOR_DECL
    virtual ~CTCOverheadDisplay();                                       // off by default: the compiler's own in both PDBs; only declared, for a file beside its home 0x007B80B0
#endif
    virtual ETCInterfaceType GetInterfaceType() const;                   // slot 21, 0x007B8050
    virtual CCharString GetClassTypeName() const;                        // slot 22, 0x007B8060
    virtual void OnCreate();                                             // slot 4, 0x007B7B60
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);   // 0x007B7DE0
    virtual bool HasFrameUpdate() const;                                 // slot 8, 0x007B8080
    virtual void FrameUpdate();                                          // slot 9, 0x007B7A70
private:
    std::list<std::pair<long, float> >     DamageValues;                 // +0x0c
    std::list<std::pair<long, float> >     RepairValues;                 // +0x10
    std::list<std::pair<long, float> >     RenownValues;                 // +0x14
    CDefPointer<const COverheadDisplayDef> PDef;                         // +0x18
    std::vector<CEnginePrimitiveHandle>    PrimitiveHandles;             // +0x1c
};
FABLE_STATIC_ASSERT_AT(31, sizeof(CTCOverheadDisplay) == 0x28);
#endif
