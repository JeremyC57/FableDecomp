#ifndef FABLE_ENGINE_LHA_CBANK_H
#define FABLE_ENGINE_LHA_CBANK_H
namespace LHA {
class CDriver;
class CBank {
public:
    virtual void DeleteMe() = 0;
    virtual unsigned int GetAudioDriverCount() = 0;
    virtual CDriver* GetAudioDriver(unsigned int index) = 0;
    virtual void RemoveDeferredTriggerTable() = 0;
    virtual int GetDeferredTriggerParams(unsigned int key, unsigned int& offset, unsigned int& size) = 0;
    virtual bool SetBinaryLocation(const unsigned short* path) = 0;
    virtual ~CBank() {}
};
}
#endif
