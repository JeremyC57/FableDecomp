// Leaf: ?ResetPeak@CSoundResource@@QAEXXZ
// 0x00C377A0. Clears the float peak to zero at the same offset where Accumulate raises the maximum. Called by the resource visitor at 00c2a450.
struct CSoundResource {
    unsigned char Unrecovered00[12];
    unsigned long PeakBits;
    void ResetPeak();
};

void CSoundResource::ResetPeak()
{
    PeakBits = 0u;
}
