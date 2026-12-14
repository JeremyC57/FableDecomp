// Leaf: ?GetDeedType@CTCTrespasser@@ABE?AW4EOpinionDeedType@@J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTRESPASSER
#define FABLE_RETAIL_CTCTRESPASSER_FRAMEUPDATE
#define FABLE_RETAIL_STLP_LIST
#include "engine/ETCInterfaceType.h"
#include "engine/CTCTrespasser.h"
#include "engine/EOpinionDeedType.h"
#ifndef FABLE_TEST_TRESPASSER_DECLARATIONS
EOpinionDeedType CTCTrespasser::GetDeedType(long index) const
{
    switch (index) {
    case 0: return OPINION_DEED_TYPE_CRIME_TRESPASS_FIRST;
    case 1: return OPINION_DEED_TYPE_CRIME_TRESPASS_SECOND;
    case 2: return OPINION_DEED_TYPE_CRIME_TRESPASS_THIRD;
    }
    return OPINION_DEED_TYPE_NONE;
}

#endif
