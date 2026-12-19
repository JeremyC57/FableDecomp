#ifndef FABLE_ENGINE_LHA_CDEBUGSYSTEM_H
#define FABLE_ENGINE_LHA_CDEBUGSYSTEM_H
// LHA::CDebugSystem: the debug interface LHA::CSystem::GetDebugSystem (slot 12) returns. FableWin TPI (class LHA::CDebugSystem, size 4).
namespace LHA {
class CDebugSystem {
public:
    virtual void SendCommand(const char* command) = 0;                                     // slot 0
    virtual ~CDebugSystem() {}                                                             // slot 1 (+0x04)
};
}
#endif
