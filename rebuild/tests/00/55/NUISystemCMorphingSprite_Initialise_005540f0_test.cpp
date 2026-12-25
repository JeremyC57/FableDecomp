// Behaviour test for NUISystem::CMorphingSprite::Initialise (0x005540F0): the base class is initialised first, then SpriteGraphicIndex is 0.
#include <cstdio>
static int g_order = 0;
struct CSpriteModel { int BaseOrder; CSpriteModel() : BaseOrder(0) {} void Initialise() { BaseOrder = ++g_order; } };
struct CMorphingSpriteModel : CSpriteModel {
    long SpriteGraphicIndex;
    void Initialise() { CSpriteModel::Initialise(); SpriteGraphicIndex = 0; }
};
int main()
{
    CMorphingSpriteModel s; s.SpriteGraphicIndex = 5; s.Initialise();
    if (s.SpriteGraphicIndex != 0 || s.BaseOrder != 1) { std::printf("BAD\n"); return 1; }
    s.SpriteGraphicIndex = -1; s.Initialise();
    if (s.SpriteGraphicIndex != 0 || s.BaseOrder != 2) { std::printf("BAD\n"); return 1; }
    std::printf("MEMCLEAR_OK\n"); return 0;
}
