// CAIGameCameraBase::GetControlAngleXY  @ 0x00697080
// mov eax,[ecx]; sub esp,0x38; push 1.0f; lea edx,[esp+4]; push edx;
// call [eax+4]; mov ecx,eax; call 0xa0c380; add esp,0x38; ret
//
// __fastcall member: this arrives in ecx. Loads own vtable, calls slot 1
// (virtual, [eax+4]) passing a 0x38-byte scratch temp by address and 1.0f;
// the returned object pointer is the 'this' for a __fastcall float helper
// at 0xa0c380.

struct SomeObj;

// external float __fastcall helper at 0x00a0c380
// Naming (NF481 gen): 0x00A0C380 ?GetAngleXY@CCamera@@QBEMXZ (was ?Helper_0x00a0c380@@YIMPAUSomeObj@@@Z, MEMBER)
class CCamera { public: float GetAngleXY(void) const; };  /* NF481: PDB declaration (bodiless, r3) */

// 0x38-byte scratch temp (matches sub esp,0x38)
struct ScratchTemp {
    char data[0x38];
};

class CAIGameCameraBase { public:
    // vtable with at least 2 slots; slot 1 (index 1) = [eax+4]
    virtual SomeObj *vf0();
    virtual SomeObj *GetSomeObj(ScratchTemp *out, float t) const;   /* slot 1: PDB GetRenderCamera(float) const = 0 */
    virtual float GetControlAngleXY() const;                         /* slot 7 of ??_7CAIGameCameraBase@@6B@ */
};

float CAIGameCameraBase::GetControlAngleXY() const
{
    ScratchTemp tmp;
    SomeObj *o = this->GetSomeObj(&tmp, 1.0f);
    return reinterpret_cast<const CCamera*>(o)->GetAngleXY();
}
// Naming (NF493, 2026-11-29): self -> ?GetControlAngleXY@CAIGameCameraBase@@UBEMXZ (virtual const, both PDB sets; vftable 0x0125C1F4 slot 7 = this row, R484-1). The slot-1 stand-in takes const as its PDB slot (GetRenderCamera(float) const); the call is virtual (no symbol).
