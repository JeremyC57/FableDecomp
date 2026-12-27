// C3DMeshFileEngineMaterialChunk::C3DMeshFileEngineMaterialChunk() -- an empty "EMTL" chunk: material index 0, no name, no map, every flag off
// Leaf: ??0C3DMeshFileEngineMaterialChunk@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC56F0, 80 bytes; class table 0x0129EFC8.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CChunkedFileSuperChunk's constructor 0x00AA8360, CCharString's constructor 0x0099E4B0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR   // the class's own destructor 0x00A9D270 has the map's release expanded, and the deleting destructor 0x00AC6290 calls it
#define FABLE_RETAIL_C3DMESHFILEENGINEMATERIALCHUNK
#include "fable_string.h"
#include "engine/C3DMeshFileEngineMaterialChunk.h"

C3DMeshFileEngineMaterialChunk::C3DMeshFileEngineMaterialChunk()
    : CChunkedFileSuperChunk("EMTL"), MaterialIndex(0), DiffuseMapBankIndex(0), BumpMapBankIndex(0), ReflectionMapBankIndex(0),
      IlluminationMapBankIndex(0), MapFlags(0), SelfIllumination(0), TwoSided(false), Transparent(false), BooleanAlpha(false), DegenerateTriangles(false)
{
}
