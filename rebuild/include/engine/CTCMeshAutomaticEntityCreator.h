#ifndef FABLE_ENGINE_CTCMESHAUTOMATICENTITYCREATOR_H
#define FABLE_ENGINE_CTCMESHAUTOMATICENTITYCREATOR_H
// RTTI .?AVCTCMeshAutomaticEntityCreator@@ : CTCBase, class table 0x0123A54C. Members and access: Ego_r.pdb and FableWin.pdb; StatGetClassTypeName, StatGetInterfaceType and the
// constructor stand in FableWin.pdb and Ego_d.pdb, not in Ego_r.pdb. The class has no data of its own (12 bytes in Ego_r.pdb and in Fable.exe: operator new(12) in Alloc). Declarations only.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
class CCharString;
class CThing;
namespace NTCMessages { class CMessageBase; class CMessageOnMeshReplaced; }
namespace NGraphicAppearance { class CTCGraphicAppearance; }

class CTCMeshAutomaticEntityCreator : public CTCBase {
public:
    CTCMeshAutomaticEntityCreator(CThing& thing);                                                                // 0x004D3161
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                                                         // 0x004D7B22
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_MESH_AUTOMATIC_ENTITY_CREATOR; }  // (inline)
    static CCharString FABLE_FASTCALL StatGetClassTypeName();                                                    // 0x004D314E
    virtual ETCInterfaceType GetInterfaceType() const;                                                           // slot 21 0x004D3179
    virtual CCharString GetClassTypeName() const;                                                                // slot 22 0x004D317D
    virtual void OnInitialActivate();                                                                            // slot 6 0x0072E550
    virtual void HandleMessage(const NTCMessages::CMessageBase& message);                                        // slot 27 0x0072E560
private:
    void AddThingToOwnerTC(CThing& thing);                                                                       // 0x0072DD60
    void CreateParticle(const CCharString& dummy_name, const CCharString& particle_name, NGraphicAppearance::CTCGraphicAppearance* appearance);   // 0x0072E130
    void CreateObject(const CCharString& dummy_name, const CCharString& def_name, NGraphicAppearance::CTCGraphicAppearance* appearance);          // 0x0072DDB0
    void CreateBuilding(const CCharString& dummy_name, const CCharString& def_name, NGraphicAppearance::CTCGraphicAppearance* appearance);        // 0x0072DF50
    void CreateChildThings();                                                                                    // 0x0072E290
    void CatchMessage(const NTCMessages::CMessageOnMeshReplaced& message);                                       // 0x0072E4C0
};
FABLE_STATIC_ASSERT(sizeof(CTCMeshAutomaticEntityCreator) == 0x0c);
#endif
