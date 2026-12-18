// Leaf: ??M@YI_NABVCEmitterKey@@0@Z
#pragma optimize("s",on)
class CEmitterKey {
public:
    unsigned long Low, High;
};

bool __fastcall operator<(const CEmitterKey& self, const CEmitterKey& other)
{
    if (self.High == other.High)
        return self.Low < other.Low;
    return self.High < other.High;
}

