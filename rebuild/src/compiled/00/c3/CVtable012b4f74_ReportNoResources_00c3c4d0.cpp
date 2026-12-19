// CVtable_012b4f74::ReportNoResources(void* owner) -- slot 3 of the libpk CODA buffer base: refuses with C_ERR_NORESOURCES (-9)
// Leaf: ?ReportNoResources@CVtable_012b4f74@@UAEJPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C4D0, 8 bytes, thiscall, `mov eax,0FFFFFFF7h ; ret 4`; slot 3 of the base vtable 0x012B4F74
//   (cell 0x012B4F80) and, not overridden, of the derived buffer vtable 0x012B4F84 (cell 0x012B4F90); int3 padding to 0x00C3C4E0.
// Name (descriptive; libpk/GameCODA fork, no PDB or RTTI): -9 is C_ERR_NORESOURCES in the landed CodaGetErrorString 0x00C3CBD0 table.
//   The one argument is the owner the callers pass (0x00C43EF3 / 0x00C43F33 push their own `this` before `call [eax+0Ch]`).
// Layout: as the landed SetupEventNotification 0x00C3C4E0 model (descriptor +0x10, flags +0x2C); this body reads neither.
class CVtable_012b4f74 {                            // vtable 0x012B4F74 (no RTTI)
public:
    virtual void v00();
    virtual void Close();                           // slot 1 (0x00C3C450)
    virtual long SetupEventNotification(const void* desc);   // slot 2 (0x00C3C4E0)
    virtual long ReportNoResources(void* owner);   // slot 3
};

long CVtable_012b4f74::ReportNoResources(void* owner)
{
    return -9;                                      // C_ERR_NORESOURCES
}
