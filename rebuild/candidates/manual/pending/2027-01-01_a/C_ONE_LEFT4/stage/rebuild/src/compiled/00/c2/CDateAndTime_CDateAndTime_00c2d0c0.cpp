// CAtmosLimits::CAtmosLimits(long first, long second) -- stores the two counters
// Leaf: ??0CAtmosLimits@@QAE@JJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D0C0, 18 bytes, thiscall, `ret 8`, returns this.
// Identity: a constructor. Its only caller, the constructor of the atmosphere system 0x00C14E40, builds the member at +0x70 with (0, limit); the first counter is the one that
//   0x00C14DD0 counts up at every step of the system.
// Name: descriptive. libpk is in no PDB name set and has no RTTI; libpk/CSoundAtmos.h declares the class.
#include "libpk/CSoundAtmos.h"

CAtmosLimits::CAtmosLimits(long first, long second) : m_first(first), m_second(second) { }
