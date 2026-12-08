#ifndef FABLE_ENGINE_NSHAPE_CBASICSHAPE_H
#define FABLE_ENGINE_NSHAPE_CBASICSHAPE_H
#include "engine/NShape_CClosedShapeBase.h"
#include "engine/CCountedPointer.h"
namespace NShape {
class CSubdivisionTriangle;
// Both original complete types: CClosedShapeBase and own vector at+20, native44 bytes.
class CBasicShape:public CClosedShapeBase {
public:
#ifdef FABLE_RETAIL_NSHAPE_CBASICSHAPE_CTOR_BODY
 // Retail opt-in (b1208, row 0x00762620 NShape::CShape::StatOnSerialise): the constructor
 // ??0CBasicShape@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z (Ego_r.pdb 0x00773480 /
 // FableWin.pdb) is expanded at 0x00762950..0x0076297B after `new(0x2C)`: the CShape vtable, owner and out-of-line point copy 0x006F0810,
 // the empty selection, the CBasicShape vtable 0x0126A31C and the empty Subdivisions. Needs FABLE_RETAIL_NSHAPE_CONSTRUCTOR_BODIES_PASS26.
 CBasicShape(CTCShapeManager& owner,const std::vector<C3DVector>& pnts):CClosedShapeBase(owner,pnts){}
#else
 CBasicShape(CTCShapeManager&,const std::vector<C3DVector>&);
#endif
 virtual ~CBasicShape();
 virtual bool IsPosInShape(const C3DVector&)const;
 virtual void UpdateSubdivisions();
private:std::vector<CCountedPointer<CSubdivisionTriangle> > Subdivisions;
};
}
FABLE_STATIC_ASSERT_AT(17, sizeof(NShape::CBasicShape)==44);
#endif
