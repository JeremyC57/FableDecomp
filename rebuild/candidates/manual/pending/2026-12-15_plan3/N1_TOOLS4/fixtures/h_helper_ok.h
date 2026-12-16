// Retail-asm-helper: FixtureRotr
// Retail-asm: 0x00A00000 `ror eax, 13` (fixture evidence; the instruction the asm below contains)
#ifndef FIXTURE_H_HELPER_OK
#define FIXTURE_H_HELPER_OK
#ifdef FABLE_PORTABLE
inline unsigned long FixtureRotr(unsigned long v) { return (v >> 13) | (v << 19); }
#else
inline unsigned long FixtureRotr(unsigned long v)
{
    __asm mov eax, v
    __asm ror eax, 13
    __asm mov v, eax
    return v;
}
#endif
#endif
