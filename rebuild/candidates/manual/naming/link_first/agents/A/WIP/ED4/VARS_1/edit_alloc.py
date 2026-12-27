"""edit_alloc.py : the allocator rows of E4_VARS_1 over the shared class (run in the worktree)"""
import glob,re
def path(a): return glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
def rd(p): return open(p,encoding='utf-8',newline='').read()
def wr(p,t,crlf): open(p,'w',encoding='utf-8',newline='').write(t.replace('\n','\r\n') if crlf else t)
INC='''#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
'''
NAME='''// Naming (ED4, 2026-12-26): 0x013D28D8 / 0x013D28D4 are the protected statics ?CurrentAlignmentShift@CMemoryAllocatorBase@@1KA and
//   ?CurrentAlignment@CMemoryAllocatorBase@@1KA (Ego_r.pdb, FableWin.pdb), stored by the inline SetCurrentAlignment of
//   engine/CMemoryAllocatorBase.h. The row uses the shared class.
'''
def do(a,body,extra='',head=lambda h:h,inc=''):
    p=path(a); t=rd(p); crlf='\r\n' in t; t=t.replace('\r\n','\n')
    h=re.match(r'(?:[ \t]*//[^\n]*\n)+',t)[0]
    wr(p,head(h)+NAME+INC+extra+inc+'#include "engine/CMemoryAllocatorVariableSize.h"\n\n'+body.strip('\n')+'\n',crlf)
do('00a64560','''
unsigned long CMemoryAllocatorVariableSize::GetNoAllocatedAreas()
{
    SetCurrentAlignment();
    unsigned long total = 0;
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk)
        total += 0;
    return total;
}
''',head=lambda h:h.replace('publish the two usage counters (+0xc18 / +0xc14) to the allocator statistics globals','publish the alignment shift and the alignment (+0xc18 / +0xc14) to the class statics'))
do('00a64db0','''
unsigned long CMemoryAllocatorVariableSize::GetTotalMemoryAllocated()
{
    SetCurrentAlignment();
    unsigned long total = 0;
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk) {
        unsigned long data = 0;
        for (CMemoryArea* area = chunk->PFirstAllocatedArea; area; area = area->PNextArea)
            data += area->DataSize;
        total += chunk->NoAllocatedAreas * CMemoryArea::GetHeaderSize() + CMemoryAreaChunk::GetHeaderSize() + data;
    }
    return total;
}
''')
do('00a651b0','''
unsigned long CMemoryAllocatorVariableSize::GetAllocationSize(void* block)
{
    SetCurrentAlignment();
    CMemoryArea* area = (CMemoryArea*)((char*)block - CMemoryArea::GetHeaderSize());
    return area->DataSize;
}
''',head=lambda h:h.replace('publish the two usage counters to the statistics globals','publish the alignment to the class statics'))
do('00a651e0','''
unsigned long CMemoryAllocatorVariableSize::GetAllocationSizeIncludingHeader(void* block)
{
    SetCurrentAlignment();
    CMemoryArea* area = (CMemoryArea*)((char*)block - CMemoryArea::GetHeaderSize());
    return area->DataSize + CMemoryArea::GetHeaderSize();
}
''',head=lambda h:h.replace('publish the two usage counters to the statistics globals','publish the alignment to the class statics'))
do('00a65210','''
unsigned long CMemoryAllocatorVariableSize::GetTotalMemoryControlledByAllocator()
{
    SetCurrentAlignment();
    unsigned long total = 0;
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk)
        total += chunk->TotalDataSize + CMemoryAreaChunk::GetHeaderSize() + CMemoryArea::GetHeaderSize();   // loop-invariant: hoisted after the entry test
    return total;
}
''',head=lambda h:h.replace('publish the two usage counters to the statistics globals','publish the alignment to the class statics'))
do('00a65260','''
unsigned long CMemoryAllocatorVariableSize::GetAllAllocatedAreas(void** areas, unsigned long maxAreas)
{
    SetCurrentAlignment();
    unsigned long count = 0;
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk) {
        for (CMemoryArea* area = chunk->PFirstAllocatedArea; area; area = area->PNextArea)
            areas[count++] = area->GetDataStart();
    }
    return count;
}
''',head=lambda h:h.replace('area + ALIGNED_SIZE(sizeof(CMemoryArea)) computed','area + GetHeaderSize() (32 rounded up) computed'))
def h652(h): return re.sub(r'// Globals: 0x013D28D8.*?PDB dumps\)\.\n','// Globals: 0x013D28D8 / 0x013D28D4 take AlignmentShift / Alignment.\n',h,flags=re.S)
do('00a652d0','''
void* CMemoryAllocatorVariableSize::GetAllocatedArea(long index)
{
    SetCurrentAlignment();
    long count = 0;
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk) {
        for (CMemoryArea* area = chunk->PFirstAllocatedArea; area; area = area->PNextArea) {
            if (count == index)
                return area->GetDataStart();
            ++count;
        }
    }
    return 0;
}
''',head=h652)
do('00a65330','''
void CMemoryAllocatorVariableSize::Validate()
{
    SetCurrentAlignment();
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk) {
        for (CMemoryArea* area = chunk->PFirstAllocatedArea; area; area = area->PNextArea)
            CMemoryAllocator::Get()->InternalValidateArea(area->GetDataStart());
    }
}
''',extra='#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE\n#define FABLE_RETAIL_CMEMORYALLOCATOR_INTERNALVALIDATEAREA\n',inc='#include "engine/CMemoryAllocator.h"   // NF161 (q4196): was the stand-in CMemoryAllocator_00a65330 + extern g_pGlobalAllocator_013caa90\n',
 head=lambda h:h.replace('publish the two usage counters to the statistics globals','publish the alignment to the class statics'))
