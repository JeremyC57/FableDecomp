// CTCHeroMorph::HasAPermanentTattooCoveringArea() const -- the body area covered by the first permanent tattoo among the hero's tattoo defs, or 0
// Leaf: ?HasAPermanentTattooCoveringArea@CTCHeroMorph@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071C2D0, length 140 bytes (+4 int3 padding).
// Ego_r.pdb: ?HasAPermanentTattooCoveringArea@CTCHeroMorph@@QBEJXZ
// Callees: CDefClassBase::GetSubDef<CTattooDef>(CDefPointer*) @ 0x005B1EFC (manifest "GetSubDef<CAbilityDef>", propagated;
// its bool result is ignored), the defs' slot 1 on release.
// Shape: each Tattoos element is copied into a CDefPointer local (null-tested AddRef / release); the sub-def out pointer starts
// null in the `push ecx` frame word and is released by hand with no null test (`mov eax,[ecx+4] ; dec eax ; mov [ecx+4],eax`),
// the permanent flag and its reference count both loaded before the branch; the found arm reads the area before both releases.
// Layout: retail Tattoos +0x1c (12-byte vector of CDefPointer<const CThingBaseDef>); the tattoo sub-def: permanent flag +0x3d,
// covered area +0x40 (descriptive names).
// B_SH_TATTOO (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; 0x005B1EFC is called with its real body.
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CTATTOODEF_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_TYPENAME
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTattooDef.h"
#include "engine/CGameDefinitionManager.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroMorph.h"

long CTCHeroMorph::HasAPermanentTattooCoveringArea() const
{
    for (std::vector<CDefPointer<const CThingBaseDef> >::const_iterator it = Tattoos.begin(); it != Tattoos.end(); ++it) {
        CDefPointer<const CThingBaseDef> def = *it;
        CDefPointer<const CTattooDef> tattoo;
        def->GetSubDef(&tattoo);
        if (tattoo->Permanent)
            return tattoo->CoversBodyAreaFlags;
    }
    return 0;
}
