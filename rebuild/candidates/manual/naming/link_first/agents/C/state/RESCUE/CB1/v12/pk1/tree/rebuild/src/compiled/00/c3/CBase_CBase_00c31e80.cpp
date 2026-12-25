// Destructor of a polymorphic class with no members to release: MSVC still
// Leaf: ??1IDataStream@@UAE@XZ
// Naming (R1, 2026-12-24): the self was ??1T@@QAE@XZ.
// re-installs the vptr (`mov dword ptr [ecx], offset vftable`). The vtable
// address is a data relocation. __fastcall this=ecx.
struct IDataStream {
    virtual void Method() {}
    virtual ~IDataStream();
};
IDataStream::~IDataStream() {}