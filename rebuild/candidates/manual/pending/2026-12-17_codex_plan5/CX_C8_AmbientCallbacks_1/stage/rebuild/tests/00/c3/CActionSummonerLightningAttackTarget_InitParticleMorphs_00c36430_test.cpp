// CAmbientZone::UpdateLevel uses the grid rate, elapsed time and caller's vector.
#include <cstdio>
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_ZONE_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_AMBIENT_CUBE_UPDATELEVEL
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CAmbientEvent.h"

void CAmbientZone::UpdateLevel(const C3DVector& factors)
{
    Cube.UpdateLevel(1000.0f / Scene->Grid.World->Link->Holder->UpdateRate);
    Cube.InterpolateLevel(factors, Scene->Grid.World->InterpolationTime);
    UpdateEmitters();
}

static float Scale;
static const C3DVector* Factors;
static float Time;
static int Updates;
void CAmbientCube::UpdateLevel(float dt) { Scale = dt; }
void CAmbientCube::InterpolateLevel(const C3DVector& factors, float time) { Factors = &factors; Time = time; }
void CAmbientZone::UpdateEmitters() { ++Updates; }

int main()
{
    CGridListenerHolder holder;
    holder.UpdateRate = 250.0f;
    CGridListenerLink link;
    link.Holder = &holder;
    CGridCursorWorld world;
    world.Link = &link;
    world.InterpolationTime = 0.5f;

    static unsigned long SceneStorage[(sizeof(CAmbientScene) + 3) / 4];
    static unsigned long ZoneStorage[(sizeof(CAmbientZone) + 3) / 4];
    CAmbientScene* scene = reinterpret_cast<CAmbientScene*>(SceneStorage);
    scene->Grid.World = &world;
    CAmbientZone* zone = reinterpret_cast<CAmbientZone*>(ZoneStorage);
    zone->Scene = scene;
    C3DVector f(0.25f, 0.5f, 0.75f);
    zone->UpdateLevel(f);
    if (Scale != 4.0f || Factors != &f || Time != 0.5f || Updates != 1) {
        std::printf("00c36430_TEST FAIL\n");
        return 1;
    }
    std::printf("00c36430_TEST PASS\n");
    return 0;
}
