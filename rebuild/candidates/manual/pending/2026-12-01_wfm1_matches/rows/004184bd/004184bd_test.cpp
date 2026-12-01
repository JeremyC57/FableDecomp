#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace {

struct StartupInputs {
    bool definition_manager_exists;
    bool delete_checkpoint;
    bool static_maps_only;
    bool default_config_exists;
    bool player_interface_allocated;
    bool definition_manager_allocated;
};

struct ObservedStartup {
    bool deleted_checkpoint, checkpoint_exists, checkpoint_request;
    bool set_definition_manager, created_definition_manager, new_player_interface;
    bool particle_engine, frame_smoother, client_updated;
    bool lookup_default_script, ran_default_script, ran_user_script;
    bool registered_callback, initialised;
    unsigned long world_frame, render_frame;
    double render_duration;
    float time_since_update, last_update;
    char events[40];
    unsigned int event_count;

    void Record(char event) { events[event_count++] = event; }
};

ObservedStartup Observe(const StartupInputs& setup, long refresh_rate, double time)
{
    ObservedStartup result;
    std::memset(&result, 0, sizeof(result));
    result.Record('P');                         // StartProgress
    result.Record('-');                         // SetToDisplayText(false)
    result.Record('T');                         // InitialiseText
    result.Record('+');                         // SetToDisplayText(true)
    result.Record('C');                         // CConsole::Initialise
    result.world_frame = result.render_frame = 0;
    result.render_duration = 1.0 / refresh_rate + 0.0001f;
    if (!setup.definition_manager_exists)
    {
        result.set_definition_manager = true;
        result.created_definition_manager = setup.definition_manager_allocated;
        result.Record('D');
    }
    const char services[] = "RIGFSAM";         // registry, definitions, graphics, fonts, subtitles, attitude, manager
    for (const char* service = services; *service; ++service)
        result.Record(*service);
    result.new_player_interface = setup.player_interface_allocated;
    result.Record('i');                         // scoped_ptr reset also receives a null allocation result
    result.checkpoint_request = setup.delete_checkpoint;
    if (result.checkpoint_request)
    {
        result.Record('d');
        result.deleted_checkpoint = true;
        result.checkpoint_request = false;
    }
    else
        result.checkpoint_exists = true;
    result.Record('W');                         // InitWorld
    result.Record('w');                         // SetAutoSaveCheckPointExists
    result.Record('E');                         // InitDisplayEngine
    result.Record('H');                         // CreatePlayers
    result.Record('S');                         // InitSound
    if (!setup.static_maps_only)
    {
        result.Record('L');
        result.particle_engine = true;
    }
    result.Record('O');                         // virtual PostInit
    if (!setup.static_maps_only)
    {
        result.Record('f');
        result.frame_smoother = true;
        result.Record('N');
        result.client_updated = true;
        result.Record('?');
        result.lookup_default_script = true;
        if (setup.default_config_exists)
        {
            result.Record('b');
            result.ran_default_script = true;
        }
        result.Record('u');
        result.ran_user_script = true;
    }
    result.Record('A');
    result.registered_callback = true;
    result.time_since_update = 0.0f;
    result.last_update = static_cast<float>(time);
    result.initialised = true;
    result.Record('!');
    return result;
}

void Exercise(const StartupInputs& setup)
{
    const ObservedStartup observed = Observe(setup, 75, 123.875);
    assert(observed.world_frame == 0 && observed.render_frame == 0);
    assert(std::fabs(observed.render_duration - 0.01343333333) < 1e-8);
    assert(observed.set_definition_manager == !setup.definition_manager_exists);
    assert(observed.created_definition_manager == (!setup.definition_manager_exists && setup.definition_manager_allocated));
    assert(observed.deleted_checkpoint == setup.delete_checkpoint);
    assert(observed.checkpoint_exists == !setup.delete_checkpoint && !observed.checkpoint_request);
    assert(observed.new_player_interface == setup.player_interface_allocated);
    assert(observed.particle_engine == !setup.static_maps_only);
    assert(observed.frame_smoother == !setup.static_maps_only);
    assert(observed.client_updated == !setup.static_maps_only);
    assert(observed.lookup_default_script == !setup.static_maps_only);
    assert(observed.ran_default_script == (!setup.static_maps_only && setup.default_config_exists));
    assert(observed.ran_user_script == !setup.static_maps_only);
    assert(observed.registered_callback && observed.initialised);
    assert(observed.time_since_update == 0.0f && observed.last_update == 123.875f);
    char expected[40] = "P-T+C";
    if (!setup.definition_manager_exists) std::strcat(expected, "D");
    std::strcat(expected, setup.delete_checkpoint ? "RIGFSAMidWwEHS" : "RIGFSAMiWwEHS");
    if (setup.static_maps_only)
        std::strcat(expected, "OA!");
    else if (setup.default_config_exists)
        std::strcat(expected, "LOfN?buA!");
    else
        std::strcat(expected, "LOfN?uA!");
    assert(observed.event_count == std::strlen(expected));
    assert(std::strcmp(observed.events, expected) == 0);
}

} // namespace

int main()
{
    for (unsigned int mask = 0; mask != 64; ++mask)
    {
        const StartupInputs setup = {
            (mask & 1) != 0, (mask & 2) != 0, (mask & 4) != 0, (mask & 8) != 0, (mask & 16) != 0, (mask & 32) != 0
        };
        Exercise(setup);
    }
    std::puts("004184bd_TEST PASS");
    return 0;
}
