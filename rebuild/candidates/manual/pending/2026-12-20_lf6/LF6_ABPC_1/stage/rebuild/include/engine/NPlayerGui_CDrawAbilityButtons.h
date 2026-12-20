#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWABILITYBUTTONS_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWABILITYBUTTONS_H
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
class CHeroAbilityDef;class CExpressionDef;class CAbilityButtonGuiDef;class C2DVector;class CEnginePrimitivePrepareInfo;
namespace NParticleEngine {class CParticleEmitter;}
namespace NPlayerGui {
// Original complete Ego_r/FableWin records: native STLport vectors12, sizeof84.
class CDrawAbilityButtons:public CDrawBase {
public:
 CDrawAbilityButtons(CPlayerGui&,std::vector<CDrawBase*>&);
#ifndef FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_IMPLICIT_DTOR
 ~CDrawAbilityButtons();
#endif // HP23 opt-in: retail 0x00441EE0 is the implicit destructor (no vptr store); rows 0x00441EE0 / 0x00442F00 define the macro
 virtual void Draw(const CEnginePrimitivePrepareInfo&);
 void ClearEffects();
 virtual void ClearPrimitivesIfNecessary();
protected:
 void DrawButton(const CEnginePrimitivePrepareInfo&,const C2DVector&,float,long,long,bool,EEngine2DLayer);
 void DrawEffects(long,const C2DVector&,const CHeroAbilityDef&);
 void UpdateWeaponAbilities();
 virtual long GetAssignableSpecialMoveIndexForButtonDef(const CAbilityButtonGuiDef&)const;
 virtual void DrawAbilityList(const CEnginePrimitivePrepareInfo&,float);
 void DrawAbilityButton(const CEnginePrimitivePrepareInfo&,std::vector<CDefPointer<const CHeroAbilityDef> >&,long,long,long,float);
 virtual void GetAbilityButtonMapping(std::vector<long>&);
 virtual void GetAbilityPositionMapping(std::vector<long>&);
 virtual void DrawExpressionList(const CEnginePrimitivePrepareInfo&,float);
 virtual void DrawExpressionButton(const CEnginePrimitivePrepareInfo&,std::vector<CDefPointer<const CExpressionDef> >&,long,long,long,float);
 long Columns;
 CEnginePrimitiveHandle BackgroundPrimitiveHandle,InteractBorderPrimitiveHandle;
 std::vector<CEnginePrimitiveHandle> SpecialPrimitiveHandles;
 std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> > Effects;
};
}
FABLE_STATIC_ASSERT_AT(35, sizeof(NPlayerGui::CDrawAbilityButtons)==84);
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONSPC
// Opt-in (kit LF6_ABPC_1, row 0x006571F0): NPlayerGui::CDrawAbilityButtonsPC, RTTI CDrawAbilityButtonsPC : CDrawAbilityButtons (vftable
// 0x0125A7D8). Member declarations as Ego_r.pdb / FableWin.pdb spell them (access and constness from the mangled names); the virtual
// ones override CDrawAbilityButtons', except DrawExpressionButton, whose PC spelling takes std::vector<long>& in both PDBs. Declarations
// only: neither PDB's layout table records the class, so its own data (the ctor 0x006579B0 stores 2 at +0x28) is not modelled.
namespace NPlayerGui {
class CDrawAbilityButtonsPC : public CDrawAbilityButtons {
public:
    CDrawAbilityButtonsPC(CPlayerGui&, std::vector<CDrawBase*>&);                       // 0x006579B0
    virtual void Draw(const CEnginePrimitivePrepareInfo&);                               // 0x006571F0
protected:
    virtual long GetAssignableSpecialMoveIndexForButtonDef(const CAbilityButtonGuiDef&) const;   // 0x00657200
    virtual void DrawAbilityList(const CEnginePrimitivePrepareInfo&, float);             // 0x00657220
    virtual void GetAbilityButtonMapping(std::vector<long>&);                            // 0x00657AC0
    virtual void GetAbilityPositionMapping(std::vector<long>&);                          // 0x006579E0
    virtual void DrawExpressionList(const CEnginePrimitivePrepareInfo&, float);          // 0x00657D90
    virtual void DrawExpressionButton(const CEnginePrimitivePrepareInfo&, std::vector<long>&, long, long, long, float);   // 0x00658020
    void GetExpressionButtonMapping(std::vector<long>&);                                 // 0x00657C80
    void GetExpressionPositionMapping(std::vector<long>&);                               // 0x00657BA0
};
}
#endif
#endif
#endif
