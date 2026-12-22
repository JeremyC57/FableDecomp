// CTCTavernTable::GetTankardName() -- the tankard object name for this table: the high-quality "OBJECT_TG_TANKARD_01" or the village "OBJECT_VILLAGE_TAVERN_TANKARD"
// Leaf: ?GetTankardName@CTCTavernTable@@QAE?AVCCharString@@XZ
// Retail: Fable.exe @ 0x007B8680, 144 bytes (`ret 4`, CCharString by hidden pointer).
// Callees: CDefClassBase::GetSubDef<CTavernTableDef>(CDefPointer*) 0x007B9700 on the owner's def class (CThing+0x70; the
//          manifest template label is propagated); CCharString::CCharString(const char*, long) 0x0099EBF0 (one per arm),
//          CCharString::CCharString(const CCharString&) 0x0099EC30 (into the return slot), CCharString::~CCharString
//          0x0099EAE0 (each arm's temporary, under the ebx construction flags); the def's slot 1 on release.
//          Strings 0x0126DB24 "OBJECT_TG_TANKARD_01", 0x0126DB04 "OBJECT_VILLAGE_TAVERN_TANKARD".
// Layout: Ego_r.pdb CTavernTableDef::HighQualityTankards +0x26 (holds in retail).
// Shape: `return cond ? CCharString(a) : CCharString(b);` -- each arm builds its own temporary (flag bits 1/2 in ebx),
//        the result is copy-constructed and the live temporary destroyed by flag; the def is read once into edi and
//        released by hand without a null test.
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x007B9700 is called under the home row's own name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTAVERNTABLEDEF
#define FABLE_RETAIL_CTCTAVERNTABLE_FULL_LAYOUT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTavernTableDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCTavernTable.h"

CCharString CTCTavernTable::GetTankardName()
{
    CDefPointer<const CTavernTableDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    return def->HighQualityTankards ? CCharString("OBJECT_TG_TANKARD_01") : CCharString("OBJECT_VILLAGE_TAVERN_TANKARD");
}
