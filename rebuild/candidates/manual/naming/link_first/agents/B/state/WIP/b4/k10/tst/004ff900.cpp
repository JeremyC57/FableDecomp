// Behaviour test for 0x004FF900 CWorldMap::RegisterScriptedMapBrush: the map ID is stored under the brush's name; registering the same name again replaces it.
#include <cstdio>
#include <cstring>

class CScriptedMapBrush {
public:
    CScriptedMapBrush(const char* name) : BrushName(name) {}
    const char* GetName() const { return BrushName; }                 // 0x0082E250
private:
    const char* BrushName;
};

struct CNameToMapId {                                                 // map<CCharString, long>
    const char* names[8];
    long ids[8];
    int count;
    CNameToMapId() : count(0) {}
    long& operator[](const char* name)                                // 0x00519230
    {
        for (int i = 0; i < count; ++i)
            if (std::strcmp(names[i], name) == 0) return ids[i];
        names[count] = name;
        ids[count] = 0;
        return ids[count++];
    }
};

class CWorldMap {
public:
    char pad[0x14];
    CNameToMapId LoadedScriptedMapBrushes;
    void RegisterScriptedMapBrush(long map_id, const CScriptedMapBrush& brush) { LoadedScriptedMapBrushes[brush.GetName()] = map_id; }
};

int main()
{
    CWorldMap world;
    CScriptedMapBrush bridge("BRIDGE"), wall("WALL");
    world.RegisterScriptedMapBrush(41, bridge);
    world.RegisterScriptedMapBrush(7, wall);
    world.RegisterScriptedMapBrush(42, bridge);
    if (world.LoadedScriptedMapBrushes.count == 2 && world.LoadedScriptedMapBrushes["BRIDGE"] == 42 && world.LoadedScriptedMapBrushes["WALL"] == 7) {
        printf("BEHAVIOUR_OK\n");
        return 0;
    }
    printf("BEHAVIOUR_FAIL\n");
    return 1;
}
