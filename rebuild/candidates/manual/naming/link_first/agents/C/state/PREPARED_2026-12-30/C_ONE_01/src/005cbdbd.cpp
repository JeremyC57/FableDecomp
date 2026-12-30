// bool IS_THING_DEAD<CThing *>(CThing *const &)
// Leaf: ??$IS_THING_DEAD@PAVCThing@@@@YI_NABQAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CBDBD.
// Name: as in the PDB name sets; the class is the one of the shared header.
class CThing { public: unsigned char _pad[0x91]; unsigned char Flags; };   // +0x91 bit 0: alive

template <class T> bool __fastcall IS_THING_DEAD(const T& thing)
{
    T p = thing;
    if (p && !(p->Flags & 1))
        return false;
    return true;
}
template bool __fastcall IS_THING_DEAD<CThing*>(CThing* const&);
