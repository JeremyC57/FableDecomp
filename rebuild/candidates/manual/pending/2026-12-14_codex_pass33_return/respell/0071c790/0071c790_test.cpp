#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_HERO_ACTIVATE_PASS33
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"

static unsigned long component[48], display[24], engineData[8], heroMorph[64];
static CIEngine* engine = reinterpret_cast<CIEngine*>(engineData);
static CTCHeroMorph* active = reinterpret_cast<CTCHeroMorph*>(heroMorph);
CMainGameComponent* CMainGameComponent::PMainGameComponent = reinterpret_cast<CMainGameComponent*>(component);
static unsigned long word(const void* p) { return reinterpret_cast<unsigned long>(p); }

static void scene()
{
    component[10] = word(display);
    display[11] = word(engine);
}

static unsigned initial;
void CTCHeroMorph::InitialiseCustomTattoos() const
{
    assert(this == active && !initial);
    assert(reinterpret_cast<const unsigned char*>(this)[0x3d] == 1);
    ++initial;
}

static unsigned uploads;
void CTCAppearanceMorphBase::UploadTextureMorphsToEngine(CIEngine& out,
        const std::set<long>* entries, bool force, float value)
{
    assert(this == active && &out == engine && !entries && !force && value == 0);
    assert(initial == 1 && !uploads);
    ++uploads;
}

int main()
{
    scene();
    for (unsigned seed=0;seed<4096;++seed) {
        unsigned char* data = reinterpret_cast<unsigned char*>(heroMorph);
        memset(data, seed%251, sizeof heroMorph);
        data[0x3d] = static_cast<unsigned char>(seed%2);
        initial = uploads = 0;
        active->CTCHeroMorph::OnInitialActivate();
        assert(initial == 1 && uploads == 1 && data[0x3d] == 1);
        for (unsigned i=0;i<sizeof heroMorph;++i) if (i!=0x3d) assert(data[i] == seed%251);
    }
    puts("0071c790_TEST PASS 4096 activation, change flag and texture refresh cycles");
    return 0;
}
