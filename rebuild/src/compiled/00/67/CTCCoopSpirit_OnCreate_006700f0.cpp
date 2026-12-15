// CTCCoopSpirit::OnCreate() -- reset the co-op spirit: drop its particle emitter, clear its timers, score, movement and master, and fetch its CCoopSpiritDef
// Leaf: ?OnCreate@CTCCoopSpirit@@EAEXXZ
// Retail: Fable.exe @ 0x006700F0, 162 bytes, plain `ret`; Ego_r.pdb ?OnCreate@CTCCoopSpirit@@EAEXXZ (private virtual, CTCBase slot 4).
// Body: PParticleEmitter = CIntelligentPointer<CThing>(0) (base ctor 0x00A01B10, vptr 0x01238C6C, SetPItem 0x00A01B90,
// GetPItem 0x00A01B50, base dtor 0x00A01C10); CTCBase::OnCreate() (0x00686850, an out-of-line empty body); zero
// NoMovementTimer, Score, OffscreenCounter, MovementVector and Master; then the landed 0x008EC870 def fetch:
// GetDefinitionManager() const (0x006869D0).GetDef<CThingBaseDef>(ParentThing->DefIndex, &def) (0x0042AF3C), def->GetSubDef(&PCoopSpiritDef)
// (0x00670B90, the CCoopSpiritDef instance), release def (slot 1 at zero refs).
// Layout: Ego_r.pdb CTCCoopSpirit (0x34): NoMovementTimer +0xc, Score +0x10, OffscreenCounter +0x14, MovementVector
// +0x18, Master +0x24, PCoopSpiritDef +0x28, PParticleEmitter +0x2c (CIntelligentPointer<CThing>, 8 bytes); CTCBase
// ParentThing +4; CThing DefIndex word +0x8c. Intelligent pointer and def pointer models as the landed 0x00838A40 /
// 0x008EC870 rows.
// Shape: /O2 (16-aligned entry). The emitter reset sits in its own block so its 8-byte temporary's slot is reused by
// the def pointer (retail `sub esp,8`); GetDef / GetSubDef have stand-in bodies that write the out slot only inline
// (the landed 0x008EC870 idiom), which keeps the def object in esi across GetSubDef; MovementVector is assigned from a
// C3DVector(0, 0, 0) temporary through a user operator= that stores Z, Y, X (retail order 0x20, 0x1c, 0x18, with the
// ParentThing load scheduled after it; the X, Y, Z order or plain member stores hoist that load first).
class CThing { public:
    unsigned char  _pad00[0x8c];
    unsigned short DefIndex;                             // +0x8c
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // CIntelligentPointer<CThing>, vtable 0x01238C6C
public:
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem(item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other) { SetPItem(other.GetPItem()); return *this; }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
// Copy fix (PLAN3 S2_FC2, family (c)): HEAD's same-TU stand-in bodies defined two PDB-named pick-any COMDATs with fake bytes (25 B each, over
//   made-up FindDef callees): ??$GetSubDef@VCCoopSpiritDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCoopSpiritDef@@@@@Z (home 0x00670B90, referenced by
//   the graded call; the home precedes this object in catalog order, so the link keeps the home's copy) and ??$GetDef@VCThingBaseDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z
//   (home 0x0042AF3C). The def side moves onto the shared engine/CCoopSpiritDef.h (its inline StatGetTypeName), CThingBaseDef.h and
//   CDefinitionManager.h: the visible noinline FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY and the home's size-mode GetDef<CThingBaseDef> body
//   (FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY with the REREAD SetDynamicCast) are the real bodies, and both copies are
//   object-identical to their homes'. The thing def is held by the shared CDefPointer, whose destructor is the landed hand release.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CTCCOOPSPIRIT_DEF
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCoopSpiritDef.h"
#include "engine/CDefinitionManager.h"
class CGameDefinitionManager : public CDefinitionManager { public: };   // RTTI CGameDefinitionManager : CDefinitionManager
class C3DVector { public:
    float X, Y, Z;
    C3DVector() { }
    C3DVector& operator=(const C3DVector& o) { Z = o.Z; Y = o.Y; X = o.X; return *this; }
    C3DVector(float x, float y, float z) : X(x), Y(y), Z(z) { }
};
class CPlayer;
class CTCBase { public:                                  // the component base (members this row reads)
    virtual ~CTCBase();
    virtual void OnCreate();                             // 0x00686850 (CTCBase slot 4; called qualified)
    CThing* ParentThing;                                 // +0x04
    bool    ToBeRemoved;                                 // +0x08
    bool    IsInGlobalUpdateTCs;                         // +0x09
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0 (Ego_r.pdb / FableWin.pdb IBE)
};
class CTCCoopSpirit : public CTCBase { public:
    long                              NoMovementTimer;   // +0x0c
    long                              Score;             // +0x10
    long                              OffscreenCounter;  // +0x14
    C3DVector                         MovementVector;    // +0x18
    CPlayer*                          Master;            // +0x24
    CDefPointer<const CCoopSpiritDef> PCoopSpiritDef;    // +0x28
    CIntelligentPointer<CThing>          PParticleEmitter;  // +0x2c
private:
    virtual void OnCreate();                             // Ego_r.pdb ?OnCreate@CTCCoopSpirit@@EAEXXZ
};

void CTCCoopSpirit::OnCreate()
{
    {
        PParticleEmitter = CIntelligentPointer<CThing>(0);
    }
    CTCBase::OnCreate();
    MovementVector = C3DVector(0, 0, 0);
    NoMovementTimer = 0;
    Master = 0;
    OffscreenCounter = 0;
    Score = 0;
    {
        CDefPointer<const CThingBaseDef> def;
        GetDefinitionManager().GetDef(ParentThing->DefIndex, &def);
        def->GetSubDef(&PCoopSpiritDef);
    }
}