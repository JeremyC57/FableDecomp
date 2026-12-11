// C32X test port (bucket B -> repo contract): the test links the row object (FABLE_TEST_LINK_SUBJECT) instead of
// including the row text by Codex's file name "00825e00.cpp", which the repo tree does not have. The repo test links only the row
// object, so the test defines the one callee the row object needs: a model of the landed row 0x00825700 (CReplaceSerialise<Cell2,
// Cell1>::ConvertPreviousUnknownVersionUp), with its own callee 0x00824D30 (CBaseSerialise<Cell1,1>, a fresh cell whose Height new
// leaves as allocated) folded in. Codex's cases otherwise unchanged.
#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00825e00.cpp"
#else
#define FABLE_RETAIL_CFILEFORMATBRUSH
#define FABLE_RETAIL_CFILEFORMAT_HEIGHTMAP_V5
#define FABLE_RETAIL_HEIGHTMAP_CELL3_UPGRADE_PASS32
#include "engine/CFileFormatBrush.h"
#endif
#ifdef FABLE_TEST_LINK_SUBJECT
// Model of 0x00825700 (body as landed) and 0x00824D30 (CCountedPointer<Cell1>(new Cell1)); test-only.
template<> CCountedPointer<COldFileFormatHeightMapCell2> FABLE_FASTCALL
CReplaceSerialise<COldFileFormatHeightMapCell2,COldFileFormatHeightMapCell1>::ConvertPreviousUnknownVersionUp(void* old_void)
{
    CCountedPointer<COldFileFormatHeightMapCell2> result(new COldFileFormatHeightMapCell2);
    CCountedPointer<COldFileFormatHeightMapCell1> held;
    const COldFileFormatHeightMapCell1* old=(const COldFileFormatHeightMapCell1*)old_void;
    if (old->SerialiseVersionNumber!=COldFileFormatHeightMapCell1::GetClassVersionNumber()) {
        held=CCountedPointer<COldFileFormatHeightMapCell1>(new COldFileFormatHeightMapCell1);
        old=held.Data;
    }
    result.Data->Height=old->Height;
    result.Data->TextureBlendAlpha=0x80;
    return result;
}
#endif

// Initialize every fixture allocation before constructors run. Version zero reaches
// the base converter, which explicitly leaves the oldest record's Height untouched.
static unsigned allocated, freed;
void* __cdecl operator new(size_t size)
{
    void* p = malloc(size ? size : 1);
    assert(p);
    memset(p,0x3c,size);
    ++allocated;
    return p;
}
void __cdecl operator delete(void* p)
{
    if (p) {++freed;free(p);}
}
static unsigned long bits(float value)
{
    unsigned long result;
    memcpy(&result,&value,4);
    return result;
}
static void check3(const COldFileFormatHeightMapCell3* cell, unsigned long height, unsigned char alpha)
{
    assert(bits(cell->Height)==height && cell->TextureBlendAlpha==alpha);
    assert(cell->EngineTheme[0]==1 && cell->EngineTheme[1]==0 && cell->EngineTheme[2]==0);
    assert(cell->EngineBlend[0]==255 && cell->EngineBlend[1]==0);
}
int main()
{
    for (unsigned i=0; i<2048; ++i) {
        unsigned variation=i%4;
        COldFileFormatHeightMapCell1 old1;
        COldFileFormatHeightMapCell2 old2;
        old1.Height=float(int(i)-991)*0.125f;
        old1.SerialiseVersionNumber=variation==0?1:0;
        old2.SerialiseVersionNumber=2;
        old2.Height=float(707-int(i))*0.03125f;
        old2.TextureBlendAlpha=(unsigned char)(i*61);
        void* record=variation<2?(void*)&old1:(void*)&old2;
        unsigned long height=variation==0?bits(old1.Height):variation==1?0x3c3c3c3cUL:bits(old2.Height);
        unsigned char alpha=variation<2?128:old2.TextureBlendAlpha;
        unsigned initialAlloc=allocated, initialFree=freed;
        {
            CCountedPointer<COldFileFormatHeightMapCell3> upgraded=COldFileFormatHeightMapCell3::ConvertPreviousUnknownVersionUp(record);
            assert(upgraded.Data && upgraded.Info && upgraded.Info->RefCount==1 && upgraded.Info->Data==upgraded.Data);
            check3(upgraded.Data,height,alpha);
            {
                CCountedPointer<COldFileFormatHeightMapCell3> copy(upgraded);
                assert(copy.Data==upgraded.Data && copy.Info->RefCount==2);
            }
            assert(upgraded.Info->RefCount==1);
        }
        assert(allocated-initialAlloc==freed-initialFree);
#ifdef TEST_INTEGRATED
        {
            CCountedPointer<COldFileFormatHeightMapCell4> next=COldFileFormatHeightMapCell4::ConvertPreviousUnknownVersionUp(record);
            assert(next.Data && next.Info && next.Info->RefCount==1);
            assert(bits(next.Data->Height)==height && next.Data->TextureBlendAlpha==alpha);
            assert(next.Data->EngineTheme[0]==1 && next.Data->EngineTheme[1]==0 && next.Data->EngineTheme[2]==0);
            assert(next.Data->EngineBlend[0]==255 && next.Data->EngineBlend[1]==0);
            assert(next.Data->Passable==0 && next.Data->CameraPassable==0);
        }
        assert(allocated-initialAlloc==freed-initialFree);
#endif
    }
    puts("2048 conversions, all temporary and returned allocations released\n00825e00_TEST PASS");
    return 0;
}