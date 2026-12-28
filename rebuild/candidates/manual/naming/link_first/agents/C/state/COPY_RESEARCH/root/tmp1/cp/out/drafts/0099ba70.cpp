// CWideString::Sprintf(string,...) -- format wide text using a fixed buffer or dynamic array.
// Inline-budget: real SetString is called at base settings; /d2inlT200 expands original string cleanup as native.
// Leaf: ?Sprintf@CWideString@@QAAXPBGZZ
// Retail:0099ba70,265 bytes,variadic cdecl member
// Flags: /Gr /GS /d2inlT200
// Unit switch: /Gr -- the free STLport helpers of the vector copies take their arguments in ecx / edx (0x0050E500, 0x005123A0). This function is the same without it.
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22   // the empty-range test in vector<unsigned short>::_M_fill_insert 0x005149F0
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#include <stdarg.h>
#include <wchar.h>
#include "fable_string.h"
#include "engine/CArray.h"
// Declared only: the vector's fill insert 0x005149F0 calls both helpers with the arguments in ecx / edx (/Gr); /d2inlT200 would expand them there.
namespace std {
template<> unsigned short* uninitialized_fill_n(unsigned short* first, unsigned int n, const unsigned short& x);          // 0x005123A0
template<> void fill(unsigned short* first, unsigned short* last, const unsigned short& x);                               // 0x0050E500
}
void CWideString::Sprintf(const wchar_t* string,...)
{
 const long HALF_STATIC_BUFFER_SIZE=4000;
 wchar_t sbuffer[HALF_STATIC_BUFFER_SIZE*2];
 CArray<wchar_t> dbuffer;
 wchar_t* temp_str=0;
 const long fmtlen=wcslen(string);
 if(fmtlen>HALF_STATIC_BUFFER_SIZE){
  dbuffer.resize(fmtlen+HALF_STATIC_BUFFER_SIZE);
  temp_str=&dbuffer[0];
 }else temp_str=sbuffer;
 long buffer_char_length=fmtlen+HALF_STATIC_BUFFER_SIZE;
 va_list arg_ptr;
 va_start(arg_ptr,string);
 long no_chars=_vsnwprintf(temp_str,buffer_char_length-1,string,arg_ptr);
 temp_str[buffer_char_length-1]=0;
 va_end(arg_ptr);
 if(no_chars<=buffer_char_length)SetString(temp_str);
}