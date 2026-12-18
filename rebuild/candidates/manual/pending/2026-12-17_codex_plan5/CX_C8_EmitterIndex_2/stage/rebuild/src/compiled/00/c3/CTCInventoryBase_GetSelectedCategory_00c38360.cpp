// Leaf: ??8@YI_NABVCEmitterKey@@0@Z
class CEmitterKey {
public:
    unsigned long Low, High;
};

bool __fastcall operator==(const CEmitterKey& self, const CEmitterKey& other)
{
    if (self.High != other.High)
        return false;
    return self.Low == other.Low;
}