do('00a65830','''
CMemoryAllocatorVariableSize::CMemoryAreaChunk* CMemoryAllocatorVariableSize::NewChunkDemandPaged(void* memory, long size)
{
    CMemoryAreaChunk* chunk = (CMemoryAreaChunk*)memory;
    long areaSize = size - CMemoryAreaChunk::GetHeaderSize();
    chunk->DemandPaged = true;
    chunk->Init((char*)chunk + CMemoryAreaChunk::GetHeaderSize(), areaSize, this);
    chunk->PNextChunk = PFirstChunk;
    if (PFirstChunk)
        PFirstChunk->PPreviousChunk = chunk;
    chunk->PPreviousChunk = 0;
    PFirstChunk = chunk;
    return chunk;
}
''',extra='#define FABLE_RETAIL_CMEMORYALLOCATORBASE_CTOR\n',head=lambda h:h.replace('(ALIGNED_SIZE(52):','(GetHeaderSize(), 52 rounded up:'))
do('00a65410','''
void CMemoryAllocatorVariableSize::CMemoryAreaChunk::Init(void* memory, long size, CMemoryAllocatorVariableSize* parent)
{
    PParentAllocator = parent;
    PNextChunk = 0;
    PPreviousChunk = 0;
    PFirstFreeArea = 0;
    PLastFreeArea = 0;
    PFirstAllocatedArea = 0;
    NoFreeAreas = 0;
    NoAllocatedAreas = 0;
    LargestFreeAreaSize = 0;
    SmallestFreeAreaSize = 0;
    long dataSize = size - CMemoryArea::GetHeaderSize();
    CMemoryArea* area = CMemoryArea::Create(memory, this, dataSize);
    TotalDataSize = dataSize;
    FreeDataSize = 0;
    InsertAreaIntoFreeList(area);
}
''',extra='#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOC_FROM_AREA\n',head=lambda h:h.replace('size - ALIGNED_SIZE(sizeof(CMemoryArea))','size - CMemoryArea::GetHeaderSize()'))
do('00a65590','''
void CMemoryAllocatorVariableSize::CMemoryAreaChunk::ConsolidateAdjacentFreeAreas(CMemoryArea* input)
{
    CMemoryArea* current = PFirstFreeArea;
    CMemoryArea* area = input;
    while (current) {
        CMemoryArea* next = current->PNextArea;
        if ((char*)area + area->GetTotalSize() == (char*)current) {
            RemoveAreaFromFreeList(area);
            RemoveAreaFromFreeList(current);
            CMemoryArea::Create(area, this, area->GetDataSize() + current->GetTotalSize());
            InsertAreaIntoFreeList(area);
            next = PFirstFreeArea;
        } else if ((char*)current + current->GetTotalSize() == (char*)area) {
            RemoveAreaFromFreeList(area);
            RemoveAreaFromFreeList(current);
            CMemoryArea::Create(current, this, area->GetDataSize() + current->GetTotalSize());
            InsertAreaIntoFreeList(current);
            area = current;
            next = PFirstFreeArea;
        }
        current = next;
    }
}
''',extra='#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOC_FROM_AREA\n#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_CONSOLIDATEADJACENT\n',
 head=lambda h:h.replace("// Retail 0x00A65590, 248 bytes. No generated/quarantine CMemoryArea or CMemoryAreaChunk header exists.\n","// Retail 0x00A65590, 248 bytes.\n"))
