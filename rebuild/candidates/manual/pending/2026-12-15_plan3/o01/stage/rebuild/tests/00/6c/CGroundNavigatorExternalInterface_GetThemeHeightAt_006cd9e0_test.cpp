// Test for 0x006CD9E0 CGroundNavigatorExternalInterface::GetThemeHeightAt (naming plan 3 kit o01). FABLE_TEST_LINK_SUBJECT: the row source is
// not compiled here; GetThemeHeightAt is declared by the shared header and the test links with the row object. Its two out-of-line
// callees are fixtures: CThing::PeekWorldMap 0x004C79E0 (checks it is called on the interface's Creature, returns a world-map buffer) and
// CWorldMap::GetThemeSizeZAt (checks the map and the position reference, returns the height under test). Objects are raw buffers laid out as
// the row reads them: the interface's Creature at +0x04.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_LINESEGMENT
#include "fable_string.h"
#include "engine/CGroundNavigatorExternalInterface.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CWorldMap.h"
#include <assert.h>
#include <stdio.h>

namespace {
    unsigned long iface_words[3];
    unsigned long creature_words[64];
    unsigned long world_words[4];
    unsigned long position_words[3];
    unsigned long step;
    float height;
}

const CWorldMap& CThing::PeekWorldMap() const
{
    assert(this == reinterpret_cast<const CThing*>(creature_words) && step++ == 0);
    return *reinterpret_cast<const CWorldMap*>(world_words);
}

float CWorldMap::GetThemeSizeZAt(const C3DVector& pos) const
{
    assert(this == reinterpret_cast<const CWorldMap*>(world_words));
    assert(&pos == reinterpret_cast<const C3DVector*>(position_words) && step++ == 1);
    return height;
}

int main()
{
    iface_words[1] = reinterpret_cast<unsigned long>(creature_words);
    const CGroundNavigatorExternalInterface* iface = reinterpret_cast<const CGroundNavigatorExternalInterface*>(iface_words);
    const C3DVector& pos = *reinterpret_cast<const C3DVector*>(position_words);
    const float values[] = {-230.125f, -0.25f, 0.0f, 0.5f, 99.125f};
    for (int i = 0; i < 5; ++i) {
        step = 0;
        height = values[i];
        float result = iface->CGroundNavigatorExternalInterface::GetThemeHeightAt(pos);
        assert(result == values[i] && step == 2);
    }
    printf("PASS_006cd9e0\n");
    return 0;
}
