// Verify the graded whole-surface lock with a COM surface recording its inputs.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_READONLYLOCK
#define FABLE_RETAIL_CSURFACE_COPYTOMEMORY_PASS26
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_CSURFACELOCKEDRECT_ORIGINAL_IMPLICIT_CTORS_PASS26
#define private public
#include "engine/Direct3DSurface9.h"
#include "engine/C2DExtentsI.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CSurface.h"
#undef private
static int failures,destroyed,locks,unlocks;
static bool lock_fails;
static unsigned long expected_flags;
#define CHECK(c) do { if (!(c)) { ++failures; printf("FAIL line %d\n",__LINE__); } } while (0)
struct FakeSurface : public IDirect3DSurface9 {
    int width, height, pitch, start; _D3DFORMAT format; unsigned char* bytes; unsigned long refs; bool heap; int descs;
    FakeSurface() : width(0), height(0), pitch(0), start(0), bytes(0), format(D3DFMT_A8R8G8B8), refs(1), heap(false), descs(0) {}
    virtual long FABLE_STDCALL QueryInterface(const _GUID&, void**) { return -1; }
    virtual unsigned long FABLE_STDCALL AddRef() { return ++refs; }
    virtual unsigned long FABLE_STDCALL Release() { unsigned long r = --refs; if (!r && heap) { ++destroyed; delete[] bytes; delete this; } return r; }
    virtual long FABLE_STDCALL GetDevice(IDirect3DDevice9**) { return -1; }
    virtual long FABLE_STDCALL SetPrivateData(const _GUID&, const void*, unsigned long, unsigned long) { return -1; }
    virtual long FABLE_STDCALL GetPrivateData(const _GUID&, void*, unsigned long*) { return -1; }
    virtual long FABLE_STDCALL FreePrivateData(const _GUID&) { return -1; }
    virtual unsigned long FABLE_STDCALL SetPriority(unsigned long) { return 0; }
    virtual unsigned long FABLE_STDCALL GetPriority() { return 0; }
    virtual void FABLE_STDCALL PreLoad() {}
    virtual _D3DRESOURCETYPE FABLE_STDCALL GetType() { return D3DRTYPE_SURFACE; }
    virtual long FABLE_STDCALL GetContainer(const _GUID&, void**) { return -1; }
    virtual long FABLE_STDCALL GetDesc(_D3DSURFACE_DESC* desc) { ++descs; memset(desc, 0, sizeof *desc); desc->Format = format; desc->Type = D3DRTYPE_SURFACE; desc->Width = width; desc->Height = height; return 0; }
    virtual long FABLE_STDCALL LockRect(_D3DLOCKED_RECT* out, const tagRECT* rect, unsigned long flags) {
        CHECK(flags == expected_flags); CHECK(rect && rect->left == 0 && rect->top == 0 && rect->right == width && rect->bottom == height);
        ++locks; if (lock_fails) return -1; out->Pitch = pitch; out->pBits = bytes; return 0;
    }
    virtual long FABLE_STDCALL UnlockRect() { ++unlocks; return 0; }
    virtual long FABLE_STDCALL GetDC(HDC__**) { return -1; }
    virtual long FABLE_STDCALL ReleaseDC(HDC__*) { return -1; }
};

int main() {
    unsigned char buffer[32];
    unsigned int cases=0;
    for (unsigned long flags=0;flags<64;++flags) for (int fail=0;fail<2;++fail) {
        FakeSurface surface;
        surface.width=1+(flags%7); surface.height=1+(flags/7); surface.pitch=surface.width*4+3;
        surface.bytes=buffer; lock_fails=fail!=0; expected_flags=flags|0x10;
        CSurface view; view.PD3DSurface=&surface; surface.AddRef(); locks=unlocks=0;
        CSurfaceLockedRect result=view.ReadOnlyLock(flags);
        CHECK(locks==1 && unlocks==0 && surface.descs==1);
        CHECK(result.PMem==(fail ? 0 : buffer) && result.Pitch==(fail ? 0 : surface.pitch));
        CHECK(result.Dimensions.X==(fail ? 0 : surface.width) && result.Dimensions.Y==(fail ? 0 : surface.height));
        ++cases;
    }
    if(failures) return 1;
    printf("009f3010_TEST PASS (%u cases)\n",cases); return 0;
}
