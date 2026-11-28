// ChangeCameraAngle @ 009fd640  (CEngine::ChangeCameraAngle)
// Leaf: ?CEngine_ChangeCameraAngle@@YIXPAVCEngine@@@Z
struct CCameraSub;

// The method called on the sub-object at [this+0x280]; __fastcall, no args, void.
// Naming (NF481 gen): 0x00A696D0 ?Uninitialise@CTextureManager@@QAEXXZ (was ?CCameraSub_Reset@@YIXPAUCCameraSub@@@Z, MEMBER)
class CTextureManager { public: void Uninitialise(void); };  /* NF481: PDB declaration (bodiless, r3) */

class CEngine { public:
    char pad0[0x1f8];
    unsigned char flag_1f8;   // [this+0x1f8]
    char pad1[0x280 - 0x1f8 - 1];
    CCameraSub* sub_280;      // [this+0x280]
};

void __fastcall CEngine_ChangeCameraAngle(CEngine* self)
{
    reinterpret_cast<CTextureManager*>(self->sub_280)->Uninitialise();
    self->flag_1f8 = 0;
}