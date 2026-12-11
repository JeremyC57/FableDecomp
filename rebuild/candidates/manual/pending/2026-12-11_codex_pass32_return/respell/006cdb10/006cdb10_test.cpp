#include <cassert>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CNAVIGATOREXTERNALINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/CGroundNavigatorExternalInterface.h"
#ifndef FABLE_TEST_LINK_SUBJECT
#include "006cdb10.cpp"
#endif
typedef CGroundNavigatorExternalInterface NavClass;
#include "../004df4a3/width_fixture.h"
static float width(const CNavigatorExternalInterface& nav) { return nav.GetForwardNavigationWidthExtension(); }
int main() {
    for(int i=-512;i<512;++i) {
        CGroundNavigatorExternalInterface nav;
        nav.Creature=0; nav.Radius=i/8.0f;
        unsigned char before[sizeof nav]; memcpy(before,&nav,sizeof nav);
        float result=width(nav); unsigned bits; memcpy(&bits,&result,sizeof bits);
        assert(bits==0x40200000 && !memcmp(before,&nav,sizeof nav));
    }
    puts("1024 virtual calls; exact float bits and receiver bytes checked");
    puts("006cdb10_TEST PASS");
}
