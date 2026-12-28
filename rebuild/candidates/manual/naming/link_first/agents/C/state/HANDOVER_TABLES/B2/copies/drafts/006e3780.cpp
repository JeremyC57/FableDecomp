// Flags: 
// Leaf: ?GetPhonemeAnim@CTCTalk@@ABEKABVCCharString@@@Z
// CTCTalk::GetPhonemeAnim(const CCharString& phoneme) const -- the animation index the talk definition maps a phoneme name to (0 when the phoneme is not in the map)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E3780, length 77 bytes (+ int3 padding).
// Callees: CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>&) @ 0x00485815 (manifest template argument
// "CAbilityDef" propagated), the phoneme map's find(const CCharString&) @ 0x0042B467 (manifest "StdMap_FindLE"; returns
// the node pointer), the def's virtual slot 1 (+4) when the count drops to zero.
// Identity: Ego_r.pdb has both `?GetPhonemeAnim@CThingCreatureBase@@MBEKABVCCharString@@@Z` and
// `?GetPhonemeAnim@CTCTalk@@ABEKABVCCharString@@@Z`; this body reads `this+4` (CTCBase::ParentThing) and is called
// from the CTCTalk speech code around 0x006E3CDA, so it is CTCTalk's (the manifest's CThingCreatureBase is propagated).
// Layout (retail, local model): CTCBase's parent thing at +4, the thing's PBaseDef at +0x70 (landed CTCLook::OnCreate
// 0x00753040); the talk definition's STLport map<CCharString, unsigned long> at +0x60 (header node pointer first);
// STLport tree nodes {colour, parent, left, right, key +0x10, value +0x14}; a counted definition's count at +4.
// Shape: the def pointer is zero-initialised in the frame and loaded ONCE into edi after GetSubDef; the found value is a ternary into esi; the def is
// released through edi with NO null test (`dec [edi+4] ; jne`), the CDefPointer destructor after a dereference.
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_MAP_CCHARSTRING_LONG_CONSTFIND_SIZE_BODY
// GetSubDef<CCreatureDef> is the shared template of engine/CDefinitionManager.h in its size body (0x00485815), not a stand-in.
// Inline-budget: the noinline in those shared GetSubDef bodies -- retail calls 0x00485815 out of line; the body in sight tells VC7.1 that the out pointer does not escape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY      // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "stlport/fable_map.h"

class CThing { public:
    unsigned char  _pad00[0x70];
    CDefClassBase* PBaseDef;                    // +0x70
};

class CTCTalk { public:
    void*   __vftable;                          // +0x00
    CThing* ParentThing;                        // +0x04 (CTCBase)
    private:
    unsigned long GetPhonemeAnim(const CCharString& phoneme) const;
    public:
};

unsigned long CTCTalk::GetPhonemeAnim(const CCharString& phoneme) const
{
    CDefPointer<const CCreatureDef> def;
    ParentThing->PBaseDef->GetSubDef(&def);
    std::map<CCharString, long>::const_iterator it = def->PhonemeAnim.find(phoneme);
    return it != def->PhonemeAnim.end() ? it->second : 0;
}