// 00761560 NShape::CClosedShapeBase::EditorDrawPreparePrimitivesForRendering -- draw the closed point loop.
// Leaf: ?EditorDrawPreparePrimitivesForRendering@CClosedShapeBase@NShape@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCWorldMap@@ABVC3DVector@@ABVCRGBColour@@@Z
// Retail:00761560,186 bytes.
// Flags: none
#define FABLE_RETAIL_CIENGINE_SCREENPOS
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_DECLARATION
#include "engine/NShape_CClosedShapeBase.h"
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CIENGINE_RENDER
#define FABLE_RETAIL_CIENGINE_CONVERTSCREENPOS
#define FABLE_RETAIL_CIENGINE_CONVERTWORLDPOS
#define FABLE_RETAIL_CWORLDMAP
#include "engine/CIEngine.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CEnginePrimitiveLine.h"
#include "engine/CWorldMap.h"
extern double FABLE_FASTCALL GFTanh(double);
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif


#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
void NShape::CClosedShapeBase::EditorDrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info,const CWorldMap& wmap,const C3DVector& lod_centre,const CRGBColour& colour)
{
 if(!Points.empty()){
  std::vector<C3DVector>::const_iterator it=Points.begin();
  C3DVector start_pos=*it++;
  while(it!=Points.begin()){
   C3DVector end_pos;
   if(it==Points.end()){
    it=Points.begin();
    end_pos=*it;
   }else end_pos=*it++;
   DrawPrimitiveLineOverLandscape(info,wmap,start_pos,end_pos,lod_centre,colour);
   start_pos=end_pos;
  }
 }
}