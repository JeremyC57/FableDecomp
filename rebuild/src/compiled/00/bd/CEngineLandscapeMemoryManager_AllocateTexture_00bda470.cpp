// CEngineLandscapeMemoryManager::AllocateTexture(unsigned long id, const C2DExtentsI& size, long levels, const CPixelFormat& format, unsigned long usage, bool dynamic) -- flushes the disposal cycle, allocates a CTexture from the global allocator and initialises it
// Leaf: ?AllocateTexture@CEngineLandscapeMemoryManager@@QAEPAVCTexture@@PAVCMovableResource@@ABVC2DExtentsI@@JABVCPixelFormat@@K_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDA470, length 120 bytes.
// Callees: CEngineLandscapeMemoryManager::ProcessDisposalList @ 0x00BDA150 (thiscall on `this`, manifest
// "CDrawResourcePool_FlushCycle"), CMemoryAllocator::Create @ 0x009F2870 (when the global allocator
// @ 0x013CAA90 is null), CMemoryAllocator::EnterSynchronisation @ 0x009F2000 / CMemoryAllocator::LeaveSynchronisation @ 0x009F2010
// (manifest "_Dest_val<...CFlash>" labels are propagated, the landed AllocVirtual @ 0x00BD9AF0 names
// them), CMemoryAllocator::InternalAllocate(8, 0, false) @ 0x009F2A40, CTexture::Initialise @ 0x009FA280.
// Shape: CTexture has a class operator new that goes to the landscape allocator under its lock (same
// body as AllocVirtual, inlined), the inline constructor zeroes both words; VC merges the `new` null
// test with the early `return 0`, and schedules the two zero stores after the seven argument pushes.
// The pool argument is `~usage & 1` (bit 0 of usage = default pool, else managed), the last flag is 0.
// `id` (arg 1) is unused, `ret 18h` = six arguments. Layout: the PDB header puts the disposal lists at
// +0x10.., FlushCycle reads +0x34/+0x40, so the manager is modelled locally (only the member call is needed).
// NF140 (q4197 / q4198): the allocation is the inline public static CMemoryAllocator::Allocate(size, flags) of engine/CMemoryAllocator.h
// (Ego_r.pdb / FableWin.pdb ?Allocate@CMemoryAllocator@@SIPAXKK@Z, inline in release): ?Create@CMemoryAllocator@@KIXXZ 0x009F2870, the protected
// statics ?EnterSynchronisation@CMemoryAllocator@@KIXXZ 0x009F2000 / ?LeaveSynchronisation@CMemoryAllocator@@KIXXZ 0x009F2010 (both PDBs),
// PMemoryAllocator 0x013CAA90 and InternalAllocate 0x009F2A40, as the landed 0x009A3640 binds them.
#include "engine/CMemoryAllocator.h"
class C2DExtentsI;
class CPixelFormat;
enum ESurfacePool { SURFACE_POOL_DEFAULT = 0, SURFACE_POOL_MANAGED = 1 };



struct IDirect3DTexture9;

class CTexture {
public:
    IDirect3DTexture9* PD3DTexture;                // +0x00
    unsigned long      ByteLengthAndSource;        // +0x04 ByteLength:28 | AllocationSource:4
    CTexture() : PD3DTexture(0), ByteLengthAndSource(0) { }
    static void* operator new(unsigned int size)
    {
        void* block = CMemoryAllocator::Allocate(size, 0);
        return block;
    }
    bool Initialise(const C2DExtentsI& size, long levels, const CPixelFormat& format, unsigned long usage,
                    ESurfacePool pool, bool dynamic, bool renderTarget);   // 0x009FA280
};

class CEngineLandscapeMemoryManager {
private:
    void ProcessDisposalList();                    // 0x00BDA150 (Ego_r.pdb / FableWin.pdb ?ProcessDisposalList@CEngineLandscapeMemoryManager@@AAEXXZ, private; manifest "CDrawResourcePool_FlushCycle")
public:
    CTexture* AllocateTexture(class CMovableResource* owner, const C2DExtentsI& size, long levels, const CPixelFormat& format,
                              unsigned long usage, bool dynamic);
};

CTexture* CEngineLandscapeMemoryManager::AllocateTexture(CMovableResource* owner, const C2DExtentsI& size, long levels,
                                                         const CPixelFormat& format, unsigned long usage, bool dynamic)
{
    ProcessDisposalList();
    CTexture* texture = new CTexture;
    if (!texture)
        return 0;
    texture->Initialise(size, levels, format, usage, (ESurfacePool)(~usage & 1), dynamic, false);
    return texture;
}