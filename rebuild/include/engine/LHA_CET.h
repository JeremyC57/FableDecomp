#ifndef FABLE_ENGINE_LHA_CET_H
#define FABLE_ENGINE_LHA_CET_H
// LHA::CET, the event-trigger key a caller hands to LHA::CEngine::PlayEvent / FindEvent. Ego_r.pdb and FableWin.pdb type records: 0x14 bytes, virtual
// destructor in slot 0, the four members below, and the constructors (CBank*, const char*) and (CBank*, ETypes, unsigned int). Ego_r's copies without a
// bank and the copy constructor are not declared: no retail code uses them. Retail vftable 0x012B1A54 (one slot, no RTTI).
namespace LHA {
class CBank;
class CET {
public:
    enum ETypes { E_TYPE_NUM_ID = 0, E_TYPE_HASHED_TEXT = 1 };
    CET(CBank* bank, const char* textId);                                // 0x00C08720
    CET(CBank* bank, ETypes type, unsigned int numId);                   // 0x00C08750
    virtual ~CET();                                                      // 0x00C08780
    int NumType;                                                         // +0x04
    int NumId;                                                           // +0x08
    const char* TextId;                                                  // +0x0c
    CBank* Bank;                                                         // +0x10
};
}
#endif
