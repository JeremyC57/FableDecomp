#ifndef FABLE_ENGINE_CTCSIMPLEAPPEARANCEMORPH_H
#define FABLE_ENGINE_CTCSIMPLEAPPEARANCEMORPH_H
// CTCSimpleAppearanceMorph : CTCAppearanceMorphBase. Class table 0x012664A4 with 30 slots. Class records of Ego_r.pdb and FableWin.pdb, which are the
// same; member from Ego_r.pdb. Size 0x14. Both PDBs mark the destructor as the compiler's.
// Define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE, FABLE_RETAIL_VT_CTCAPPEARANCEMORPHBASE, FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET and
// FABLE_RETAIL_CENGINETEXTUREMORPHSET first.
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CTCAppearanceMorphBase.h"
#include "engine/CCountedPointer.h"
class CTCSimpleAppearanceMorph : public CTCAppearanceMorphBase {
public:
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);
    static CCharString FABLE_FASTCALL StatGetClassTypeName();
    virtual CCharString GetClassTypeName() const;                            // 22 0x007276B0
    CTCSimpleAppearanceMorph(CThing&);                                       // 0x00727580
    virtual CMeshMorphSet* GetMeshTextureMorphs() const;                     // 29 0x007275B0
    virtual void OnCreate();                                                 //  4 0x007275C0
private:
    CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet> PMeshMorphSet;    // +0x0C
};
FABLE_STATIC_ASSERT(sizeof(CTCSimpleAppearanceMorph) == 0x14);
#endif // FABLE_ENGINE_CTCSIMPLEAPPEARANCEMORPH_H
