// CThingFilter_HasPhysicsMesh::operator()(CThing* thing) -- true when the thing has a physics component (+0x60) and that component reports a physics mesh (virtual slot 93 non-null)
// Leaf: ??RCThingFilter_HasPhysicsMesh@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A6F50, length 33 bytes.
// Callees: CTCPhysicsBase virtual slot 93 (`call [edx+174h]`, returns the mesh pointer).
// Layout: retail CThing holds PhysicsTC at +0x60 (the PDB's +0x70 less the retail CThing's 0x10 narrower head, as in the
// landed CThing GetInterface sources: bitset +0x20, interface map +0x44).
// Shape: an absent component returns the constant (`xor al,al`); the pointer test `!= 0` folds to `neg ; sbb ; neg`.
class CPhysicsMesh;

class CTCPhysicsBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92();
    virtual CPhysicsMesh* GetPhysicsMesh() const;   // slot 93 (+0x174)
};

#include "engine/CThing.h"

// NF533 (2026-11-30): the row-local filter class ported onto engine/CThingFilter_HasPhysicsMesh.h (Ego_r / FableWin
//   ??RCThingFilter_HasPhysicsMesh@@QBE_NABVCThing@@@Z, the spelling the landed caller 0x00746560 binds); slot 93 read as const.
#include "engine/CThingFilter_HasPhysicsMesh.h"

bool CThingFilter_HasPhysicsMesh::operator()(const CThing& thing) const
{
    const CTCPhysicsBase* physics = thing.GetPhysicsTC();
    if (physics)
        return physics->GetPhysicsMesh() != 0;
    return false;
}