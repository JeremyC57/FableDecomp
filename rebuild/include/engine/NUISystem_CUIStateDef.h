#ifndef FABLE_ENGINE_NUISYSTEM_CUISTATEDEF_H
#define FABLE_ENGINE_NUISYSTEM_CUISTATEDEF_H
// NUISystem::CUIStateDef -- one UI state of a CUIDef (CUIDef::States is a std::vector<CUIStateDef>).
// New shared header (chunk 777, row 0x006303C0 CUIDef::CUIDef(const CUIDef&)): the CUIDef retail branch needs the complete
// element type to instantiate vector<CUIStateDef>. Retail-only model (no default text to keep): it requires the retail def
// chain (FABLE_RETAIL_DEF_CLASS_BASE + FABLE_PDCB_TYPED_MEMBERS, as engine/NUISystem_CUIDef.h's FABLE_RETAIL_CUIDEF branch sets).
// Identity: RTTI .?AVCUIStateDef@NUISystem@@, vtable 0x0125871C; PDB name sets (Ego_r + FableWin) `??0CUIStateDef@NUISystem@@QAE@XZ`,
//   `??0CUIStateDef@NUISystem@@QAE@ABV01@@Z`, `??1CUIStateDef@NUISystem@@UAE@XZ`, `?Transfer@CUIStateDef@NUISystem@@UAEXAAVCPersistContext@@@Z`.
// Layout (retail bytes, Ego_r.pdb members minus 4 for the packed 0x39-byte CParentDefClassBase; landed ctor 0x00630350,
//   copy ctor 0x006250B0, dtor 0x00624DC0, Transfer 0x00625630): GraphicIndex +0x3c, StateChangeFlag +0x40,
//   StateChangeType +0x44, Position +0x48, Zoom +0x50, Colour +0x58, UpdateTime +0x68, ChildrenNotAffected +0x6c
//   (12-byte STLport vector), LinearChange +0x78; sizeof 0x7c (the vector<CUIStateDef> stride, 0x006315E0 `imul 84210843h; sar 6`).
#include "engine/CParentDefClassBase.h"
#include "engine/NUISystem_enums.h"
#include "engine/C2DVector.h"
#include "engine/CRGBFloatColour.h"
#include "stlport/fable_containers.h"
namespace NUISystem {
class CUIStateDef : public CParentDefClassBase {
public:
#if defined(FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR) && defined(FABLE_RETAIL_CUISTATEDEF_EXTERNAL_DTOR_WITH_OVERRIDES)
    // The state transfer vector calls the original ordinary destructor at 0x00624DC0.
    virtual ~CUIStateDef();
#endif
    CUIStateDef();                                                   // 0x00630350
#ifdef FABLE_RETAIL_QUEST_STATE_FILL_PASS33
    CUIStateDef& operator=(const CUIStateDef&);
#endif
    CUIStateDef(const CUIStateDef&);                                 // 0x006250B0
#ifndef FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR
    virtual ~CUIStateDef();                                          // 0x00624DC0
#ifdef FABLE_RETAIL_CUISTATEDEF_VSLOTS
// agentFAM04 (2026-11-11): retail CDefClassBase override missing here (vtable 0x0125871C slot 19, Ego_r / FableWin ?Copy@CUIStateDef@NUISystem@@UAEXPBVCDefClassBase@@@Z). Declaration only.
    virtual void Copy(const CDefClassBase*);                        // slot 19, 0x00625340
#endif // FABLE_RETAIL_CUISTATEDEF_VSLOTS
#else
    // Retail opt-in (chunk 882, row 0x0061E6D0): the destructor is the implicit one (0x00624DC0 is its out-of-line COMDAT). The row
    // destroys two stack CUIStateDefs inline (0x00621089..0x00621106: free +0x6C, free +0x29, CDefPointeeBase vtable 0x01230BA0 store,
    // call ~CResource 0x009FC550), the same body as 0x00624DC0. Needs FABLE_RETAIL_CPARENTDEFCLASSBASE and FABLE_PDCB_TYPED_MEMBERS.
    // The three CDefClassBase pure virtuals it overrides (Ego_r.pdb / FableWin.pdb ?Transfer@CUIStateDef@NUISystem@@UAEXAAVCPersistContext@@@Z
    // 0x00625630, ?Copy@CUIStateDef@NUISystem@@UAEXPBVCDefClassBase@@@Z, ?GetSizeofClass@CUIStateDef@NUISystem@@UAEKXZ 0x00625150) are
    // declared so the row can construct the class.
    virtual void Transfer(CPersistContext&);                         // 0x00625630
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();                          // 0x00625150
#endif
#ifndef FABLE_RETAIL_CUISTATEDEF_NATURAL_ALIGNMENT_PASS33
    unsigned char _pad_39[3];
#endif
    unsigned long GraphicIndex;                                      // +0x3c
    unsigned long StateChangeFlag;                                   // +0x40
    EStateChangeType StateChangeType;                                // +0x44
    C2DVector Position;                                              // +0x48
    C2DVector Zoom;                                                  // +0x50
    CRGBFloatColour Colour;                                          // +0x58
    float UpdateTime;                                                // +0x68
    std::vector<unsigned long,std::allocator<unsigned long> > ChildrenNotAffected;   // +0x6c
    bool LinearChange;                                               // +0x78
};
FABLE_STATIC_ASSERT_AT(51, sizeof(CUIStateDef)==0x7c);
FABLE_STATIC_ASSERT_AT(52, offsetof(CUIStateDef,GraphicIndex)==0x3c);
FABLE_STATIC_ASSERT_AT(53, offsetof(CUIStateDef,ChildrenNotAffected)==0x6c);
}
#endif

#if defined(FABLE_RETAIL_PASS31_CUISTATEDEF_CTOR_BODY) && !defined(FABLE_RETAIL_PASS31_CUISTATEDEF_CTOR_BODY_DEFINED)
#define FABLE_RETAIL_PASS31_CUISTATEDEF_CTOR_BODY_DEFINED
inline NUISystem::CUIStateDef::CUIStateDef() {
    GraphicIndex=0;
    Position.X=0;Position.Y=0;
    Zoom.X=1;Zoom.Y=1;
    Colour.R=1;Colour.G=1;Colour.B=1;Colour.A=1;
    UpdateTime=-1;
    StateChangeType=STATE_CHANGE_SIMULTANEOUS;
    StateChangeFlag=7;
    LinearChange=false;
}
#endif
