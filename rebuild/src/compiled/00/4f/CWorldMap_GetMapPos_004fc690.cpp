// Leaf: ?GetMapPos@CWorldMap@@UBE?AVC2DCoordI@@J@Z
// CWorldMap::GetMapPos  @ 0x004fc690  __fastcall, returns C2DCoordI by value
class C2DCoordI { public:
    long x;
    long y;
    C2DCoordI() {}
    C2DCoordI(long ix, long iy) : x(ix), y(iy) {}
};

struct MapEntry {
    long a;       // +0x00
    long b;       // +0x04
    long pad[16]; // stride = 72 bytes (index scaled by 9*8)
};

class CWorldMap { public:
    // N3 S1_LV1: the RTTI slot self ?GetMapPos@CWorldMap@@UBE?AVC2DCoordI@@J@Z (Ego_r + FableWin): virtual const; the vptr replaces f0.
    virtual C2DCoordI GetMapPos(long index) const;
    long f4;
    long World;
    long Component;
    long PThingMapManager;
    long f14;
    long f18;
    long f1c;
    MapEntry* f20;   // +0x20

};

C2DCoordI CWorldMap::GetMapPos(long index) const
{
    return C2DCoordI(this->f20[index].a, this->f20[index].b);
}