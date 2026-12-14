#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_TEST_LINK_SUBJECT
#include "01223c90.cpp"
const float* ObservePointCallFriendDistance() { return &POINT_CALL_FRIEND_DISTANCE; }
static unsigned int constructs;
static unsigned int destructs;
static bool error;
static CCharString* registered;

static void CheckShutdown()
{
    if (constructs!=1 || destructs!=1 || error) exit(2);
    puts("01223c90_TEST PASS");
}

inline CCharString::CCharString(const char* text,long length)
{
    if (length!=-1 || strcmp(text,"OPINION_REACTION_MANAGER_INSTANCE") || *ObservePointCallFriendDistance()!=0.0f) error=true;
    registered=this;
    ++constructs;
    atexit(CheckShutdown);
}
inline CCharString::~CCharString()
{
    if (this!=registered || *ObservePointCallFriendDistance()!=5.0f) error=true;
    ++destructs;
}

int main()
{
    if (constructs!=1 || destructs || error || *ObservePointCallFriendDistance()!=5.0f) return 1;
    return 0;
}
