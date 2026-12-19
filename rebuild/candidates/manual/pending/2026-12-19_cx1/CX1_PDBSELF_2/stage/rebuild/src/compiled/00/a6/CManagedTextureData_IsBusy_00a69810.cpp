// Leaf: ?IsBusy@CManagedTextureData@@QAE_NXZ
// CManagedTextureData::IsBusy  @ retail 0x00a69810
// __fastcall bool IsBusy(CManagedTextureData* this)
//
// Reads a "busy" flag at +0x4a; if set, re-queries the underlying
// resource object at +0x20 (CTexture::IsBusy at 0x9f9d50) and
// caches the result back into +0x4a; returns the flag.

// CX1 (link-first group 1): the +0x20 object is a CTexture and the query is Ego_r.pdb / FableWin.pdb ?IsBusy@CTexture@@QBE_NXZ
// (shared engine/CTexture.h, opt-in FABLE_RETAIL_CTEXTURE_ISBUSY).
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_ISBUSY
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CTexture.h"

class CManagedTextureData
{ public:
    char pad00[0x20];
    CTexture* resource;           // +0x20
    char pad24[0x4a - 0x24];
    bool busy;                    // +0x4a

    bool IsBusy();
};

bool CManagedTextureData::IsBusy()
{
    if (this->busy)
    {
        this->busy = this->resource->IsBusy();
    }
    return this->busy;
}