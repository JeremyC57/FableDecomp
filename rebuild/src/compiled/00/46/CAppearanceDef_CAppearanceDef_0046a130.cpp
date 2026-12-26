// CAppearanceDef::CAppearanceDef() -- default constructor: the CSubDefClassBase base out of line, the two CEngineGraphic members zeroed inline, the animation set constructed out of line; the remaining members are left for the def loader
// Leaf: ??0CAppearanceDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046A130, 68 bytes.
// Name: Ego_r.pdb 0x0047D8D6, FableWin.pdb 0x0193AB8B. It stores the class table 0x012354DC (RTTI name CAppearanceDef).
// Class: engine/CAppearanceDef.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x0046CDE6, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_CANIMATIONSET_CTOR_DECL
#define FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
#define FABLE_RETAIL_CAPPEARANCEDEF_ALLOC
#define FABLE_RETAIL_CAPPEARANCEDEF_RTTI_DECLS
#define FABLE_RETAIL_CAPPEARANCEDEF_COPY_DECLS
#define FABLE_RETAIL_CAPPEARANCEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAppearanceDef.h"
#pragma optimize("s", on)

namespace {   // Fidelity: scaffolding, not retail
// Never called: makes the compiler expand the destructor of the class in the deleting destructor 0x0046CDFC, as Fable.exe does.
typedef CArray<std::pair<unsigned long, CAnimationEntry> > AnimArray;
typedef CVectorMap<unsigned long, CAnimationEntry> AnimMap;
void KillArray(AnimArray* p) { p->~CArray(); }
void KillMap(AnimMap* p) { p->~CVectorMap(); }
void KillSet(CAnimationSet* p) { p->~CAnimationSet(); }
void KillDefBase(CDefClassBase* p) { p->CDefClassBase::~CDefClassBase(); }
void KillSubDef(CSubDefClassBase* p) { p->CSubDefClassBase::~CSubDefClassBase(); }
void KillOne(CAppearanceDef* p) { p->~CAppearanceDef(); }
}

inline CAppearanceDef::CAppearanceDef()
{
}

namespace {   // Fidelity: scaffolding, not retail
// Inline-budget: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CAppearanceDef(); }
#pragma inline_depth()
}
