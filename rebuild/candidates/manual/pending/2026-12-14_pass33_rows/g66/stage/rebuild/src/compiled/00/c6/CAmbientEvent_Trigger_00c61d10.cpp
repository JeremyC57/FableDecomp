// Flags: /O2 /Oy /W3
// Leaf: ?Trigger@CAmbientEvent@@QAEXPAVCAmbientEmitter@@@Z
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_VOICE_PARAMS_CALLED_PASS33
#include "libpk/CAmbientEvent.h"
extern "C" __declspec(dllimport) int __cdecl rand(void);
void CAmbientEvent::Trigger(CAmbientEmitter* emitter)
{
    if (emitter->Cells.GetCount() == 0)
        return;
    if (Random) {
        unsigned long index = (unsigned long)((float)(emitter->Cells.GetCapacity() * rand()) * (1.0f / 32767.0f));
        if (index >= emitter->Cells.GetCount())
            return;
    }
    if (emitter->GetVolume() <= 0.0f)
        return;
    CPKVoiceParams params;
    params.Gain = emitter->GetVolume();
    if (!Random)
        params.Gain *= emitter->Zone->Cube.GetLevel();
    params.EmitterId = 0x45;
    params.Is3D = 1;
    CAmbientZone* zone = emitter->Zone;
    if (zone->Scene->Grid.World->UseDistanceRange) {
        params.SetMinDistance(zone->DistanceRange.GetX());
        params.SetMaxDistance(emitter->Zone->DistanceRange.GetY());
    }
    params.SetScale(1.0f);
    emitter->Definition->ApplyTo(params, true, true);
    const CSequenceItem* item = emitter->Zone->Scene->Lookup(emitter->Cells.GetRandom());
    SPosition2D pos;
    pos.X = item->Offset.X;
    pos.Y = item->Offset.Y;
    {
        CIndexedValue offset = { emitter->Zone->Scene->Grid.CellOrigin.GetXY() };
        pos.Add(offset);
    }
    C3DVector xyz;
    xyz.X = (emitter->Zone->Scene->Grid.CellSize * ((float)rand() * (1.0f / 32767.0f))) + pos.X;
    xyz.Y = (emitter->Zone->Scene->Grid.CellSize * ((float)rand() * (1.0f / 32767.0f))) + pos.Y;
    xyz.Z = emitter->Zone->Scene->Grid.World->GetTrackHeight(pos);
    CFloatPair range = { emitter->Zone->HeightRange.X, emitter->Zone->HeightRange.Y };
    float span = range.Y - range.X;
    float heightOffset = (span * ((float)rand() * (1.0f / 32767.0f))) + range.X;
    xyz.Z = (heightOffset + xyz.Z);
    params.Position.Position = xyz;
    params.Position.Relative = false;
    GetEventManager(emitter)->Play(reinterpret_cast<long>(SoundDefinition), 0, &params);
}
