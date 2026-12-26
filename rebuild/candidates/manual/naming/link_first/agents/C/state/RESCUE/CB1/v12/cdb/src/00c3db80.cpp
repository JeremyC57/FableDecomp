// CCodaContext::Create3DSource(unsigned int) -- acquire a supported 3D audio source from the pool or allocator
// Leaf: ?Create3DSource@CCodaContext@@QAEPAVCCoda3DSource@@I@Z
// Retail: 00c3db80,335 bytes,thiscall.
// Flags: /EHsc
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#define FABLE_RETAIL_CCODA3DSOURCE_CTOR_DECL
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE
#define FABLE_RETAIL_CCODA3DSOURCE_EFFECTIVEGAIN
#define FABLE_RETAIL_CCODA3DSOURCE_FILTERS
#define FABLE_RETAIL_CCODA3DSOURCE_ALLOCATEVOICE   // the nine slots of the class table 0x012B5AB0
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CCodaObjectBase::operator new[] / delete[]
#include "engine/CCodaContext.h"
#include "engine/CCoda3DSource.h"
#include "engine/CodaCaps.h"
FABLE_STATIC_ASSERT(sizeof(CCodaContext)==168);
FABLE_STATIC_ASSERT(sizeof(CCodaSource)==252);
FABLE_STATIC_ASSERT(sizeof(CCoda3DSource)==476);
CCoda3DSource::CCoda3DSource() {}   // 0x00C3D970
CCoda3DSource* CCodaContext::Create3DSource(unsigned int ffCaps)
{
 unsigned int ffSupported=g_SalCaps.SW3DVoice.ffCaps|g_SalCaps.HW3DVoice.ffCaps;
 unsigned int ffInvalid=ffCaps&~ffSupported;
 if(ffInvalid){CODA.SetError(-8);return 0;}
 CCoda3DSource* pSource;
 if(m_nMax3DSources>0){
  CCodaObject* pObject=m_3DSources.GetFree();
  if(!pObject){CODA.SetError(-9);pSource=0;}
  else pSource=static_cast<CCodaSource*>(pObject)->Get3D();
 }else if(m_nMax3DSources==-1)pSource=new CCoda3DSource;
 else {CODA.SetError(-9);pSource=0;}
 if(!pSource)return pSource;
 if(!pSource->Create(ffCaps)){ReleaseSource(pSource);pSource=0;}
 if(m_nMax3DSources>0)m_3DSources.RemoveFree();
 m_3DSources.Add(pSource);
 return pSource;
}
// Slot 0 of the class table is the vector form of the deleting destructor (0x00C3D910). VC7.1 writes it only in a file that makes an array of the class.
// Retail's file does: CCodaContext::Create 0x00C3DFD0 makes one.
namespace {   // Fidelity: scaffolding, not retail: never called, makes the compiler write that form.
CCoda3DSource* NewArray(unsigned int count) { return new CCoda3DSource[count]; }
}
