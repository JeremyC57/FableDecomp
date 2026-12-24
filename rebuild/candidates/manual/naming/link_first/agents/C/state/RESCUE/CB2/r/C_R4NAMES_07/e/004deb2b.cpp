// public: virtual void * __thiscall NThingShot::CTCShotDefinitionProjectilePredictive::`scalar deleting dtor'(unsigned int)
// Leaf: ??_GCTCShotDefinitionProjectilePredictive@NThingShot@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DEB2B.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("s", on)
namespace NThingShot {
class CTCShotDefinitionProjectile {
public:
    CTCShotDefinitionProjectile();
    virtual ~CTCShotDefinitionProjectile();                   // 0x004DC9D2
};
}
namespace NThingShot {
class CTCShotDefinitionProjectilePredictive : public CTCShotDefinitionProjectile {
public:
};
}

void* MakeOne_004deb2b() { return new NThingShot::CTCShotDefinitionProjectilePredictive; }   // forces the vtable and with it the deleting destructor; not part of the retail body
