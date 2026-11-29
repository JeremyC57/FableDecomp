// CEngineLandscapeMap::ReleaseDefaultPoolSurfaces  0x00bdc040
// Leaf: ?ReleaseDefaultPoolSurfaces@CEngineLandscapeMap@@QAEXXZ
// this-call void(CEngineLandscapeMap*)

struct ISurface {
    // vtable slot 0 is a __fastcall virtual taking one int arg
    virtual void Slot0(int a) = 0;
};

class CEngineLandscapeMap { public:
    char pad0[4];
    ISurface* surface;   // +0x04
    char pad1[0x5d - 0x08];
    unsigned char flag;  // +0x5d
    void ReleaseDefaultPoolSurfaces();
};

void CEngineLandscapeMap::ReleaseDefaultPoolSurfaces()
{
    CEngineLandscapeMap* self = this;
    if (self->flag) {
        ISurface* s = self->surface;
        if (s) {
            s->Slot0(1);
        }
        self->surface = 0;
    }
}
// Flatten route (flatten_pilot v5, NF330): CEngineLandscapeMap_ReleaseDefaultPoolSurfaces -> CEngineLandscapeMap::ReleaseDefaultPoolSurfaces, the PDB member (NF499 pdb2 identity basis: both PDB name sets, one overload, the catalog label); class model: the row's local class model.
