// public: long __thiscall CTCAISummon::GetNumberMySummonLimit(void) const
// Leaf: ?GetNumberMySummonLimit@CTCAISummon@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FDE60.
// Name: as in the PDB name sets; the class is the one of the shared header.
struct I_007fde60 { char pad[0x38]; unsigned long f; };
// Leaf: ?M@C_007fde60@@QAEKXZ
class CTCAISummon { public: char pad[0xc]; I_007fde60* p; long GetNumberMySummonLimit() const; };
long CTCAISummon::GetNumberMySummonLimit() const{ return this->p->f; }
