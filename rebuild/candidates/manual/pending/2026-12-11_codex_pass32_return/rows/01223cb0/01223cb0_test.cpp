#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
extern const float* ObservePointCallFriendDistance();
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#else
#define FABLE_RETAIL_CCHARSTRING
#include "../src/compiled/00/98/OpinionReactionBehaviourConstants.inc"
const float* ObservePointCallFriendDistance() { return &POINT_CALL_FRIEND_DISTANCE; }
#endif

static unsigned int constructs;
static unsigned int destructs;
static bool error;
static CCharString* registered;

static void CheckShutdown()
{
    if (constructs!=1 || destructs!=1 || error) exit(2);
    puts("01223cb0_TEST PASS");
}

CCharString::CCharString(const char* text,long length)
{
    if (length!=-1 || strcmp(text,"OPINION_REACTION_MANAGER_INSTANCE") || *ObservePointCallFriendDistance()!=0.0f) error=true;
    registered=this;
    ++constructs;
    atexit(CheckShutdown);
}
CCharString::~CCharString()
{
    if (this!=registered || *ObservePointCallFriendDistance()!=5.0f) error=true;
    ++destructs;
}

int main()
{
    if (constructs!=1 || destructs || error || *ObservePointCallFriendDistance()!=5.0f) return 1;
    return 0;
}
