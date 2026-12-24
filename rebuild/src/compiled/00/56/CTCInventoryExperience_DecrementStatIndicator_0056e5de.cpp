// Leaf: ?DecrementStatIndicator@CTCInventoryExperience@@QAEXXZ
// public: void __thiscall CTCInventoryExperience::DecrementStatIndicator(void)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056E5DE.
// CTCInventoryExperience::DecrementStatIndicator @ 0x0056e5de
// this=ecx. Decrement counter at this+0x1bc; clamp so it never goes negative.
#pragma optimize("s", on)
class CTCInventoryExperience { public:
    char pad[0x1bc];
    int count;
    void DecrementStatIndicator();
};
void CTCInventoryExperience::DecrementStatIndicator()
{
    if (count - 1 >= 0)
        --count;
}
