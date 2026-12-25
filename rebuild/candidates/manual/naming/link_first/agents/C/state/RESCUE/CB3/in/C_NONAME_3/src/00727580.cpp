// CTCSimpleAppearanceMorph::CTCSimpleAppearanceMorph(CThing& thing) -- initialize the component and its empty state.
// Leaf: ??0CTCSimpleAppearanceMorph@@QAE@AAVCThing@@@Z
// Identity: proven; own vtable RTTI CTCSimpleAppearanceMorph; PDB PMeshMorphSet+12 is8-byte counted pointer; own CThing& ctor factory0x4D2A14; base CTCBase(CThing&)0x686800 and own vtable0x012664a4.
// Layout: the shared engine/CTCBase.h, engine/CTCAppearanceMorphBase.h and engine/CCountedPointer.h; PMeshMorphSet at +0x0C (Ego_r.pdb). The class has no
//   header yet; it is declared here with its overrides (class table 0x012664A4, both PDBs).
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_CTOR
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW               // CTCAppearanceMorphBase's own two virtuals (slots 28 and 29)
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CEngineTextureMorph.h"
#include "engine/CTCAppearanceMorphBase.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#include "engine/CCountedPointer.h"

class CTCSimpleAppearanceMorph : public CTCAppearanceMorphBase {
public:
    CTCSimpleAppearanceMorph(CThing& thing);
    virtual void OnCreate();                                             // slot 4, 0x007275C0
    virtual CCharString GetClassTypeName() const;                        // slot 22, 0x007276B0
    virtual CMeshMorphSet* GetMeshTextureMorphs() const;                 // slot 29, 0x007275B0
private:
    CCountedPointer<CMeshMorphSet> PMeshMorphSet;                        // +0x0C
};

CTCSimpleAppearanceMorph::CTCSimpleAppearanceMorph(CThing& thing)
    : CTCAppearanceMorphBase(thing)
{
}
