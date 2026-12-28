// CGPUScratchBufferTextureManager::AllocResourceEntry(long page) -- take a free resource slot (or append a default
// entry), bind it to the memory page and list it on that page; returns the resource index
// Leaf: ?AllocResourceEntry@CGPUScratchBufferTextureManager@@AAEJJ@Z
// Naming wave 27 (family vl2, DECISIONS_W26 D6): the members are CArray<T> (Ego_r.pdb) over STLport std::vector<T, allocator<T> >:
//   vector<CResourceEntry>::resize(size_type unsigned int, const T&) 0x00F385A0 and the protected vector<long>::_M_insert_overflow
//   0x00440990 take their own rows' spellings. Was a row-local CRetailVector<T> (?resize@?$CRetailVector@.. / ?_M_insert_overflow@?$CRetailVector@J..K_N).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F372B0, length 224 bytes, `ret 4`.
// Callees: vector<CResourceEntry>::resize(size_type, const CResourceEntry&) @ 0x00F385A0, the STLport
// vector<long>::_M_insert_overflow @ 0x00440990 (an ICF-shared body). Graphics layer.
// Retail layout (PDB names; PDB CArrays 16 bytes, retail STLport vectors 12): Resources +4 (0x2C-byte CResourceEntry:
// ResourceType, Texture +4, Surface +8, PageIndex +0xC, Dimensions, NoLevels, PixelFormat +0x1C, MultiSampleType,
// UseageFlags, MemoryPool), MemoryPages +0x10 (0x1C-byte CResourcePage: ScratchPool, ResourceList vector +4,
// NextFreeBufferAddress, FreeSpaceSize, EnableAutoRestore), FreeTextureSlots +0x34.
// Shape: the free-slot stack is read as `*(begin() + size() - 1)` then pop_back; the default entry temporary has an
// inline ctor (zero type/texture/surface, page and pixel format -1); the index local is address-taken by the page
// list's inline push_back (overflow helper with the __true_type tag in the dead `page` slot).

#include "engine/CPixelFormat.h"

class CTexture;
class CSurface;
class C2DExtentsI { public: long Width; long Height; };

// The one push_back calls vector<long>::_M_insert_overflow 0x00440990 with its STLport body in sight (no inline control needed).
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26   // 0x00485FF3
#include "stlport/fable_containers.h"
template <class T> class CArray : public std::vector<T, std::allocator<T> > { public: };   // Fable's CArray (Ego_r.pdb member type)

struct CPixelFormatDefault : CPixelFormat {
    CPixelFormatDefault() { FormatIndex = -1; }
};

class CGPUScratchBufferTextureManager {
public:
    struct CResourceEntry {
        long ResourceType;                          // +0x00
        CTexture* Texture;                          // +0x04
        CSurface* Surface;                          // +0x08
        long PageIndex;                             // +0x0C
        C2DExtentsI Dimensions;                     // +0x10
        long NoLevels;                              // +0x18
        CPixelFormatDefault PixelFormat;            // +0x1C
        long MultiSampleType;                       // +0x20
        unsigned long UseageFlags;                  // +0x24
        long MemoryPool;                            // +0x28
        CResourceEntry() : ResourceType(0), Texture(0), Surface(0), PageIndex(-1) {}
    };
    struct CResourcePage {
        long ScratchPool;                           // +0x00
        CArray<long> ResourceList;           // +0x04
        unsigned char* NextFreeBufferAddress;       // +0x10
        long FreeSpaceSize;                         // +0x14
        bool EnableAutoRestore;                     // +0x18
    };

    virtual ~CGPUScratchBufferTextureManager();
    CArray<CResourceEntry> Resources;        // +0x04
    CArray<CResourcePage> MemoryPages;       // +0x10
    unsigned char _pad1c[0x18];
    CArray<long> FreeTextureSlots;           // +0x34
    private:
    long AllocResourceEntry(long page);
    public:
};

namespace std { template<> void vector<CGPUScratchBufferTextureManager::CResourceEntry>::resize(size_type, const CGPUScratchBufferTextureManager::CResourceEntry&); }   // 0x00F385A0: called

long CGPUScratchBufferTextureManager::AllocResourceEntry(long page)
{
    long index;
    long listIndex;
    if (FreeTextureSlots.size()) {
        index = FreeTextureSlots[FreeTextureSlots.size() - 1];
        listIndex = index;
        FreeTextureSlots.pop_back();
    } else {
        index = Resources.size();
        listIndex = index;
        Resources.resize(index + 1, CResourceEntry());
    }
    CResourceEntry& entry = Resources[index];
    entry.PageIndex = page;
    entry.Surface = 0;
    entry.Texture = 0;
    MemoryPages[page].ResourceList.push_back(listIndex);
    return index;
}