// C3DMeshFileMaterialChunk::GetChunkInfo() const -- "Name: " + GetName() into a named local, copied to the return slot (VC7.1 has no NRVO)
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABFBF0, length 79 bytes.
// Callees: 0x0099EC30 CCharString copy ctor x2, 0x0099F690 __fastcall operator+(const char*, const CCharString&), 0x0099EAE0 ~CCharString x2
// Leaf: ?GetChunkInfo@C3DMeshFileMaterialChunk@@UBE?BVCCharString@@XZ
// Header port (NF548, 2026-11-30; F544-13, PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/C3DMeshFileMaterialChunk.h (retail branch: the switches it names, as the landed C3 rows 0x00AA96B0 / 0x00AAACD0; the header asserts
//   the retail sizeof and the C3DMeshFileChunk base 0x2c layout); defined on the real class in the Ego_r.pdb / FableWin.pdb
//   spelling the header declares (virtual, const CCharString by value: NF533-1). Was ?GetChunkInfo@C3DMeshFileMaterialChunk@@UBE?AVCCharString@@XZ.
//   One unit with the class's vftable emitters (the ctor and CreateNewInstance rows: their row-local slot 2 now names this spelling).
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_METHODS
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DMeshFileMaterialChunk.h"

const CCharString C3DMeshFileMaterialChunk::GetChunkInfo() const
{
    CCharString info = "Name: " + GetName();
    return info;
}
