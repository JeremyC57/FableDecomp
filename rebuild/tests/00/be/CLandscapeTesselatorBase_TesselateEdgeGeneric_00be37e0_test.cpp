// Behaviour test for CLandscapeTesselatorBase::TesselateEdgeGeneric (0x00BE37E0): a copy of the row's logic on stand-alone types.
// The edge's old bridge buffers are deleted and cleared; the strip starts at the patch corner (x + width for RIGHT, y + height for
// BOTTOM), with the along-X flag for LEFT / RIGHT, the right/top flag for RIGHT / TOP, and the opposite edge; the index buffer is
// locked around the virtual TesselateEdge; the bridge build's result is returned; both bridge arrays are emptied afterwards.
#include <stdio.h>
enum Side { LEFT = 0, RIGHT = 1, TOP = 2, BOTTOM = 3 };
struct Buf { int deleted; };
struct Data {
    long WorldX, WorldY, Width, Height; int locked, unlocked; unsigned short idx[4];
    Buf* BridgeIndex[4]; Buf* BridgeVertex[4];
};
struct Tess {
    Data* D; int bridgeSize, vertexSize; long sx, sy; bool lr, rt; int opp; unsigned short* pi; bool buildResult; int builtEdge;
    void TesselateEdge(void*, long x, long y, bool a, bool b, int o, unsigned short* p) { sx = x; sy = y; lr = a; rt = b; opp = o; pi = p; }
    bool Build(int e) { builtEdge = e; return buildResult; }
    bool Generic(Side edge, void* strip)
    {
        Buf* bi = D->BridgeIndex[edge];
        if (bi) { bi->deleted++; D->BridgeIndex[edge] = 0; }
        Buf* bv = D->BridgeVertex[edge];
        if (bv) { bv->deleted++; D->BridgeVertex[edge] = 0; }
        long world_x = D->WorldX, world_y = D->WorldY;
        bool is_left_right_edge = false, is_right_top_edge = false;
        long strip_x = world_x, strip_y = world_y;
        int opposite_edge;
        if (edge == LEFT) { opposite_edge = RIGHT; is_left_right_edge = true; }
        else if (edge == RIGHT) { opposite_edge = LEFT; strip_x += D->Width; is_left_right_edge = true; is_right_top_edge = true; }
        else if (edge == TOP) { opposite_edge = BOTTOM; is_right_top_edge = true; }
        else { opposite_edge = TOP; strip_y += D->Height; }
        D->locked++;
        TesselateEdge(strip, strip_x, strip_y, is_left_right_edge, is_right_top_edge, opposite_edge, D->idx);
        D->unlocked++;
        bool success = Build(edge);
        bridgeSize = 0;
        vertexSize = 0;
        return success;
    }
};

int main()
{
    int fails = 0;
    Buf b1 = { 0 }, b2 = { 0 };
    Data d = { 100, 200, 16, 32, 0, 0, { 0 }, { 0 }, { 0 } };
    d.BridgeIndex[RIGHT] = &b1; d.BridgeVertex[RIGHT] = &b2;
    Tess t = { &d, 9, 9, 0, 0, false, false, -1, 0, true, -1 };
    if (!t.Generic(RIGHT, 0)) ++fails;
    if (b1.deleted != 1 || b2.deleted != 1 || d.BridgeIndex[RIGHT] || d.BridgeVertex[RIGHT]) ++fails;
    if (t.sx != 116 || t.sy != 200 || !t.lr || !t.rt || t.opp != LEFT || t.pi != d.idx || t.builtEdge != RIGHT) ++fails;
    if (t.bridgeSize != 0 || t.vertexSize != 0 || d.locked != 1 || d.unlocked != 1) ++fails;
    t.buildResult = false;
    if (t.Generic(BOTTOM, 0)) ++fails;
    if (t.sx != 100 || t.sy != 232 || t.lr || t.rt || t.opp != TOP || b1.deleted != 1) ++fails;
    t.Generic(LEFT, 0);
    if (t.sx != 100 || t.sy != 200 || !t.lr || t.rt || t.opp != RIGHT) ++fails;
    t.Generic(TOP, 0);
    if (t.sx != 100 || t.sy != 200 || t.lr || !t.rt || t.opp != BOTTOM) ++fails;
    printf(fails ? "00be37e0_TEST FAIL\n" : "00be37e0_TEST PASS\n");
    return fails ? 1 : 0;
}