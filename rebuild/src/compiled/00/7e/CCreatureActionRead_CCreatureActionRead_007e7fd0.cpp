// Leaf: ??0CCreatureAction_Read@@QAE@AAVCThingCreatureBase@@ABVCWideString@@@Z
#define FABLE_RETAIL_READ_ACTION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_Read.h"
#include "engine/CSoundPair.h"

CCreatureAction_Read::CCreatureAction_Read(CThingCreatureBase& owner, const CWideString& textTag)
    : CCreatureActionBase(owner, 0.0f, 0.0f, GetRandomAnimFromName(owner, "STANDARD_CAST"), CSoundPair(), 0, 0)
    , TextTag(textTag)
{
}
CCreatureActionBase* CCreatureAction_Read::Clone() const { return new CCreatureAction_Read(*this); }
