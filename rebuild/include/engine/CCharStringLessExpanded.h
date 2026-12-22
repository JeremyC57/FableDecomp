#ifndef FABLE_ENGINE_CCHARSTRINGLESSEXPANDED_H
#define FABLE_ENGINE_CCHARSTRINGLESSEXPANDED_H
// less<CCharString> with CCharString::operator< expanded down to the call of CBasicString<char>::Compare 0x00411570, as retail has it in the tree
// functions of map<CCharString, EGameAction>: 0x00475861 _M_find, 0x004758E3 insert_unique, 0x004759AD _M_insert.
// Fidelity: scaffolding, not retail: the derived structs only reach the strings' protected members. Include after fable_string.h and the STLport header.
struct CStringText : CCharString {
    struct SStringText : CBasicString<char> { static FABLE_FORCEINLINE bool Less(const CBasicString<char>& a, const CBasicString<char>& b) { return Compare(((const SStringText&)a).PData, ((const SStringText&)b).PData) < 0; } };
    FABLE_FORCEINLINE bool Less(const CStringText& other) const
    {
        if (other.PStringData == PStringData)
            return false;
        if (PStringData == 0)
            return true;
        if (other.PStringData == 0)
            return false;
        return SStringText::Less(PStringData->Data, other.PStringData->Data);
    }
};
// The third parameter keeps this expanded copy apart from the real less<CCharString>::operator() 0x0042AAB3, which calls 0x00429950.
namespace std { template <> struct less<CCharString> { FABLE_FORCEINLINE bool operator()(const CCharString& x, const CCharString& y, int = 0) const { return ((const CStringText&)x).Less((const CStringText&)y); } }; }
#endif
