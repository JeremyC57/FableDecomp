// public: __thiscall Is16vec8::Is16vec8(union __m128i)
// Leaf: ??0Is16vec8@@QAE@T__m128i@@@Z
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C7B970; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_B1; best evidence, one source): the retail caller 0x00C843F0 (ResampleStereoRampFIR) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??0CUnprovenSSEVector_00c7b970@@QAE@T__m128i@@@Z.
// Model: the caller 0x00C843F0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   a scaffolding helper that emits the header inline member as a pick-any COMDAT (rule 3 inline + scaffolding helper home, the
//   0x0041C780 form; tinst3 helper form; generated at a6a7b45aa9).
#include <emmintrin.h>
#define _MM_8W(element, vector) (*((signed short*)&(vector) + (element)))
class M128 {
protected:
    __m128i vec;                                         
public:
    M128() {}
    M128(__m128i mm) { vec = mm; }
    operator __m128i() const { return vec; }
};
class I32vec4 : public M128 {
public:
    I32vec4() {}
    I32vec4(__m128i mm) : M128(mm) {}
    I32vec4& operator=(const M128& a) { return *this = (I32vec4)a; }
    I32vec4& operator+=(const I32vec4& a) { return *this = (I32vec4)_mm_add_epi32(vec, a); }
};
class Is32vec4 : public I32vec4 {
public:
    Is32vec4() {}
    Is32vec4(__m128i mm) : I32vec4(mm) {}
    Is32vec4& operator=(const M128& a) { return *this = (Is32vec4)a; }
    Is32vec4& operator+=(const I32vec4& a) { return *this = (Is32vec4)_mm_add_epi32(vec, a); }      
    Is32vec4 operator>>(int count) { return _mm_srai_epi32(vec, count); }                            
    Is32vec4& operator>>=(int count) { return *this = (Is32vec4)_mm_srai_epi32(vec, count); }        
};
class I16vec8 : public M128 {
public:
    I16vec8() {}
    I16vec8(__m128i mm) : M128(mm) {}
    I16vec8& operator=(const M128& a) { return *this = (I16vec8)a; }
};
class Is16vec8 : public I16vec8 {
public:
    Is16vec8() {}
    Is16vec8(__m128i mm) : I16vec8(mm) {}
    Is16vec8(signed short s7, signed short s6, signed short s5, signed short s4,
             signed short s3, signed short s2, signed short s1, signed short s0)
    {
        _MM_8W(0, vec) = s0; _MM_8W(1, vec) = s1; _MM_8W(2, vec) = s2; _MM_8W(3, vec) = s3;
        _MM_8W(4, vec) = s4; _MM_8W(5, vec) = s5; _MM_8W(6, vec) = s6; _MM_8W(7, vec) = s7;
    }
    Is16vec8& operator=(const M128& a) { return *this = (Is16vec8)a; }
};

#include <new>
namespace {
// Fidelity: scaffolding, not retail (rule 3 inline + scaffolding helper, the 0x0041C780 form): emits the header inline
//   body of Is16vec8 as a pick-any COMDAT; internal to this TU (hashed name), never called.
#pragma inline_depth(0)
void AutoEmit_00c7b970(void* where, __m128i a0)
{
    new (where) Is16vec8(a0);
}
#pragma inline_depth()
}
