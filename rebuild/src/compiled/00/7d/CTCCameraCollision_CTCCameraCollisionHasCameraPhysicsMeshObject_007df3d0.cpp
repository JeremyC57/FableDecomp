struct CTCWallMountEffectsField
{
    char pad0[0x28];
    void* field0x28;
};

class CTCWallMountEffects
{
public:
    bool HasEffect() const;

    char pad0[0xc];
    CTCWallMountEffectsField* field0xc;
};

bool CTCWallMountEffects::HasEffect() const
{
    return field0xc->field0x28 != 0 ? true : false;
}
// Naming (NF493, 2026-11-29): self ?HasCameraPhysicsMeshObject@CTCCameraCollision@@QAE_NXZ -> ?HasEffect@CTCWallMountEffects@@QBE_NXZ (both PDB sets; NF492: trusted caller CTCActionUseWallMount::OnActionUse is its donor caller, extent IN tc_wall_mount_effects, same member path as Ego_r's body). Local model renamed to its class (R487-1).
