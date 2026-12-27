#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CSoundSystem.h"
#ifdef FABLE_TEST_WITH_RELEASE_OWNER
#include "engine/LHA_CBank.h"
#endif

static PKCCustomDrivers* active;
static void* source;
static unsigned posts, deletes;
static CStreamSoundBank* expectedHost;
void __cdecl operator delete(void* block)
{
    if (block && block==active) {
        assert(!expectedHost);
        ++deletes;
    }
    free(block);
}
#ifdef FABLE_TEST_WITH_RELEASE_OWNER
LHA::CBank::~CBank() {}
struct CTestBank : public LHA::CBank {   // stands for the bank: the destructor calls slot 0 of what the drivers hold
    virtual void DeleteMe()
    {
        if (this != reinterpret_cast<CTestBank*>(expectedHost) || active->m_pHelper != expectedHost || active->m_pSource != source)
            abort();
        expectedHost = 0;
        ++posts;
    }
    virtual unsigned int GetAudioDriverCount() { abort(); return 0; }
    virtual LHA::CDriver* GetAudioDriver(unsigned int) { abort(); return 0; }
    virtual void RemoveDeferredTriggerTable() { abort(); }
    virtual int GetDeferredTriggerParams(unsigned int, unsigned int&, unsigned int&) { abort(); return 0; }
    virtual bool SetBinaryLocation(const unsigned short*) { abort(); return false; }
};

#else
inline PKCCustomDrivers::~PKCCustomDrivers()
{
    assert(this==active && m_pSource==source && m_pHelper==expectedHost);
    if (m_pHelper) ++posts;
    m_pHelper=0;
    expectedHost=0;
}
#endif
inline LHA::CDriver* PKCCustomDrivers::Add16BitDriver(void*, const LHA::C16BitDescriptor&,
                                             const LHA::CResourceOptions&)
{
    abort();
    return 0;
}
inline int PKCCustomDrivers::RemoveDriver(LHA::CDriver*) { abort(); return 0; }

inline PKCCustomDrivers::PKCCustomDrivers(void* source) : m_pSource(source), m_pHelper(0) {}
template<class T> static void require(T method) { if (!method) abort(); }

int main()
{
    require(&PKCCustomDrivers::Add16BitDriver);
    require(&PKCCustomDrivers::RemoveDriver);
#ifdef FABLE_TEST_WITH_RELEASE_OWNER
    CTestBank host;
#endif
    unsigned words[4]={0};
    for (unsigned i=0; i<4096; ++i) {
        source=i&2 ? &words[(i>>2)&3] : 0;
        active=new PKCCustomDrivers(source);
#ifdef FABLE_TEST_WITH_RELEASE_OWNER
        expectedHost=i&1 ? reinterpret_cast<CStreamSoundBank*>(&host) : 0;
#else
        expectedHost=i&1 ? reinterpret_cast<CStreamSoundBank*>(words) : 0;
#endif
        active->m_pHelper=expectedHost;
        unsigned saved=posts;
        delete active;
        assert(posts==saved+(i&1) && deletes==i+1);
        active=0;
        delete active;
        assert(deletes==i+1);
    }
    puts("00c097f0_TEST PASS 4096 typed deletes plus null");
    return 0;
}
