// CTCActionUseReadable::~CTCActionUseReadable() -- destroy the component's members (~CWideString 0x0099B510 (TextTag +0x18), the PDef (+0x14) release inline), then the CTCActionUseBase part
// Leaf: ??1CTCActionUseReadable@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DC03D, 40 bytes, thiscall, tail-jumps to ~CTCActionUseBase 0x004DA967.
// Identity (proven): its only caller is the class's scalar deleting destructor 0x004DC021 (landed, with the stand-in callee name
//   ?CTCActionUseReadable_Destruct@@YIXPAX@Z); RTTI .?AVCTCActionUseReadable@@ : CTCActionUseBase; the destroyed members are Ego_r.pdb CTCActionUseReadable's at their retail offsets.
// Callees: ~CWideString 0x0099B510 (TextTag +0x18), the PDef (+0x14) release inline; ~CTCActionUseBase 0x004DA967 (tail jump).
// Shape (family K119, representative 0x004DC03D): an out-of-line destructor with no vptr store (the compiler-generated one,
//   kept out of line by the ??_G that calls it): members in reverse order, the CDefPointer's inline `if (Object) {
//   Object->Release(); Object = 0; }` (Release: `if (--RefCount == 0) Destroy();`), then the base destructor; size TU (`and [m],0`).
#define FABLE_RETAIL_CTCACTIONUSEBASE_DTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#include "engine/CTCActionUseBase.h"
class CCharString; class CPersistContext; class CThing;
#pragma optimize("s", on)
class CReadableDef;
class CWideStringData;
class CWideString {                                      // 4 bytes: PStringData
public:
    ~CWideString();                                      // 0x0099B510
    CWideStringData* PStringData;
};
class CThing;
class CActionUseDef;
class CTCActionUseReadable : public CTCActionUseBase {
public:
    CTCActionUseReadable(CThing & a0) : CTCActionUseBase(a0) { }          // scaffolding for the table
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
    virtual void OnCreate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
                             // the destructor is the implicit one
public:
    CDefPointer<const CReadableDef> PDef;                // +0x14
    CWideString TextTag;                                 // +0x18
};
CTCActionUseReadable* Make_004dc03d(CThing & a0) { return new CTCActionUseReadable(a0); }                // emits the vtable, so the ??_G and the out-of-line implicit ??1