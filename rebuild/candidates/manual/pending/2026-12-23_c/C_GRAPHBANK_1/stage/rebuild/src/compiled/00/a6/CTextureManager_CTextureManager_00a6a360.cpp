// CTextureManager::CTextureManager() -- not initialised, no pools; the sixteen pools are built in place and the sixteen failure counters cleared
// Leaf: ??0CTextureManager@@QAE@XZ
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A6A360, 219 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: the constructor of CBaseClassNonCopyable 0x0099A2F0, CResourceList::CResourceList 0x009FC570.
// Unit: the functions of the texture manager's file that the class tables need: 0x00A696D0, 0x00A69980, 0x00A6A330, 0x00A6A440, 0x00A6A540. The compiler adds the deleting destructors
//   0x00A6B590, 0x00A6BFC0, 0x00A6C000 and the destructor 0x00A6B5B0 of CManagedTextureData, as in Fable.exe. The class tables are 0x0129DC24, 0x0129DC50 and 0x0129DC5C.
// Class tables: Ego_r.pdb and FableWin.pdb mark the destructors of CManagedTextureData and CPreallocTexturePool as the compiler's, so the classes declare none.
// Compiled with /Gr: Fable.exe calls STLport's helpers in this file with arguments in ecx and edx (__destroy_aux 0x00A6B700); STLport gives these functions no calling convention.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_CTOR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_TEXTUREPOOL_RESIZE_PASS30
#define FABLE_RETAIL_CMANAGEDTEXTUREDATA_COMPGEN_DTOR
#define FABLE_RETAIL_CPREALLOCTEXTUREPOOL_COMPGEN_DTOR
#define FABLE_RETAIL_CTEXTUREMANAGER_CLASS
#define FABLE_RETAIL_CTEXTUREMANAGER_POOLS
#define FABLE_RETAIL_CTEXTUREMANAGER_ALLOCATETEXTURE
#define FABLE_RETAIL_TEXTURE_MIP_REDUCE_PASS29
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#include "fable_compiler.h"
#include "engine/CTextureManager.h"

// 0x00A696D0
void CTextureManager::Uninitialise()
{
    if (TextureBuffer)
        TextureBuffer = 0;
    Initialised = false;
}

// 0x00A69980
CManagedTextureData::CManagedTextureData()
    : Width(0), Height(0), Owner(0), D3DHeader(0), Data(0), AllocSize(0), PoolIndex(0), Allocated(false), Locked(false), BusyFlag(false)
{
}

// 0x00A6A330
CPreallocTexturePool::CPreallocTexturePool()
    : Count(0), MaxSize(0), PoolIndex(-1), Textures(0)
{
}

// 0x00A6A360
CTextureManager::CTextureManager()
    : Initialised(false), PoolCount(0), BufferSize(0), TextureBuffer(0)
{
    for (long i = 0; i < 16; ++i)
        FailedAllocations[i] = 0;
}

// 0x00A6A440
CTextureManager::~CTextureManager()
{
    Uninitialise();
}

// 0x00A6A540
void CPreallocTexturePool::Initialise(unsigned long pool_index, unsigned long max_size, unsigned long count)
{
    PoolIndex = pool_index;
    MaxSize = max_size;
    Count = count;
    Textures.resize(count);
    for (unsigned long i = 0; i < count; ++i) {
        Textures[i].Reset(new CManagedTextureData());
        Textures[i]->Initialise(max_size, pool_index);
        AddResource(*Textures[i]);
    }
}
