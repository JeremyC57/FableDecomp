exec(open('b4.py').read().split("W('00771230'")[0])
W('004c0240','NGraphicAppearance::CTCGraphicAppearance::SetPMeshEffect(..) -- gives the mesh an effect on behalf of an owner, or takes it away when there is none; the things carried get it too when asked','?SetPMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@QAEXV?$CIVCountedPointer@VCEngineMeshEffect@@@@_N11W4EAppearanceMeshEffectPriority@2@PAX@Z',485,
'BASE_OBJECT CCHARSTRING CCLASS DEF_CLASS_BASE CTCBASE CTHING CTHING_GETTC_EXPANDED CTHING_STATEACCESS C3DVECTOR CIVCOUNTEDPOINTER CIVCOUNTEDPOINTER_ASSIGN CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22 CIVCOUNTEDPOINTER_RELEASE_ISNULL CENGINEPERSISTENTPRIMITIVEBASE CTCCARRYING_ALLCARRIED CTCGRAPHICAPPEARANCE_MOVEMENT CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23 CTCGRAPHICAPPEARANCE_MESHEFFECT CTCGRAPHICAPPEARANCE_HIGHLIGHT STLP_LIST','fable_string.h stlport/fable_containers.h engine/CThing.h engine/CTCCarrying.h engine/NGraphicAppearance_CTCGraphicAppearance.h','''namespace NGraphicAppearance {

// FableWin.pdb 0x01D07550: the constructor makes only the counted pointer; retail expands it here.
inline CTCGraphicAppearance::CMeshEffectPriorityEntry::CMeshEffectPriorityEntry()
{
}

void CTCGraphicAppearance::SetPMeshEffect(CIVCountedPointer<CEngineMeshEffect> effect, bool effects_carried_items, bool effects_weapons,
                                          bool inherited_from_carrier, EAppearanceMeshEffectPriority priority, void* owner)
{
    if (effects_weapons || !ParentThing->HasTC(TCI_WEAPON)) {
        if (effect.IsNull())
            ClearMeshEffect(owner);
        CMeshEffectPriorityEntry entry;
        entry.PEffect = effect;
        entry.Priority = priority;
        entry.EffectsCarriedItems = effects_carried_items;
        entry.EffectsWeapons = effects_weapons;
        entry.InheritedFromCarrier = inherited_from_carrier;
        MeshEffects[owner] = entry;
    }
    CTCCarrying* carrying;
    if (effects_carried_items && ParentThing->GetTC(TCI_CARRYING, &carrying)) {
        std::vector<CThing*> carried;
        carrying->GetAllCarriedThings(carried);
        for (unsigned long i = 0; i < carried.size(); ++i) {
            CThing* thing = carried[i];
            CTCGraphicAppearance* appearance;
            if ((effects_weapons || !thing->HasTC(TCI_WEAPON)) && thing->GetTC(TCI_GRAPHIC_APPEARANCE_NEW, &appearance))
                appearance->SetPMeshEffect(effect, effects_carried_items, effects_weapons, true, priority, owner);
        }
    }
    ParentThing->AddToRenderList();
    UpdatePrimitiveReasons |= 4;
}

}''','Callees: ClearMeshEffect 0x004BFE20, the operator[] of the map 0x004C5B90, the LowerBound of the component map 0x0040F020,\nCTCCarrying::GetAllCarriedThings 0x006A2220, CThing::AddToRenderList 0x004C7AC0, itself for each thing carried.')
W('00703590','CThingObject::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- after the preparation of the base class: the weapon trail, the stock item and the tavern game draw what they have; then the graphic appearance, at the place of the carrier when the thing is carried','?DrawPreparePrimitivesForRendering@CThingObject@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z',0,
TH+'C3DVECTOR CENGINEPERSISTENTPRIMITIVEBASE CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE CTCPHYSICSBASE CTCPHYSICSBASE_GETINTERPOLATORS CTHING_GETTC_EXPANDED CTHINGPHYSICAL CTHINGPHYSICAL_OVERRIDES CTHINGGAMEOBJECT CTHINGOBJECT_OVERRIDES CTCWEAPONTRAIL_UPDATE WEAPON_TRAIL_DRAW_PASS29 CTCSTOCKITEM CTCTAVERNGAME CTCCARRYABLE_ISCARRIED CTCCARRYABLE_CARRIEDPOSITIONINTERPOLATORS CTCPARTICLEATTACHMENTTRACKER_UPDATEATTACHEDPARTICLES CTCGRAPHICAPPEARANCE_DRAW C3DPOSITIONINTERPOLATOR C3DPOSITIONINTERPOLATOR_BASE C3DPOSITIONINTERPOLATOR_DEFAULT_CTOR_INLINE C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR C3DORIENTATIONINTERPOLATOR_DEFAULT_CTOR_INLINE C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR','fable_string.h engine/ETCInterfaceType.h engine/CEnginePrimitivePrepareInfo.h engine/CThingObject.h engine/CTCPhysicsBase.h engine/CTCWeaponTrail.h engine/CTCStockItem.h engine/CTCTavernGame.h engine/CTCCarryable.h engine/CTCParticleAttachmentTracker.h engine/C3DPositionInterpolator.h engine/C3DOrientationInterpolator.h engine/NGraphicAppearance_CTCGraphicAppearance.h','''extern bool g_ShowWeaponTrails;                                      // 0x0137548E

bool CThingObject::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (CThingPhysical::DrawPreparePrimitivesForRendering(info)) {
        const CTCWeaponTrail* trail;
        if (g_ShowWeaponTrails && PeekTC(TCI_WEAPON_TRAIL, &trail))
            trail->DrawAddWeaponTrails(info);
        CTCStockItem* stock_item;
        if (GetTC(&stock_item))
            stock_item->DrawPreparePrimitivesForRendering(info);
        CTCTavernGame* tavern_game;
        if (GetTC(&tavern_game))
            tavern_game->DrawPreparePrimitivesForRendering(info);
        C3DPositionInterpolator position;
        C3DOrientationInterpolator orientation;
        const CTCCarryable* carryable;
        if (PeekTC(&carryable) && carryable->IsCarried()) {
            carryable->GetCarriedPositionInfo(position, orientation, info.Interpolate.Current.WFInterpolate);
            PhysicsTC->ResetPosition(position.EndPosition);
            PhysicsTC->ResetRHSet(orientation.EndOrientation);
            CTCParticleAttachmentTracker* tracker;
            if (GetTC(&tracker))
                tracker->UpdateAttachedParticles(info.Interpolate.Current.WFInterpolate);
        } else {
            PhysicsTC->GetPositionInterpolator(position);
            PhysicsTC->GetOrientationInterpolator(orientation);
        }
        if (PTCGraphicAppearance)
            PTCGraphicAppearance->Draw(info, position, orientation);
        return true;
    }
    return false;
}''','Slot 36 of the class table of CThingObject. Callees: CThingPhysical::DrawPreparePrimitivesForRendering 0x006A64D0, CTCWeaponTrail::DrawAddWeaponTrails\n0x0076E6A0, the LowerBound of the component map 0x0040F020 / 0x004365B0, CTCCarryable::GetCarriedPositionInfo 0x00705B00,\nCTCParticleAttachmentTracker::UpdateAttachedParticles 0x0071A9C0, CTCPhysicsBase::GetPositionInterpolator 0x006B0250 and\nGetOrientationInterpolator 0x006B0460, NGraphicAppearance::CTCGraphicAppearance::Draw 0x004BE490.')
