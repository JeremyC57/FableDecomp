// 009f3da0 CSurface::CopyToMemoryB8G8R8A8 -- behaviour test of the compiled row (wfm2 P1, 2026-12-01).
// This file does not define CopyToMemoryB8G8R8A8: the self-contained link fails on purpose and the grader links the row's own object,
// so the function under test is the graded one. The classes are the shared engine headers with the row's opt-ins (same layouts);
// the test supplies the Direct3D surface (a fake IDirect3DSurface9) and the row's external callees.
#include <stdio.h>
#include <string.h>
#include <vector>
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CSURFACELOCKEDRECT_ORIGINAL_IMPLICIT_CTORS_PASS26
#define FABLE_RETAIL_CSURFACE_TEXTUREMIPMAP
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY_BODY
#define FABLE_RETAIL_CSURFACE_COPYFROMSURFACE
#define FABLE_RETAIL_CSURFACE_LOCK
#define FABLE_RETAIL_CSURFACE_LOCK_BODY
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
#define FABLE_RETAIL_CSURFACE_COPYTOMEMORY_PASS26
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#include "rebuild_abi.h"
#include "engine/Direct3DSurface9.h"
#include "engine/C2DExtentsI.h"
#include "engine/C2DBoxI.h"
#include "engine/CRGBColour.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CSurface.h"

static int initialises, copies, locks, unlocks, destroyed, failures;
#define CHECK(c) do { if (!(c)) { ++failures; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)

struct FakeSurface : public IDirect3DSurface9 {
    int width, height, pitch, start; _D3DFORMAT format; std::vector<unsigned char> bytes; unsigned long refs; bool heap; int descs;
    FakeSurface() : width(0), height(0), pitch(0), start(0), format(D3DFMT_A8R8G8B8), refs(1), heap(false), descs(0) {}
    virtual long FABLE_STDCALL QueryInterface(const _GUID&, void**) { return -1; }
    virtual unsigned long FABLE_STDCALL AddRef() { return ++refs; }
    virtual unsigned long FABLE_STDCALL Release() { unsigned long r = --refs; if (!r && heap) { ++destroyed; delete this; } return r; }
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
        CHECK(flags == 0); CHECK(rect && rect->left == 0 && rect->top == 0 && rect->right == width && rect->bottom == height);
        ++locks; out->Pitch = pitch; out->pBits = bytes.empty() ? 0 : &bytes[start]; return 0;
    }
    virtual long FABLE_STDCALL UnlockRect() { ++unlocks; return 0; }
    virtual long FABLE_STDCALL GetDC(HDC__**) { return -1; }
    virtual long FABLE_STDCALL ReleaseDC(HDC__*) { return -1; }
};

// The row's external callees (retail 0x009E3770-family CPixelFormat::Initialise, 0x009F3230 InitialiseAsImage, 0x009F37E0 CopyFromSurface,
// 0x009F2F10 InitialiseFromTextureMipmap) and the format table, with test bodies.
extern const CD3DFormatInfo GD3DFormats[] = {
    { D3DFMT_X8R8G8B8, PF_TYPE_RGBA, 32, 0, 8, 8, 8, 0, true },
    { D3DFMT_A8R8G8B8, PF_TYPE_RGBA, 32, 8, 8, 8, 8, 0, true },
};
void CPixelFormat::Initialise(_D3DFORMAT format) { FormatIndex = -1; for (long i = 0; i < 2; ++i) if (GD3DFormats[i].D3DFormat == format) FormatIndex = i; }
void CSurface::InitialiseFromTextureMipmap(IDirect3DSurface9* surface) { PD3DSurface = surface; surface->AddRef(); }
bool CSurface::InitialiseAsImage(const C2DExtentsI& size, const CPixelFormat& format, bool dynamic)
{
    CHECK(!dynamic); CHECK(format.GetAsD3DPixelFormat() == D3DFMT_A8R8G8B8); CHECK(!PD3DSurface);
    ++initialises;
    FakeSurface* s = new FakeSurface; s->heap = true; s->width = size.X; s->height = size.Y; s->pitch = size.X * 4; s->bytes.resize(s->pitch * s->height);
    PD3DSurface = s; return true;
}
void CSurface::CopyFromSurface(const C2DBoxI* dest_rect, const CSurface& source, const C2DBoxI* source_rect, unsigned long filter)
{
    CHECK(!dest_rect && !source_rect); CHECK(filter == 0xffffffff);
    FakeSurface* to = static_cast<FakeSurface*>(PD3DSurface); const FakeSurface* from = static_cast<const FakeSurface*>(source.PD3DSurface);
    CHECK(to && from && to->heap && to->width == from->width && to->height == from->height);
    ++copies;
    for (int y = 0; y < to->height; ++y) memcpy(&to->bytes[y * to->pitch], &from->bytes[from->start + y * from->pitch], to->width * 4);
}

int main()
{
    for (int converted = 0; converted < 2; ++converted) for (int rectangle = 0; rectangle < 4; ++rectangle) for (int reverse_rows = 0; reverse_rows < 2; ++reverse_rows) {
        initialises = copies = locks = unlocks = destroyed = 0;
        FakeSurface input; input.width = 4; input.height = 3; input.format = converted ? D3DFMT_X8R8G8B8 : D3DFMT_A8R8G8B8;
        input.pitch = reverse_rows ? -20 : 20; input.start = reverse_rows ? 40 : 0; input.bytes.resize(60);
        for (int y = 0; y < 3; ++y) for (int x = 0; x < 4; ++x) for (int c = 0; c < 4; ++c)
            input.bytes[input.start + y * input.pitch + x * 4 + c] = (unsigned char)(1 + y * 40 + x * 7 + c + converted * 3);
        C2DBoxI area; area.TLX = rectangle == 2 ? 1 : 0; area.TLY = rectangle == 2 ? 1 : 0;
        area.BRX = rectangle == 0 || rectangle == 2 ? 4 : (rectangle == 1 ? 2 : 0); area.BRY = rectangle == 0 || rectangle == 2 ? 3 : (rectangle == 1 ? 2 : 0);
        const C2DBoxI* pa = rectangle == 0 ? 0 : &area;
        std::vector<unsigned char> out(80, 0xcc), expected(80, 0xcc);
        int w = pa ? area.BRX - area.TLX : 4, h = pa ? area.BRY - area.TLY : 3, top = pa ? area.TLY : 0, left = pa ? area.TLX : 0;
        // The retail loops start at TLX / TLY but stop at the box width / height, and read from the first texel: no source offset.
        int rows = h > top ? h - top : 0, cols = w > left ? w - left : 0;
        for (int y = 0; y < rows; ++y) for (int x = 0; x < cols; ++x) for (int c = 0; c < 4; ++c)
            expected[y * w * 4 + x * 4 + c] = input.bytes[input.start + y * input.pitch + x * 4 + 3 - c];
        {
            CSurface surface; surface.InitialiseFromTextureMipmap(&input);
            surface.CopyToMemoryB8G8R8A8(&out[0], pa);
            CHECK(out == expected);
            CHECK(locks == 1 && unlocks == 1);
            CHECK(initialises == converted && copies == converted && destroyed == converted);
            // GetDesc on the source: GetWidth + GetHeight without a box, GetPixelFormat, then GetDimensions (Lock's, or the temporary's size).
            CHECK(input.descs == (pa ? 0 : 2) + 2);
            CHECK(input.refs == 2);
        }
        CHECK(input.refs == 1);
    }
    if (failures) { printf("009f3da0_TEST FAIL (%d)\n", failures); return 1; }
    puts("009f3da0_TEST PASS"); return 0;
}
