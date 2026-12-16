// Leaf: ?GetLocalGameEventPackageSet@CNetworkClient@@AAE_NPAVCGameEventPackageSet@@@Z
// Flags: /GS
class CGameEvent
{ public:
    long type;
    unsigned char player;
    unsigned char data[0x20];
    unsigned char endPos;
    unsigned char valid;
    unsigned char replacement;
public:
    void AddData(long, const void*);   // 0x009F1760
};
class CGameEventPackage
{ public:
    unsigned long sequence;
    unsigned long eventCount;
    CGameEvent events[40];
    void AddEvent(const CGameEvent* event);
    void Clear();
};
class CGameEventPackageSet
{ public:
    unsigned long packageCount;
    CGameEventPackage packages[50];
    void Clear();   // 0x009F1720
    void AddPackage(const CGameEventPackage* package);   // 0x009F16F0 (Ego_r + FableWin: const pointer)
};
class CMainGameComponent
{
public:
    bool IsTimeForServerUpdate(long frame) const;
};
class CNetworkClient
{
public:
    unsigned char unused0000[0x2010];
    CGameEventPackage localEventPackage;
    unsigned char unused2658[0x14];
    long localFrame;
    unsigned long checksum1;
    unsigned long checksum2;
    CMainGameComponent* gameComponent;

    private:
    bool GetLocalGameEventPackageSet(CGameEventPackageSet* packageSet);
    public:
};

bool CNetworkClient::GetLocalGameEventPackageSet(CGameEventPackageSet* packageSet)
{
    CGameEvent event;
    unsigned long copySource;
    event.player = 0xFF;
    event.valid = 0;
    unsigned char updateReady = static_cast<unsigned char>(
        gameComponent->IsTimeForServerUpdate(localFrame));
    if (updateReady == 1)
    {
        copySource = checksum1;
        event.type = 1;
        event.endPos = 0;
        event.valid = updateReady;
        event.replacement = 0;
        event.player = 0xFF;
        event.AddData(4, &copySource);
        copySource = checksum2;
        event.AddData(4, &copySource);
        copySource = static_cast<unsigned long>(localFrame);
        event.AddData(4, &copySource);
        ++localFrame;
        localEventPackage.AddEvent(&event);
        localEventPackage.sequence = static_cast<unsigned long>(localFrame);
        packageSet->Clear();
        packageSet->AddPackage(&localEventPackage);
        localEventPackage.Clear();
        return true;
    }
    return false;
}