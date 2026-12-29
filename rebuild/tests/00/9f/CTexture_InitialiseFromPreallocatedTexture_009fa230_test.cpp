#include <stdio.h>

#include "../src/compiled/00/9f/CTexture_InitialiseFromPreallocatedTexture_009fa230.cpp"

static int g_ReleaseCalls = 0;
static int g_CalcCalls = 0;

static unsigned long __stdcall ReleaseTexture(
    IDirect3DTexture9*)
{
    ++g_ReleaseCalls;
    return 0;
}

void CTexture::CalcByteLength()
{
    ++g_CalcCalls;
}

struct TestTextureVTable
{
    void* queryInterface00;
    void* addRef04;
    unsigned long (__stdcall *release08)(IDirect3DTexture9*);
};

struct TestTexture
{
    TestTextureVTable* vtable;
};

namespace
{
    fable_u32 Flags(const CTexture& texture)
    {
        return texture.AllocationSource << 28 | texture.ByteLength;
    }

    void SetFlags(CTexture& texture, fable_u32 flags)
    {
        texture.ByteLength = flags & 0x0FFFFFFF;
        texture.AllocationSource = flags >> 28;
    }
}

void CTexture::Uninitialise()
{
}

int main()
{
    TestTextureVTable vtable =
        {0, 0, &ReleaseTexture};
    TestTexture oldObject = {&vtable};
    TestTexture newObject = {&vtable};
    IDirect3DTexture9* oldTexture = reinterpret_cast<IDirect3DTexture9*>(&oldObject);
    IDirect3DTexture9* newTexture = reinterpret_cast<IDirect3DTexture9*>(&newObject);
    CTexture owner;
    owner.PD3DTexture = oldTexture;
    SetFlags(owner, 0xF1234567);

    if (!owner.InitialiseFromPreallocatedTexture(newTexture))
    {
        return 1;
    }
    if (
        owner.PD3DTexture != newTexture ||
        Flags(owner) != 0x11234567 ||
        g_ReleaseCalls != 1 ||
        g_CalcCalls != 1)
    {
        return 1;
    }

    if (!owner.InitialiseFromPreallocatedTexture(0))
    {
        return 1;
    }
    if (
        owner.PD3DTexture != 0 ||
        Flags(owner) != 0x01234567 ||
        g_ReleaseCalls != 2 ||
        g_CalcCalls != 2)
    {
        return 1;
    }

    printf("FABLETLC_PREALLOCATED_TEXTURE_BEHAVIOR PASS\n");
    return 0;
}
