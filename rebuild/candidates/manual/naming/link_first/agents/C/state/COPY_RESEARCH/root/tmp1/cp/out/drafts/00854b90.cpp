// CCreatureAction_SpiritAttack::FrameUpdate() -- per-frame update of the co-op spirit attack: while the target and the particle emitter are alive, feed the emitter LIGHTNING_START (spirit focal point +0.8 Z) and LIGHTNING_END (target focal point) vector parameters
// Leaf: ?FrameUpdate@CCreatureAction_SpiritAttack@@EAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Grade: RELOCATION_MATCH against the TRUE extent (own oracle: Fable.exe 0x00854B90..0x00854DC5, 566 bytes, `ret` at
//   0x00854DC5, int3 to 0x00854DD0 where ?PerformAction@CCreatureAction_SpiritAttack starts); the catalog/oracle row is a
//   defective 21-byte span (ends mid-instruction inside the body). Report for a manifest split/recut to 566 bytes.
// Identity: vtable CCreatureAction_SpiritAttack 0x01275D74 slot 56 = 0x00854B90 (rtti-vtables.tsv); Ego_r.pdb
//   ?FrameUpdate@CCreatureAction_SpiritAttack@@EAEXXZ (private virtual). Body: ChatGPT pass 10's reviewed 566-byte source
//   (its attempt 11), re-graded here (QLEN=566, bin/qx.py); every bound callee re-checked against the PDB name sets and
//   reloc_bindings.tsv (bin/names.py): CCreatureActionBase::FrameUpdate 0x00694020, CBaseIntelligentPointer::GetPItem
//   0x00A01B50, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (STLport pointer-iterator spelling, the PDB's
//   is Dinkumware), CTCCoopSpirit::GetFocalPos 0x0066FFD0, CTCGraphicAppearance::GetFocalPos 0x004C1060, CCRC::Calc
//   0x004014A0, CBaseClass ctor 0x0099A2D0, vector<pair<unsigned long,C3DVector>>::_M_insert_overflow 0x0076ADA0,
//   CParticleUpdateParameters<unsigned long,unsigned long>::Update 0x0076C750 / dtor 0x006E2500,
//   CTCDParticleEmitter::SetEmitterUpdateParameters 0x006E11A0.
// Now on the shared headers (as CreateAttackEffect 0x008548B0): the local vector / CVectorMap / CTCDParticleEmitter models are gone, so this unit's copy of
//   vector<pair<unsigned long, C3DVector> >::_M_insert_overflow is the STLport text of 0x0076ADA0.
// Inline-budget: forceinline through FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_CTOR_FORCEINLINE and FABLE_RETAIL_CVECTORMAP_INSERT_FORCEINLINE -- retail expands the
//   constructor and both Inserts here; without them 559 and 475 bytes against 566.
// Inline-budget: noinline through FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N -- the helper calls (0x00768FC0, 0x00769000) in this unit's copy of
//   vector<pair<unsigned long, C3DVector> >::_M_insert_overflow 0x0076ADA0, which retail makes out of line.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_compiler.h"
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FOCAL
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_FORCEINLINE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_CTOR_FORCEINLINE
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_TYPED
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_CTOR
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCRC.h"

#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SpiritAttack.h"

#define CTCCoopSpirit CTCCoopSpiritFields
#include "engine/_quarantine/CTCCoopSpirit.h"
#undef CTCCoopSpirit
class CTCCoopSpirit : public CTCCoopSpiritFields { public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return (ETCInterfaceType)0xc7; }
    C3DVector GetFocalPos() const;               // 0x0066FFD0
};

void CCreatureAction_SpiritAttack::FrameUpdate()
{
    CCreatureActionBase::FrameUpdate();
    if (PTarget.Get() != 0 && !PTarget->IsDead() && PParticleEmitter.Get() != 0 && !PParticleEmitter->IsDead()) {
        CThing& target = *PTarget.Get();
        CTCDParticleEmitter* emitter = 0;
        PParticleEmitter->GetTC(&emitter);
        const CTCCoopSpirit* tc_spirit = 0;
        PCreature->GetTC(&tc_spirit);
        C3DVector start_pos = tc_spirit->GetFocalPos();
        start_pos.Z += 0.8f;
        C3DVector end_pos = target.GetTCGraphicAppearance()->GetFocalPos(1.0f);
        std::pair<unsigned long, C3DVector> u_start_pos(CCRC::Calc(0, "LIGHTNING_START", 15), start_pos);
        std::pair<unsigned long, C3DVector> u_end_pos(CCRC::Calc(0, "LIGHTNING_END", 13), end_pos);
        NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> update_params;
        update_params.VectorParams.Insert(u_start_pos);
        update_params.VectorParams.Insert(u_end_pos);
        update_params.Update();
        emitter->SetEmitterUpdateParameters(update_params);
    }
}
