// CMap::DrawGetSeaLevel @ 00827870
// Leaf: ?DrawGetSeaLevel@CMap@@UBEMM@Z
// retail: fld dword ptr [ecx+0x1d08]; ret 4
// float member getter; ret 4 => one unused stack arg cleaned.

class CMap { public:
    char pad[0x1d04];
    float seaLevel; // +0x1d08

    public: virtual float DrawGetSeaLevel(float) const;};

// this in ECX (self), one unused stack arg (occupies caller cleanup -> ret 4).
float CMap::DrawGetSeaLevel(float) const
{
    return this->seaLevel;
}
