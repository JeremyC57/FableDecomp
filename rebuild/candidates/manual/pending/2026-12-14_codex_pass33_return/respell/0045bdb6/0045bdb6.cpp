// Leaf: ??4CMessageEventDef@@QAEAAV0@ABV0@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMESSAGEEVENTDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CMESSAGEEVENTDEF_RTTI_DECLS
#define FABLE_RETAIL_MESSAGE_DEF_ASSIGN_PASS33
#include "engine/CMessageEventDef.h"
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif

CMessageEventDef& CMessageEventDef::operator=(const CMessageEventDef& other)
{
    CParentDefClassBase::operator=(other);
    MaxSeenRadius = other.MaxSeenRadius;
    MaxHeardRadius = other.MaxHeardRadius;
    Lifespan = other.Lifespan;
    ReactionSpeechType = other.ReactionSpeechType;
    Type = other.Type;
    return *this;
}
