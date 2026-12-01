// C3DMeshFilePrimitiveChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) -- read one index or a high-bit-tagged index array, then its subchunks
// Leaf: ?ReadFromFile@C3DMeshFilePrimitiveChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
// NF563 (2026-12-01, NF554-1 slot-named row, slot 7 of vftable 0x0129ED74, RTTI .?AVC3DMeshFilePrimitiveChunk@@): the chunk onto
//   engine/C3DMeshFilePrimitiveChunk.h (FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK, declaration line 24, virtual; retail layout: the 0x2C-byte
//   CChunkedFileSuperChunk retail branch, MaterialIndices +0x2C, sizeof 0x38 asserted) in place of the local CChunkedFileSuperChunk /
//   C3DMeshFilePrimitiveChunk models; Ego_r.pdb / FableWin.pdb ?ReadFromFile@C3DMeshFilePrimitiveChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z.
//   The base call now binds the PDB virtual ?ReadFromFile@CChunkedFileSuperChunk@@UAE.. (0x00AA8830). Second check (NF542-2): Ego_r's twin
//   0x00C11290 makes retail's call sequence (stream vcall, ReadWithSrcChunkOverflow, vector<long>::resize, ReadWithSrcChunkOverflow, resize, stream
//   vcall, CChunkedFileSuperChunk::ReadFromFile last); Ego_r's vftable 0x010C2C5C has retail's slot order (1..4 and 8 WriteToFile agree_pdb).
//   Was the row-local non-virtual ?ReadFromFile@C3DMeshFilePrimitiveChunk@@QAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z.
// Retail 0x00ABCF40, 318 bytes. ReadWithSrcChunkOverflow 0x00993CA0; Resize 0x004428F0; base reader 0x00AA8830.
// engine/C3DMeshFilePrimitiveChunk.h and CChunkedFileSuperChunk.h use donor 16-byte vectors:
// MaterialIndices +0x34 vs retail +0x2c. The retail 12-byte vector/base model below agrees
// with landed constructor 0x00ABD080 and WriteToFile 0x00ABC390. Shared chunk/stream storage headers are reused.
// NF64 (round 7, q10639): the local CArray<T> stand-in replaced by the shared engine/CArray.h (CArray<T> : std::vector<T>; Ego_r.pdb
//   MaterialIndices is CArray<long>); the inherited resize is kept out of line (FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE) and binds
//   ?resize@?$vector@JV?$allocator@J@std@@@std@@QAEXIABJ@Z at 0x004428F0 (was CArray<int>::Resize).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK
#define FABLE_CDATAINPUTSTREAM_FRIEND struct CInputStreamAccess   // reaches the private CDataInputStream::ReadWithSrcChunkOverflow (0x00993CA0)
#include "engine/CDataInputStream.h"
#include "engine/CChunkedFileChunk.h"
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)
struct CInputStreamVirtuals { virtual void v0(); virtual void v1(); virtual unsigned long GetPosition(); };
struct CInputStreamAccess : CDataInputStream {
 unsigned long GetPosition() { return ((CInputStreamVirtuals*)this)->GetPosition(); }
 static FABLE_FORCEINLINE bool IsValidPosition(__int64 pos) {return pos>=0 && pos<=0x7fffffff;}
 FABLE_FORCEINLINE void Read(void* buffer,long size) {
  __int64 newPosition=(__int64)(StreamPos+size);
  if(!IsValidPosition(newPosition)) return;
  if(SourceChunkBytesRemaining>=size) {
   memcpy(buffer,CurrentSourcePtr,size);
   CurrentSourcePtr=(unsigned char*)CurrentSourcePtr+size;
   SourceChunkBytesRemaining-=size;
   StreamPos+=size;
  } else ReadWithSrcChunkOverflow((unsigned char*)buffer,size);
 }
 FABLE_FORCEINLINE int ReadLong() {int value;Read(&value,4);return value;}
};
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "engine/CArray.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
void C3DMeshFilePrimitiveChunk::ReadFromFile(CDataInputStream& input,unsigned long chunkSize,CChunkedFileLoader& loader) {
 CInputStreamAccess& in=(CInputStreamAccess&)input;
 unsigned long start=in.GetPosition();
 int index=in.ReadLong();
 if(index!=-1 && (index&0x80000000)!=0) {
  int count=index&0x7fffffff;
  MaterialIndices.resize(count,0);
  for(int i=0;i<count;++i) MaterialIndices[i]=in.ReadLong();
 } else {
  MaterialIndices.resize(1,0);
  MaterialIndices[0]=index;
 }
 unsigned long headerSize=in.GetPosition()-start;
 CChunkedFileSuperChunk::ReadFromFile(input,chunkSize-headerSize,loader);
}