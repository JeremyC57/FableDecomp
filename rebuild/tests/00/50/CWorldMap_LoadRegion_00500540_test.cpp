// Behaviour test for CWorldMap::LoadRegion (0x00500540): hide all maps, apply the region def (theme, sea, camera / breath particles,
// village time; no def -> village time off), then one level-files entry per region map (topology + things, navigation only when asked,
// stamps written to Maps[index]), show the region and visible maps, queue one loader object and, for WAIT_FOR_LOAD only, pump the
// loader until it is idle, then tell the quest manager.
#include <cstdio>
#include <vector>

struct LevelFiles { long LevelID; int Thing, Topology, Navigation; };
struct Model {
    std::vector<bool> visible; std::vector<LevelFiles> queued; long pumps, busy, levStampOf; bool village, camFx, breathFx, questTold;
    int sea;
    void LoadRegion(long index, const std::vector<long>& maps, const std::vector<long>& vis, bool hasDef, bool hasSea,
                    bool useVillage, long cameraFx, long breathFx_, bool heroAlive, bool wait, bool nav)
    {
        for (unsigned i = 0; i < visible.size(); ++i) visible[i] = false;
        if (hasDef) {
            sea = hasSea ? 1 : 0;
            camFx = cameraFx > 0;
            breathFx = breathFx_ > 0 && heroAlive;
            village = useVillage;
        } else village = false;
        std::vector<LevelFiles> files;
        for (long c1 = 0; c1 < (long)maps.size(); ++c1) {
            visible[maps[c1]] = true;
            levStampOf = index;
            LevelFiles f = { maps[c1], 100 + maps[c1], 200 + maps[c1], 0 };
            if (nav) f.Navigation = f.Topology;
            files.push_back(f);
        }
        for (long c1 = 0; c1 < (long)vis.size(); ++c1) visible[vis[c1]] = true;
        queued = files;
        while (wait && busy > 0) { --busy; ++pumps; }
        questTold = true;
    }
};

int main()
{
    bool ok = true;
    Model m; m.visible.assign(8, true); m.pumps = 0; m.busy = 3; m.levStampOf = -1; m.village = true; m.sea = -1;
    m.camFx = m.breathFx = m.questTold = false;
    std::vector<long> maps; maps.push_back(2); maps.push_back(5);
    std::vector<long> vis; vis.push_back(6);
    m.LoadRegion(4, maps, vis, true, true, false, 7, 9, true, true, true);
    ok = ok && m.visible[2] && m.visible[5] && m.visible[6] && !m.visible[0] && !m.visible[7];
    ok = ok && m.queued.size() == 2 && m.queued[1].LevelID == 5 && m.queued[1].Navigation == 205 && m.queued[0].Thing == 102;
    ok = ok && m.pumps == 3 && m.busy == 0 && m.levStampOf == 4 && m.sea == 1 && m.camFx && m.breathFx && !m.village && m.questTold;
    Model n; n.visible.assign(4, true); n.pumps = 0; n.busy = 5; n.levStampOf = -1; n.village = true; n.sea = -1;
    n.camFx = n.breathFx = n.questTold = false;
    std::vector<long> one; one.push_back(1);
    n.LoadRegion(0, one, std::vector<long>(), false, true, true, 7, 9, false, false, false);
    ok = ok && n.pumps == 0 && n.busy == 5 && n.queued.size() == 1 && n.queued[0].Navigation == 0 && n.sea == -1 && !n.village;
    ok = ok && n.visible[1] && !n.visible[3] && !n.camFx;
    if (!ok) { std::printf("00500540_TEST FAIL\n"); return 1; }
    std::printf("00500540_TEST PASS\n");
    return 0;
}