// public: virtual long __thiscall CAnimFilterOf3Groups::Accepts(class CAnimationEntry const *)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073E1D0.
// CAnimFilterOf3Groups::Accepts(const CAnimationEntry*) -- accept an animation in any of three named groups.
// Retail: 0x0073E1D0, 278 bytes; vtable 0x01267480 slot 0.
// Leaf: ?Accepts@CAnimFilterOf3Groups@@UAEJPBVCAnimationEntry@@@Z
// No shared CAnimFilterOf3Groups, CAnimationEntry, CCharString or CDefString header exists.
// Filter layout agrees with landed Clone 0x0073E2F0: strings +4/+8/+c, CRCs +10/+14/+18.
// Entry group ID +8 agrees with sibling filter 0x0073E940; string data text pointer +0.
// Callee: CDefStringTable::GetStringAsCharArray 0x009D49F0; table 0x013CA828.
#include <string.h>
class CCharStringData { public: const char* Text; };
class CCharString { public:
    // The empty text is the class's own protected static member 0x0129AAF4 (Ego_d: ?NullChar@CCharString@@1DB).
    protected: static const char NullChar; public:
    CCharStringData* PStringData;
    const char* c_str() const { if (!PStringData) return &NullChar; return PStringData->Text; }
};
class CDefString { public: long TablePos; };
class CAnimationEntry { public: long BankIndex; CDefString AnimName; CDefString GroupName; void* Components; };
class CDefStringTable { public: const char* GetStringAsCharArray(long) const; }; // 0x009D49F0
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21) // 0x013CA828
struct CAnimFilterOf3Groups {
    virtual long Accepts(const CAnimationEntry* anim);
    CCharString Group1, Group2, Group3;
    unsigned long Group1CRC, Group2CRC, Group3CRC;
};
long CAnimFilterOf3Groups::Accepts(const CAnimationEntry* anim)
{
    if (!strcmp(GDefStringTable.GetStringAsCharArray(anim->GroupName.TablePos), Group1.c_str()) ||
        !strcmp(GDefStringTable.GetStringAsCharArray(anim->GroupName.TablePos), Group2.c_str()) ||
        !strcmp(GDefStringTable.GetStringAsCharArray(anim->GroupName.TablePos), Group3.c_str()))
        return 1;
    return 0;
}
