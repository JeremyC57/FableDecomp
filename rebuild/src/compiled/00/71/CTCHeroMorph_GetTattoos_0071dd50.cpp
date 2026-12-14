// CTCHeroMorph::GetTattoos(vector<CDefPointer<const CTattooDef> >& tattoos) const -- refill the caller's vector with the tattoo sub-defs of the hero's tattoo thing defs
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071DD50, 196 bytes (`ret 4`). The catalog row says "CTCObjectAugmentations::GetDamageMultiplier"
//   (propagated): `this` holds a vector of CThingBaseDef pointers at +0x1c (CTCHeroMorph::Tattoos, PDB +0x2c: the two lists
//   before it are 4 bytes in retail), the callers are CTCHeroMorph/CTCInventoryTrade code (0x0057D42F, 0x0059FCE6) and the PDB
//   has ?GetTattoos@CTCHeroMorph@@QBEXAAV?$vector@V?$CDefPointer@$$CBVCTattooDef@@@@...@@@Z.
// Callees: STLport vector clear() = erase(begin(), end()): `__copy_ptrs(.., __false_type)` = the random-access
//   `__copy(first, last, result, random_access_iterator_tag(), (ptrdiff_t*)0)` @ 0x0071FB80 (`__fastcall`; the manifest's
//   Dinkumware `_Move` label is propagated) + `_Destroy` = `__destroy_aux(first, last, __false_type())` @ 0x00580A0B
//   (`__fastcall`; landed under a propagated `_Destroy_range<..CFlash>` label), reserve @ 0x00721800,
//   CDefClassBase::GetSubDef<const CTattooDef> @ 0x005B1EFC (labelled GetSubDef<CAbilityDef>), _M_insert_overflow
//   @ 0x00721B10 (push_back's grow path), the def release through vtable slot 1.
// Fix (FINDINGS chunk 390): the clear() callees, the tags and the caller's vector were modelled as Dinkumware (_Move /
//   _Destroy_range / {first, last, end}); retail's STL is STLport 4.x, so they now carry the STLport names. The same-TU
//   noinline bodies of GetSubDef and _M_insert_overflow remain codegen stand-ins (see Tried).
// Tried: holder-released def (speed), the same under optimize("s") (everything out of line, frame pointer).
//   Next: lane gap: one dead parameter slot shared by the push_back value and its tag (GOTCHAS chunks 203-204).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU body of GetSubDef (retail instantiates it in this TU): fetch the def, then assign it to the out pointer the way
//   CDefPointer::operator= does (read the old pointer, release it when different, store the new one).
//   Same-TU stand-in body of the vector growth member (_M_insert_overflow, instantiated in retail's TU): the new storage receives the value
//   read through its const reference; the empty tag is never touched.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0071dd50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetTattoos@CTCHeroMorph@@QBEXAAV?$vector@V?$CDefPointer@$$CBVCTattooDef@@@@V?$allocator@V?$CDefPointer@$$CBVCTattooDef@@@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3 /Gr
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

void CTCHeroMorph::GetTattoos(std::vector<CDefPointer<const CTattooDef> >& tattoos) const
{
    tattoos.clear();
    tattoos.reserve(Tattoos.size());
    for (unsigned long i = 0; i < Tattoos.size(); ++i) {
        CDefPointer<const CTattooDef> tattoo;
        Tattoos[i]->GetSubDef(&tattoo);
        tattoos.push_back(tattoo);
    }
}
