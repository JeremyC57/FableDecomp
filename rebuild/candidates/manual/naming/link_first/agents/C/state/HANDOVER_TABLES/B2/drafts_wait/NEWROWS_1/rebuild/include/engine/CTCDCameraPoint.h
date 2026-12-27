#ifndef FABLE_ENGINE_CTCDCAMERAPOINT_H
#define FABLE_ENGINE_CTCDCAMERAPOINT_H
// CTCDCameraPoint: base and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb (20 bytes).
#include "rebuild_abi.h"
#include "fable_compiler.h"
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
#define FABLE_RETAIL_VT_CTCDRIVERBASE
#endif
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCDriverBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType; enum ECameraPointType;
class CTCDCameraPoint : public CTCDriverBase {
// Every virtual function of the class, in the order of the FableWin.pdb class record.
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext&, bool);    // 0x007E88F0
    virtual void CreateAdditionalTCs();
    virtual bool HasFrameUpdate() const;
    CTCDCameraPoint(CThing& thing);                      // 0x004D812A
#ifdef FABLE_RETAIL_CTCDCAMERAPOINT_CREATE
    // Opt-in (row 0x007E8980): the function that makes a camera point thing, and the number of the interface; public in the PDBs.
    static class CThing* FABLE_FASTCALL Create(long def_index, const class C3DVector& position);   // 0x007E8980
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_DRIVER_CAMERA_POINTS; }
#endif
private:
#ifdef FABLE_RETAIL_CTCDCAMERAPOINT_CONSTRUCT
    void Construct(const class C3DVector& position);     // 0x007E8870, opt-in; private in both PDBs
#endif
    bool CutInto;                                        // +0x0c
    bool CutOutOf;                                       // +0x0d
    bool TestAngleBeforeActivation;                      // +0x0e
    ECameraPointType Type;                               // +0x10
};
FABLE_STATIC_ASSERT_AT(31, sizeof(CTCDCameraPoint) == 0x14);
#endif
