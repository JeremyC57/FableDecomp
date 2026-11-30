// CVersion::CVersion(unsigned char minor, unsigned char major, unsigned long build, unsigned long revision) -- store
// Leaf: ??0CVersion@@QAE@EEKK@Z
// NF537 (2026-11-30; item 4, NF533-1 screen): the two dword parameters take their Ego_r.pdb / FableWin.pdb type unsigned long (was long; the
//   same argument words, stored whole); no engine header for CVersion. the four version fields
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EA080, length 32 bytes. No callees.
// Shape: no frame; the two bytes are loaded (dl = arg1, cl = arg2) before the stores, the stores follow the
// member declaration order (+0 = arg2, +1 = arg1, +4 = arg3, +8 = arg4), `ret 10h` and `this` returned in eax.
// Layout: 12 bytes, no vtable (no engine header for CVersion); member names descriptive.
class CVersion { public:
    unsigned char m_major;      // +0x00 (second argument)
    unsigned char m_minor;      // +0x01 (first argument)
    long          m_build;      // +0x04
    long          m_revision;   // +0x08
    CVersion(unsigned char minor, unsigned char major, unsigned long build, unsigned long revision);
};

CVersion::CVersion(unsigned char minor, unsigned char major, unsigned long build, unsigned long revision)

    : m_major(major), m_minor(minor), m_build(build), m_revision(revision)
{
}