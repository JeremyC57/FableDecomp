// CClassFactory::GetClassNumberFromName(const CCharString& name) -- index of the used class type whose name equals `name`; otherwise builds "Unable to find class with name <name>" and throws CGenericException
// Leaf: ?GetClassNumberFromName@CClassFactory@@IBEJABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A37060, 208 bytes incl. padding (ret 4).
// Callees: Compare(const char*, const char*) @ 0x00411570 (__fastcall, in the inline CCharString ==),
//          CCharString(const char*, long) @ 0x0099EBF0, operator+(const CCharString&, const char*) @ 0x0099F600,
//          operator+(const CCharString&, const CCharString&) @ 0x0099F570 (both __fastcall, result in ecx),
//          ~CCharString @ 0x0099EAE0, operator const char* @ 0x0099E4C0, _CxxThrowException @ 0x00BFEB84
//          (ThrowInfo 0x013692F8 = CGenericException, a 1-byte empty class). Strings "" 0x0122D70E,
//          "Unable to find class with name " 0x0129CF3C.
// Layout: retail CClassFactory (landed ReregisterAllocatedClass 0x00A37300 model; rebuild/include/engine/CClassFactory.h is
//          the Ego_r layout, 4 bytes larger before MaxClassTypeID): ClassTypeInfo vector {first +4}, MaxClassTypeID +0x10;
//          20-byte CClassTypeInfo: Used +8, Name +0x10 (CCharString).
// Shape: the CCharString == of the landed CMapBrushList::GetScriptedMapBrush (same block, or equal lengths and Compare == 0);
//          the message is traced by reference (release build: only the const char* conversion survives); no EH frame.
#include <stddef.h>
template <class T> class CBasicString { public:           // Ego_r.pdb: the characters and their length
    T*            PData;                                 // +0x00
    unsigned long StringLength;                          // +0x04
    bool operator==(const CBasicString& other) const     // 0x004A93C0
    {
        if (StringLength != other.StringLength)
            return false;
        return Compare(PData, other.PData) == 0;
    }
protected:
    static long __fastcall Compare(const T* a, const T* b);   // 0x00411570 (Ego_r.pdb ?Compare@?$CBasicString@D@@KIJPBD0@Z, protected static)
};
class CCharStringData { public:                          // the shared string block
    CBasicString<char> Data;                             // +0x00
};
class CCharString { public:
    CCharStringData* PStringData;
    bool operator==(const CCharString& other) const
    {
        CCharStringData* a = PStringData;
        CCharStringData* b = other.PStringData;
        if (a == b)
            return true;
        if (a && b)
            return a->Data == b->Data;
        return false;
    }
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
    operator const char*() const;                       // 0x0099E4C0
};
CCharString __fastcall operator+(const CCharString& left, const char* right);          // 0x0099F600
CCharString __fastcall operator+(const CCharString& left, const CCharString& right);   // 0x0099F570

inline void TraceError(const CCharString& text) { (const char*)text; }

#include "engine/CGenericException.h"

struct CClassTypeInfo_Retail {                  // 20 bytes
    void*         TypeList;                     // +0x00 (retail list: sentinel pointer)
    unsigned long NoAllocated;                  // +0x04
    bool          Used;                         // +0x08
    bool          Local;                        // +0x09
    void*         AllocFunc;                    // +0x0C
    CCharString   Name;                         // +0x10
};

class CClassFactory { public:
    void*                  __vftable;           // +0x00
    CClassTypeInfo_Retail* ClassTypeInfo_first; // +0x04
    CClassTypeInfo_Retail* ClassTypeInfo_last;  // +0x08
    CClassTypeInfo_Retail* ClassTypeInfo_end;   // +0x0C
    unsigned long          MaxClassTypeID;      // +0x10
    unsigned long          NoAllocatedClasses;  // +0x14
    protected:
    long GetClassNumberFromName(const CCharString& name) const;
    public:
};

long CClassFactory::GetClassNumberFromName(const CCharString& name) const
{
    unsigned long count = MaxClassTypeID;
    unsigned long i = 0;
    if (i < count) {
        const CCharString* n = &ClassTypeInfo_first->Name;
        do {
            const CClassTypeInfo_Retail* info = (const CClassTypeInfo_Retail*)((const char*)n - offsetof(CClassTypeInfo_Retail, Name));
            if (info->Used && name == *n)
                return i;
            ++i;
            n = &info[1].Name;
        } while (i < count);
    }
    CCharString message = CCharString("") + "Unable to find class with name " + name;
    TraceError(message);
    CGenericException exception;
    throw exception;
}