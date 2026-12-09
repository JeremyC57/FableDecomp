// CActiveEntity::~CActiveEntity() -- remove every particle morph named in the morph-name list from the particle
// Grade: RELOCATION_MATCH -- landing retry: the name list cleared through an inline clear() { erase(begin(), end()); } (bounds read through the vector this)
// morph manager singleton (created on first use), clear the list, then destroy both member vectors.
// Leaf: ??1CScriptInfoManager@@QAE@XZ
// Inline-budget: FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE (header opt-in) -- retail expands the m_morphNames ~vector<CCharString>
//   (the destroy loop and free, end cached); the stand-in carried the same body as a __forceinline destructor.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB5B90, length 209 bytes (+ int3 padding).
// Label correction: the catalog's "CActiveEntity::ResetParticleMorphs" is the inlined body; 0x00CB5B90 itself is a
// destructor -- it frees both vectors' storage without resetting them, and its callers are the scalar deleting
// destructor 0x004A83A0 (`test [esp+8],1 ; operator delete`) and the null-tested delete helper 0x004A9B70 (no vtable
// store: the class is not polymorphic). The class name is the catalog's; layout local.
// Callees: operator new @ 0x00BFEA1A (0x2c bytes), the manager ctor @ 0x009F0320, CCountedPointer::Reset @ 0x00413590 on
// the static manager pointer @ 0x013CAA68, CCharString copy ctor @ 0x0099EC30 (the by-value argument), the manager's
// RemoveMorph(CCharString) @ 0x009F03B0, the name vector's erase(first, last) @ 0x0043336A, ~CCharString @ 0x0099EAE0,
// operator delete @ 0x00BFEA14.
// Shape: the singleton accessor is inline (`if (!p) p.Reset(new T); return p;`) and read before the by-value copy;
// erase is out of line; the two vector destructors use by-value _Destroy(first, last) range helpers (end cached).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE
#define FABLE_RETAIL_CCODESECTIONMANAGER_DEREGISTERSECTION
#include "engine/CScriptInfoManager.h"
#include "engine/CCodeSectionManager.h"

CScriptInfoManager::~CScriptInfoManager()
{
    for (CCharString* it = CodeSectionNames.begin(); it != CodeSectionNames.end(); ++it)
        CCodeSectionManager::Get().DeregisterSection(*it);
    CodeSectionNames.clear();
}
