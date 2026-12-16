// CEnginePrimitiveManagerRepeatedZSprites::BuildBuffers -- initialize128 vertices and192 indices for32 quads with per-quad shader index; retail00baa6a0 224bytes, tailjmp00ac1f00. Actual shared manager record fields VertexBuffer+38 andIndexBuffer+6c. Buffer entrypoints Initialise00a63150/00ac1f70, Lock00ac1fb0/00ac20a0, Unlock00ac20b0/00ac1f00. Vertex record16 hasXYZ at0/4/8 andushort index+c, padding+e untouched.
// Leaf: ?BuildBuffers@CEnginePrimitiveManagerRepeatedZSprites@@AAEXXZ
// PDB: Ego_r.pdb + FableWin.pdb ?BuildBuffers@CEnginePrimitiveManagerRepeatedZSprites@@AAEXXZ (P4A_C7H: both PDBs' object order place it between
//   CEngineInternalPrimitiveRepeatedZSprite::IsInsideFrustum 0x00BAA4E0 and CreateInternalPrimitive 0x00BAA820; private; was the stand-in
//   CEnginePrimitiveManagerRepeatedZSpritesMethods::BuildBuffers on the flat generated layout). The class is the typed retail branch of the
//   shared header (VertexBuffer +0x38, IndexBuffer +0x6c as the shared buffer classes).
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_TYPED_PASS26
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_BUILDBUFFERS
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CINDEXBUFFER
#include "engine/EVertexType.h"
#include "engine/EVertexBufferPool.h"
#include "engine/EIndexBufferFormat.h"
#include "engine/EIndexBufferPool.h"
#include "engine/EPrimitiveType.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"
#include "engine/CEnginePrimitiveManagerRepeatedZSprites.h"
struct CRepeatedZSpritePosition {float X,Y,Z;void Set(float x,float y,float z){X=x;Y=y;Z=z;}};
struct CRepeatedZSpriteVertex {CRepeatedZSpritePosition Position;unsigned short ShaderIndex;unsigned short Unused;};
// NF149 (q4552 / q4555 / q4557..q4560): the buffers (flat storage in the manager header) are reached as the shared retail classes
// (engine/CVertexBufferWin32.h, engine/CIndexBuffer.h; Ego_r.pdb + FableWin.pdb CVertexBufferWin32::Initialise 0x00A63150,
// CVertexBufferBase::Lock / Unlock 0x00AC20A0 / 0x00AC20B0, CIndexBuffer::Initialise / Lock / Unlock 0x00AC1F70 / 0x00AC1FB0 / 0x00AC1F00)
// with the shared buffer enums; were the stand-ins CRepeatedZVertexBufferMethods / CRepeatedZIndexBufferMethods.
void CEnginePrimitiveManagerRepeatedZSprites::BuildBuffers()
{
 CVertexBufferWin32* vertexBuffer=&VertexBuffer;
 vertexBuffer->Initialise(VERTEX_NULL,128,16,0,VB_POOL_MANAGED);
 CIndexBuffer* indexBuffer=&IndexBuffer;
 indexBuffer->Initialise(384,0,IB_FORMAT_16,IB_POOL_MANAGED,PT_TRIANGLE_LIST);
 unsigned short* indices=(unsigned short*)indexBuffer->Lock(0,0,0);
 CRepeatedZSpriteVertex* vertices=(CRepeatedZSpriteVertex*)vertexBuffer->Lock(0,0,0);
 for(int i=0;i<32;++i){
  vertices[i*4+0].Position.Set(0,0,0);
  vertices[i*4+1].Position.Set(1,0,0);
  vertices[i*4+2].Position.Set(1,1,0);
  vertices[i*4+3].Position.Set(0,1,0);
  vertices[i*4+0].ShaderIndex=(unsigned short)i;vertices[i*4+1].ShaderIndex=(unsigned short)i;vertices[i*4+2].ShaderIndex=(unsigned short)i;vertices[i*4+3].ShaderIndex=(unsigned short)i;
  indices[i*6+0]=(unsigned short)(i*4);indices[i*6+1]=(unsigned short)(i*4+1);indices[i*6+2]=(unsigned short)(i*4+2);indices[i*6+3]=(unsigned short)(i*4);indices[i*6+4]=(unsigned short)(i*4+2);indices[i*6+5]=(unsigned short)(i*4+3);
 }
 vertexBuffer->Unlock();indexBuffer->Unlock();
}