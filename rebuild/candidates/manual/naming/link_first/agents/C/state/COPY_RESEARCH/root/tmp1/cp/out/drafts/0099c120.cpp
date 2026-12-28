// global::operator+(const CWideString& left,wchar_t right) -- Copy the left string, append the right value and return the result.
// Leaf: ??H@YI?AVCWideString@@ABV0@G@Z
// Flags: /Gr
// Identity: Ego_r.pdb 0x00B03400 / FableWin.pdb 0x02F67910 ??H@YI?AVCWideString@@ABV0@_W@Z (G here: wchar_t is unsigned short under the
//   retail flags), a free fastcall overload. Callees: operator+=(wchar_t) 0x0099B9A0, UnassignString 0x0099B4D0 (out of line inside the
//   expanded copy constructor), free 0x00BFEA14 / operator delete 0x00BFE9BC (the expanded destructor); NoStrings 0x013BCA20.
// Shape: `CWideString result(left); result += right; return result;` -- no NRVO, so the return copies through the expanded copy
//   constructor and the local runs the expanded destructor (the CWideString TU defines both inline: FABLE_RETAIL_CWIDESTRING_COPYCTOR_INLINE /
//   _DTOR_INLINE, bodies of the owners 0x0099B720 / 0x0099B510).
// Name fix (NF220, 2026-11-21, q12401): ported off the local CWideString / CWideStringData / STLport models onto fable_string.h
//   (FABLE_RETAIL_CWIDESTRING + _SPRINTF_ORIGINAL, the landed 0x0099BA70 / 0x0099B4D0 setup), so this TU no longer defines
//   UnassignString strongly (59 B v retail 62): its copy is now the header's pick-any 62-byte body (0x0099B4D0's).
// Fidelity: retail's CWideString TU keeps the local's data pointer in esi across operator+= and UnassignString: c2 needs the
//   address-taking callees' bodies in the TU. Measured (NF220): header only = DIFFER 184 v 177 (the local reloaded after each call);
//   with the bodies of operator+=(wchar_t), MakeOwnCopyOfData and AllocStringData in view = EQUAL. They are the texts
//   of the owner rows 0x0099B9A0 (below, inline), 0x0099B560 and 0x0099B3C0 (shared header, WIDE_COPY / WIDE_ALLOC), pick-any and equal to them.
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_COPYCTOR_INLINE
#define FABLE_RETAIL_CWIDESTRING_DTOR_INLINE
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
#define FABLE_RETAIL_WIDE_ALLOC_PASS33
#define FABLE_RETAIL_WIDE_COPY_PASS33
#define FABLE_RETAIL_CWIDESTRING_ADDCHAR
#define FABLE_RETAIL_CWIDESTRINGDATA_APPEND_CHAR
#define FABLE_RETAIL_CWIDESTRING_FILL_PASS32
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

namespace std { template<> void basic_string<unsigned short>::reserve(size_type count); }   // 0x0099C990: the landed specialization, declared only

// The text of the owner row 0x0099B9A0, inline: retail's CWideString unit has it in sight and calls it.
// Inline-budget: inline_depth(0) -- the one call AllocStringData(text, -1) of operator+=(wchar_t): retail calls it at 0x0099BA59; without it VC7.1
//   expands AllocStringData there (282 bytes v 201), because operator+ needs that body in view (header WIDE_LITERAL_PASS33 has the same device).
inline const CWideString& CWideString::operator+=(wchar_t c)
{
    if (PStringData) {
        MakeOwnCopyOfData();
        PStringData->Append(c);
    } else {
        wchar_t text[2];
        text[0] = c;
        text[1] = 0;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (c)
            PStringData = AllocStringData(text, -1);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    return *this;
}

CWideString __fastcall operator+(const CWideString& left, wchar_t right)
{
    CWideString result(left);
    result += right;
    return result;
}
