#ifndef FABLE_ENGINE_LHA_CGAMEMAP_H
#define FABLE_ENGINE_LHA_CGAMEMAP_H
// LHA::CGameMap: the map interface LHA::CInitialiseAtmosOptions::GameMap points at. FableWin TPI (class LHA::CGameMap, size 4): two pure
// slots, no destructor. The game's implementation is CGameMapInterface (RTTI .?AVCGameMapInterface@@, vtable 0x0129D288).
namespace LHA {
class CGameMap {
public:
    virtual float GetHeightAt(float x, float y) = 0;                                       // slot 0
    virtual unsigned int GetAtmosphereIndexAt(float x, float y) = 0;                       // slot 1 (+0x04)
};
}
#endif
