// CClock::GetTime() const -- the time at +0x00
// Leaf: ?GetTime@CClock@@QBEKXZ
// Name: descriptive (libpk has no PDB and no RTTI; GameCODA 2.10 SDK searched: no name), the spelling of the callers 0x00C44BD0 and 0x00C46F90, which compare due times with it.
#pragma pack(push,1)
struct CClock {
    int field;
    unsigned long GetTime() const;
};
#pragma pack(pop)
unsigned long CClock::GetTime() const { return this->field; }