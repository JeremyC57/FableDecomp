// Leaf: ?ReturnZeroChar_00654f46@T@@QAEDXZ
// Name: ReturnZeroChar_00654f46 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ReturnZeroChar) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
#pragma optimize("s",on)
// One-byte local zeroed through the intrinsic memset path and read straight back.
// VC7.1 emits `push edi; xor eax,eax; lea edi,[ebp-1]; stosb; mov al,[ebp-1]`.
// The return type is `char`, NOT `bool` — a bool return adds the `neg/sbb/neg`
// normalisation and the bytes no longer match. __fastcall this=ecx, no args.
#include <string.h>
#pragma intrinsic(memset)
struct T { char ReturnZeroChar_00654f46(); };
char T::ReturnZeroChar_00654f46() {
    char flag;
    memset((void*)&flag, 0, 1);
    return flag;
}