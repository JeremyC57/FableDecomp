#include <cassert>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CNAVIGATOREXTERNALINTERFACE_INLINE_DTOR
#include "engine/CObstacleNavigatorExternalInterface.h"
#ifndef FABLE_TEST_LINK_SUBJECT
#include "004df4a3.cpp"
#endif
class CThing { public: unsigned id; };
CObstacleNavigatorExternalInterface::CObstacleNavigatorExternalInterface(CThing& thing) : Obstacle(&thing) {}
CObstacleNavigatorExternalInterface::~CObstacleNavigatorExternalInterface() {}
typedef CObstacleNavigatorExternalInterface NavClass;
#include "width_fixture.h"
static float width(const CNavigatorExternalInterface& nav) { return nav.GetForwardNavigationWidthExtension(); }
int main() {
    CThing things[32];
    for(unsigned i=0;i<1024;++i) {
        CThing& thing=things[i%32]; thing.id=i;
        CObstacleNavigatorExternalInterface nav(thing);
        unsigned char before[sizeof nav]; memcpy(before,&nav,sizeof nav);
        float result=width(nav); unsigned bits; memcpy(&bits,&result,sizeof bits);
        assert(bits==0x40200000 && thing.id==i && !memcmp(before,&nav,sizeof nav));
    }
    puts("1024 virtual calls; exact float bits and receiver bytes checked");
    puts("004df4a3_TEST PASS");
}
