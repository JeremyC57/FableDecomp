#include <stdio.h>
#include <string.h>

#include "Z:/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_R3PLAIN_3/e/009f9ee0.cpp"
#include "Z:/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_R3PLAIN_3/e/009fa230.cpp"

namespace
{
    typedef unsigned long (__stdcall *TestGetLevelCountCall)(
        IDirect3DTexture9* texture);
    typedef long (__stdcall *TestGetLevelDescriptionCall)(
        IDirect3DTexture9* texture,
        unsigned int level,
        _D3DSURFACE_DESC* description);

    struct FableByteLengthTextureVTable
    {
        void* methods00[13];
        TestGetLevelCountCall getLevelCount34;
        void* methods38[3];
        TestGetLevelDescriptionCall getLevelDescription44;
    };

    struct TestTexture
    {
        FableByteLengthTextureVTable* vtable;
        fable_u32 levelCount;
        _D3DSURFACE_DESC levels[4];
    };

    fable_u32 g_LevelCountCalls;
    fable_u32 g_DescriptionCalls;
    fable_u32 g_DescriptionLevels[16];
    fable_u32 g_InitialiseCalls;
    fable_u32 g_InitialiseFormats[8];
    fable_u32 g_DepthCalls;

    void ResetCalls()
    {
        g_LevelCountCalls = 0;
        g_DescriptionCalls = 0;
        memset(g_DescriptionLevels, 0, sizeof(g_DescriptionLevels));
        g_InitialiseCalls = 0;
        memset(g_InitialiseFormats, 0, sizeof(g_InitialiseFormats));
        g_DepthCalls = 0;
    }

    unsigned long __stdcall GetLevelCount(
        IDirect3DTexture9* texture)
    {
        ++g_LevelCountCalls;
        return reinterpret_cast<TestTexture*>(texture)->levelCount;
    }

    long __stdcall GetLevelDescription(
        IDirect3DTexture9* texture,
        unsigned int level,
        _D3DSURFACE_DESC* description)
    {
        g_DescriptionLevels[g_DescriptionCalls++] = level;
        *description =
            reinterpret_cast<TestTexture*>(texture)->levels[level];
        return 0;
    }

    FableByteLengthTextureVTable MakeVTable()
    {
        FableByteLengthTextureVTable vtable;
        memset(&vtable, 0, sizeof(vtable));
        vtable.getLevelCount34 = &GetLevelCount;
        vtable.getLevelDescription44 = &GetLevelDescription;
        return vtable;
    }

    _D3DSURFACE_DESC MakeDescription(
        fable_u32 format,
        fable_u32 width,
        fable_u32 height)
    {
        _D3DSURFACE_DESC description;
        memset(&description, 0, sizeof(description));
        description.Format = static_cast<_D3DFORMAT>(format);
        description.Width = width;
        description.Height = height;
        return description;
    }
}

void CPixelFormat::Initialise(_D3DFORMAT format)
{
    g_InitialiseFormats[g_InitialiseCalls++] = format;
    FormatIndex = format;
}

unsigned long CPixelFormat::GetColourDepth() const
{
    ++g_DepthCalls;
    if (FormatIndex == 21)
    {
        return 32;
    }
    if (FormatIndex == 22)
    {
        return 16;
    }
    return 8;
}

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

    // CalcByteLength is private. An explicit instantiation may name it, and keeps its address for the test.
    void (CTexture::*g_CalcByteLength)();

    template <void (CTexture::*Member)()>
    struct CKeepMember
    {
        CKeepMember()
        {
            g_CalcByteLength = Member;
        }
        static CKeepMember s_Keep;
    };
    template <void (CTexture::*Member)()>
    CKeepMember<Member> CKeepMember<Member>::s_Keep;
    template struct CKeepMember<&CTexture::CalcByteLength>;

    void CallCalcByteLength(CTexture& texture)
    {
        (texture.*g_CalcByteLength)();
    }
}

void CTexture::Uninitialise()
{
}

