// CTCShapeManager::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) -- when the world has a current game camera, fetches the camera position and draws the shapes for it
// Leaf: ?DrawPreparePrimitivesForRendering@CTCShapeManager@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00761B10, length 52 bytes (+12 int3 padding); vtable CTCShapeManager 0x0126A2A4 slot 11.
// Callees: CTCBase::PeekWorld() const @ 0x00686A80 (the manifest label "CViewBase::GetDisplayEngine" is propagated), the
// camera's virtual slot 11 (+0x2c, a C3DVector returned through the hidden pointer), the private
// ?DrawShapes@CTCShapeManager@@AAEXABVCEnginePrimitivePrepareInfo@@ABVC3DVector@@@Z @ 0x00761980 (Ego_r.pdb + FableWin.pdb).
// Layout: engine/CWorld.h PCurrentGameCamera at +0x34.
// Shape: the 12-byte position local is the hidden result slot of the virtual getter (a C3DVector with a user
// constructor); DrawShapes takes it by reference; the prepare-info argument is re-read from its slot after the virtual call.
// The world (not the camera) is the named local and the camera member is read twice (test, then as `this`): VC CSEs it
// straight into ecx; a camera pointer local is loaded into eax and copied (`mov ecx,eax`).
// P4A_R11B2: the self is the virtual override of CTCBase slot 11 at vftable 0x0126A2A4 (Ego_r + FableWin
//   ?DrawPreparePrimitivesForRendering@CTCShapeManager@@UAEXABVCEnginePrimitivePrepareInfo@@@Z; anchor 0x006868C0
//   ?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z): the info is a const reference (was a pointer) and the
//   local CTCBase is polymorphic (retail's vptr at +0x00).
#include "engine/C3DVector.h"

class CAIGameCameraBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual C3DVector GetPosition() const;          // slot 11 (+0x2c)
};

class CWorld { public:
    unsigned char      _pad[0x34];
    CAIGameCameraBase* PCurrentGameCamera;          // +0x34
};

class CEnginePrimitivePrepareInfo;

class CTCBase
{
public:
    virtual ~CTCBase();
protected:
    const CWorld& PeekWorld() const;   // 0x00686A80
};

class CTCShapeManager : public CTCBase { public:
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);
private:
    void DrawShapes(const CEnginePrimitivePrepareInfo& info, const C3DVector& viewPos);   // 0x00761980
};

void CTCShapeManager::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    const CWorld* world = (&PeekWorld());
    if (world->PCurrentGameCamera) {
        C3DVector position = world->PCurrentGameCamera->GetPosition();
        DrawShapes(info, position);
    }
}