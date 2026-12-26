#ifndef FABLE_ENGINE_NSHAPE_CCLOSEDSHAPEBASE_H
#define FABLE_ENGINE_NSHAPE_CCLOSEDSHAPEBASE_H
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
class CTCShapeManager;
class CPersistContext;
class C2DCoordI;
class CEnginePrimitivePrepareInfo;
class CWorldMap;
class CRGBColour;
namespace NShape {
enum EShape;
class CShape {
public:
#ifdef FABLE_RETAIL_NSHAPE_CONSTRUCTOR_BODIES_PASS26
 CShape(CTCShapeManager& owner,const std::vector<C3DVector>& pnts):Owner(owner),Points(pnts){}
#else
 CShape(CTCShapeManager&,const std::vector<C3DVector>&);
#endif
 virtual ~CShape();
 virtual EShape GetType()const=0;
 virtual void OnSerialise(CPersistContext&,long,const C2DCoordI&);
 virtual void EditorDrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&,const CWorldMap&,const C3DVector&,const CRGBColour&)=0;
 virtual bool IsPosInShape(const C3DVector&)const=0;
 virtual void UpdateSubdivisions();
#ifdef FABLE_RETAIL_NSHAPE_CSHAPE_GETSTARTPOINT
 // Retail opt-in (wf3, row 0x00761980): ?GetStartPoint@CShape@NShape@@QBE_NAAVC3DVector@@@Z (FableWin.pdb 0x01818274 / 0x025D6620; no
 // out-of-line copy in Ego_r.pdb or retail). Inline in retail: expanded in CTCShapeManager::DrawShapes 0x007619F9 and
 // CTCShapeManager::GetPrincipalVector 0x0076091D (`cmp begin,end ; je` then the 12-byte block copy of the first point into the
 // caller's vector through the reference). Body inferred from those two sites. No layout change.
 bool GetStartPoint(C3DVector& pos)const{if(Points.empty())return false;pos=*Points.begin();return true;}
#endif
#ifdef FABLE_RETAIL_NSHAPE_CSHAPE_GETSTARTPOINT_DECLARATION
 // Retail opt-in (wf3 attempt 2, row 0x00761980): the same member as a declaration only, for a TU that carries the body itself.
 bool GetStartPoint(C3DVector& pos)const;
#endif
#ifdef FABLE_RETAIL_NSHAPE_CSHAPE_EDITORDRAWHIGHLIGHTPOINTS
 // Retail opt-in (wf3, row 0x00761980): ?EditorDrawHighlightPoints@CShape@NShape@@QAEXABVCEnginePrimitivePrepareInfo@@ABVCWorldMap@@ABVC3DVector@@ABVCRGBColour@@@Z
 // 0x007617A0 (Ego_r.pdb + FableWin.pdb). Non-virtual declaration only: no layout change.
 void EditorDrawHighlightPoints(const CEnginePrimitivePrepareInfo&,const CWorldMap&,const C3DVector&,const CRGBColour&);   // 0x007617A0
#endif
#ifdef FABLE_RETAIL_NSHAPE_CSHAPE_STATONSERIALISE
 // Retail opt-in (wf9, row 0x00762BA0 CTCShapeManager::OnSerialise): Ego_r.pdb 0x007736A0 + FableWin.pdb
 // ?StatOnSerialise@CShape@NShape@@SIXAAVCTCShapeManager@@AAVCPersistContext@@JABVC2DCoordI@@AAVC2DBoxF@@@Z (public static
 // __fastcall), out of line in retail at 0x00762620. Declaration only: no layout change.
 static void FABLE_FASTCALL StatOnSerialise(CTCShapeManager&,CPersistContext&,long,const C2DCoordI&,class C2DBoxF&);   // 0x00762620
#endif
#ifdef FABLE_RETAIL_NSHAPE_CSHAPE_GETBOUNDS
 // Retail opt-in (b1208, row 0x00762620 StatOnSerialise): Ego_r.pdb / FableWin.pdb ?GetBounds@CShape@NShape@@IBEXAAVC2DBoxF@@@Z
 // (protected const), out of line in retail at 0x00760BC0 (landed). Declaration only: no layout change.
protected:
 void GetBounds(class C2DBoxF& bounds)const;                            // 0x00760BC0
public:
#endif
#ifdef FABLE_RETAIL_NSHAPE_CSHAPE_UPDATESELECTEDPOINT
 // Retail opt-in (w24 hand3a, row 0x007621C0): Ego_r.pdb / FableWin.pdb ?UpdateSelectedPoint@CShape@NShape@@QAE_NABVC3DVector@@@Z
 // (FableWin debug\tc_geometric_shapes.obj #100, 0x025DC6E0), out of line in retail at 0x007621C0. Declaration only: no layout change.
 bool UpdateSelectedPoint(const C3DVector& pos);                      // 0x007621C0
#endif
#ifdef FABLE_RETAIL_NSHAPE_CSHAPE_EDITUPDATES
 // Retail opt-in (NFB11, the CTCShapeManager::EditUpdate* rows): public non-virtual members, out of line in retail (landed rows);
 // spellings from Ego_r.pdb + FableWin.pdb (Ego_r 0x00773090 / 0x007732F0 / 0x007727D0). Declaration only: no layout change.
 bool UpdateDeletePoint();                                             // 0x00762010
 bool UpdateSplit();                                                   // 0x007622C0
 bool UpdateDisplacePoints(const C3DVector& delta);                    // 0x00761200
#ifdef FABLE_RETAIL_NSHAPE_CSHAPE_GETPOINTS
 // Nested opt-in (row 0x00762E10 EditUpdateDisplacement): the by-value point list accessor, inline in retail (vector copy 0x006F0810).
 std::vector<C3DVector> GetPoints()const{return Points;}
#endif
#endif
#ifdef FABLE_RETAIL_NSHAPE_CSHAPE_GETPOINTSLIST
 // Opt-in (row 0x00762AB0 CTCShapeManager::InitialiseFrom): ?GetPointsList@CShape@NShape@@ (both PDBs, by value), inline in retail: the caller copies Points itself.
 std::vector<C3DVector> GetPointsList()const{return Points;}
#endif
 CTCShapeManager& Owner;
 std::vector<C3DVector> Points;
 std::vector<std::vector<C3DVector>::iterator> SelectedPoints;
};
class CClosedShapeBase:public CShape {
public:
#ifdef FABLE_RETAIL_NSHAPE_CONSTRUCTOR_BODIES_PASS26
 CClosedShapeBase(CTCShapeManager& owner,const std::vector<C3DVector>& pnts):CShape(owner,pnts){}
#else
 CClosedShapeBase(CTCShapeManager&,const std::vector<C3DVector>&);
#endif
 virtual ~CClosedShapeBase();
 virtual EShape GetType()const;
 virtual void EditorDrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&,const CWorldMap&,const C3DVector&,const CRGBColour&);
};
void FABLE_FASTCALL DrawPrimitiveLineOverLandscape(const CEnginePrimitivePrepareInfo&,const CWorldMap&,const C3DVector&,const C3DVector&,const C3DVector&,const CRGBColour&);
}
FABLE_STATIC_ASSERT_AT(57, sizeof(NShape::CShape)==32);
FABLE_STATIC_ASSERT_AT(58, sizeof(NShape::CClosedShapeBase)==32);
#endif
