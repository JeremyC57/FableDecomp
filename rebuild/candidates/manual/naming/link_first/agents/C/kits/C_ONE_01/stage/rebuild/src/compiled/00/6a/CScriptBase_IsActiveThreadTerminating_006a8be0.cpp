struct SubThread {
// Leaf: ??RCThingFilter_IsRegionEntranceActive@@QBE_NABVCThing@@@Z
    char pad[0xc];
    bool terminating; // +0xc
};

class CScriptBase { public:
    char pad0[0x2c];
    unsigned int flags;        // +0x2c
    char pad1[0x5c - 0x2c - 4];
    SubThread* activeThread;    // +0x5c
};

class CThing;
class CThingFilter_IsRegionEntranceActive {
public:
    bool operator()(const CThing& thing) const;
};

bool CThingFilter_IsRegionEntranceActive::operator()(const CThing& thing) const
{
    const CScriptBase* self = (const CScriptBase*)&thing;
    if (self->flags & 8)
        return self->activeThread->terminating;
    return false;
}