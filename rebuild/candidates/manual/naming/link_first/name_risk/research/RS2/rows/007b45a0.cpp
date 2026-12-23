// Leaf: Transfer
// Grade: RELOCATION_MATCH 208/208 on the corrected span 0x007B45A0+208 (code + embedded jump table; bounds audit) -- catalog row 224 B also held the 3-byte `ret 4` stub at 0x007B4670
// CPersistContext::Transfer<ECrimeSeverity>(const char* name, ECrimeSeverity& value, const ECrimeSeverity& defaultValue) -- persist one enum member ("LastCrimeSeenSeverity"): CRC-check the key, then by mode text load (seeding the default first when asked), text save, binary load, binary save as a long, or reset to the default
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B45A0, `ret 0Ch`. Called from Save_TransferCriminalRecord (0x007B3760) with the key "LastCrimeSeenSeverity".
// Callees: CPersistContext::CheckCRC 0x00404500, CDataOutputStream::WriteSLONG 0x00993EB0 (catalogued "WriteCBYTE"),
//   CPersistTraits<T>::TransferBinaryIn 0x0047926C, CPersistContext::TransferObjectSaveText 0x009BAD60 and TransferObjectLoadText
//   0x009BBA40 (both take the CPersistContext_TransferableComponent<T> wrapper, vtable 0x0126D7EC).
// Shape: the speed-optimised sibling of the landed size-TU CDefIndex instantiation 0x005CC1E8. The persist mode
//   (CPersistContext +0x18: 0 text load, 1 text save, 2 binary load, 3 binary save, 4 reset) is a closed enum, so the switch
//   ends in `default: __assume(0)` and VC7.1 emits the bare `jmp [eax*4+table]`; the case bodies are laid out in source
//   order and retail has them 4,3,2,1,0. the traits object of the binary-load arm is empty and lives in the dead value-argument slot (`lea ecx,[esp+20h]` once the value is in eax). The 8-byte frame is the {vtable, value*} wrapper of the text arms.
//   The enum's name is descriptive (from the key); it is a 4-byte enum written with WriteLong.
class CDataOutputStream { public:
public:
    void WriteSLONG(long);   // 0x00993EB0
};
class CMemoryDataInputStream;
enum ECrimeSeverity { ECrimeSeverity_Default };

template <class T> struct CPersistTraits {
    CPersistTraits() {}
    void TransferBinaryIn(CMemoryDataInputStream& stream, T& value);   // 0x0047926C for this T
};

class CPersistContext; class CStringParser; class CCharString;
class CPersistContext_TransferableComponentGenericType {
public:
    virtual void TransferOut(CPersistContext &, CCharString &) = 0;
    virtual void TransferIn(CPersistContext &, CStringParser &) = 0;
private: public:

};
template <class T> struct CPersistContext_TransferableComponent : CPersistContext_TransferableComponentGenericType {
private:
    virtual void TransferOut(CPersistContext &, CCharString &);
    virtual void TransferIn(CPersistContext &, CStringParser &);
public:   // vtable 0x0126D7EC
    T* Value;
    CPersistContext_TransferableComponent(T& value) : Value(&value) {}

};

class CPersistContext { public:
    unsigned char           _pad00[0x14];
    bool                    UseDefaults;          // +0x14
    unsigned char           _pad15[3];
    long                    Mode;                 // +0x18
    unsigned char           _pad1c[8];
    CMemoryDataInputStream* PLoadStream;           // +0x24
    CDataOutputStream*      PSaveStream;           // +0x28
    protected: void CheckCRC(const char* name); public:              // 0x00404500
    protected: void TransferObjectSaveText(const char* name, CPersistContext_TransferableComponentGenericType& item); public:   // 0x009BAD60
    protected: void TransferObjectLoadText(const char* name, CPersistContext_TransferableComponentGenericType& item); public:   // 0x009BBA40
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);
};

template <class T>
void CPersistContext::Transfer(const char* name, T& value, const T& defaultValue)
{
    CheckCRC(name);
    switch (Mode) {
    case 4:
        value = defaultValue;
        break;
    case 3:
        PSaveStream->WriteSLONG(value);
        break;
    case 2:
        CPersistTraits<T>().TransferBinaryIn(*PLoadStream, value);
        break;
    case 1: {
        CPersistContext_TransferableComponent<T> item(value);
        TransferObjectSaveText(name, item);
        break;
    }
    case 0: {
        if (UseDefaults)
            value = defaultValue;
        CPersistContext_TransferableComponent<T> item(value);
        TransferObjectLoadText(name, item);
        break;
    }
    default:
        __assume(0);
    }
}

template void CPersistContext::Transfer<ECrimeSeverity>(const char* name, ECrimeSeverity& value, const ECrimeSeverity& defaultValue);