int main()
{
    CTexture owner;
    owner.PD3DTexture = 0;
    SetFlags(owner, 0xF1234567);
    ResetCalls();
    CallCalcByteLength(owner);
    if (
        Flags(owner) != 0xF0000000 ||
        g_LevelCountCalls != 0 ||
        g_DescriptionCalls != 0 ||
        g_InitialiseCalls != 0 ||
        g_DepthCalls != 0)
    {
        printf("FABLETLC_TEXTURE_CALC_BYTE_LENGTH FAIL code=1\n");
        return 1;
    }

    FableByteLengthTextureVTable vtable = MakeVTable();
    TestTexture texture;
    memset(&texture, 0, sizeof(texture));
    texture.vtable = &vtable;
    texture.levelCount = 3;
    texture.levels[0] = MakeDescription(21, 8, 4);
    texture.levels[1] = MakeDescription(22, 4, 2);
    texture.levels[2] = MakeDescription(99, 2, 1);

    owner.PD3DTexture =
        reinterpret_cast<IDirect3DTexture9*>(&texture);
    SetFlags(owner, 0xAFFFFFFF);
    ResetCalls();
    CallCalcByteLength(owner);
    if (
        Flags(owner) != 0xA00000A8 ||
        g_LevelCountCalls != 1 ||
        g_DescriptionCalls != 6 ||
        g_InitialiseCalls != 3 ||
        g_DepthCalls != 3)
    {
        printf("FABLETLC_TEXTURE_CALC_BYTE_LENGTH FAIL code=2\n");
        return 2;
    }
    const fable_u32 expectedLevels[6] =
        {0, 0, 1, 0, 2, 0};
    for (fable_u32 index = 0; index < 6; ++index)
    {
        if (
            g_DescriptionLevels[index] != expectedLevels[index] ||
            g_InitialiseFormats[index / 2] != 21)
        {
            printf(
                "FABLETLC_TEXTURE_CALC_BYTE_LENGTH FAIL code=3\n");
            return 3;
        }
    }

    texture.levelCount = 0;
    SetFlags(owner, 0x71234567);
    ResetCalls();
    CallCalcByteLength(owner);
    if (
        Flags(owner) != 0x70000000 ||
        g_LevelCountCalls != 1 ||
        g_DescriptionCalls != 0 ||
        g_InitialiseCalls != 0)
    {
        printf("FABLETLC_TEXTURE_CALC_BYTE_LENGTH FAIL code=4\n");
        return 4;
    }

    texture.levelCount = 1;
    texture.levels[0] =
        MakeDescription(21, 0x04000001, 1);
    SetFlags(owner, 0xB7654321);
    ResetCalls();
    CallCalcByteLength(owner);
    if (
        Flags(owner) != 0xB0000004 ||
        g_DescriptionCalls != 2 ||
        g_InitialiseFormats[0] != 21)
    {
        printf("FABLETLC_TEXTURE_CALC_BYTE_LENGTH FAIL code=5\n");
        return 5;
    }

    texture.levelCount = 3;
    texture.levels[0] = MakeDescription(21, 8, 4);
    texture.levels[1] = MakeDescription(22, 4, 2);
    texture.levels[2] = MakeDescription(99, 2, 1);
    owner.PD3DTexture = 0;
    SetFlags(owner, 0xF1234567);
    ResetCalls();
    if (
        !owner.InitialiseFromPreallocatedTexture(
            reinterpret_cast<IDirect3DTexture9*>(&texture)) ||
        owner.PD3DTexture !=
            reinterpret_cast<IDirect3DTexture9*>(&texture) ||
        Flags(owner) != 0x100000A8 ||
        g_LevelCountCalls != 1 ||
        g_DescriptionCalls != 6)
    {
        printf("FABLETLC_TEXTURE_CALC_BYTE_LENGTH FAIL code=6\n");
        return 6;
    }

    printf("FABLETLC_TEXTURE_CALC_BYTE_LENGTH PASS\n");
    return 0;
}
