// public: static void CCountedPointer<CTCLight::CLightInfo>::DeleteData(void *)
// Leaf: ?DeleteData@?$CCountedPointer@VCLightInfo@CTCLight@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006409A0, oracle length 8 bytes.
// Name: as in the PDB name sets; the class is the one of the shared header.
class CTCLight { public: class CLightInfo; };
template <class T> class CCountedPointer {
public:
    static void __fastcall DeleteData(void* data);
};
template <class T> void CCountedPointer<T>::DeleteData(void* data)
{
    ::operator delete(data);
}
template void __fastcall CCountedPointer<CTCLight::CLightInfo>::DeleteData(void*);
