// 00761560 NShape::CClosedShapeBase::EditorDrawPreparePrimitivesForRendering -- draw the closed point loop.
// Leaf: ?EditorDrawPreparePrimitivesForRendering@CClosedShapeBase@NShape@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCWorldMap@@ABVC3DVector@@ABVCRGBColour@@@Z
// Retail:00761560,186 bytes.
// Flags: none
#define FABLE_RETAIL_CRGBCOLOUR   // the colour is copied through Initialise in the CEnginePrimitiveLine constructor 0x004C3090
#include "../src/compiled/00/76/NShape_DrawPrimitiveLineOverLandscape_00761280.cpp"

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
