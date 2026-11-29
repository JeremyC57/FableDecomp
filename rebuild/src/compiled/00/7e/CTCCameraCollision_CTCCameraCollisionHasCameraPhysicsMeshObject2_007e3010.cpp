class CTCCameraCollision { public:
    void* field_0;
    void* field_4;
    void* field_8;
    struct Inner { char pad[0x28]; void* field_28; } *field_c;

    bool HasCameraPhysicsMeshObject() const;
};

bool CTCCameraCollision::HasCameraPhysicsMeshObject() const
{
    return field_c->field_28 ? true : false;   /* the `!= 0` spelling of a bool return adds xor / setne cl / mov al,cl */
}
// Naming (NF493, 2026-11-29): self ?HasCameraPhysicsMeshObject_2@CTCCameraCollision@@QAIEPAX@Z -> ?HasCameraPhysicsMeshObject@CTCCameraCollision@@QBE_NXZ (both PDB sets; NF492: extent IN tc_camera_collision, caller NCameraModes::CTools::GetThingPointIntersectionFromTo is a donor caller). The __fastcall member with an unused edx slot became the PDB thiscall const member (same call sequence); the conditional spelling keeps the HEAD test / setne al bytes (work/var: `!= 0` with a bool return is 3 instructions longer).
