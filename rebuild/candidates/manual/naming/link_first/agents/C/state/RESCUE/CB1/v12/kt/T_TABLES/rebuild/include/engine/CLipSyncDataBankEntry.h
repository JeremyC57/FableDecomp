#ifndef FABLE_ENGINE_CLIPSYNCDATABANKENTRY_H
#define FABLE_ENGINE_CLIPSYNCDATABANKENTRY_H
#if defined(FABLE_RETAIL_DISPLAYNEXTMESSAGE_PASS30) || defined(FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES)
#include "engine/CIVCountedPointer.h"
// Ego_r TPI: Data is offset zero, Duration offset four. Native reads the float at +4.
class CLipSyncDataBankEntry {
public:
#ifdef FABLE_RETAIL_LIPSYNC_ENTRY_SIZEOF
    unsigned long Sizeof() const;
#endif
    float GetDuration() const { return Duration; }
private:
#ifdef FABLE_RETAIL_LIPSYNC_GETDATA_PASS33
    friend class CLipSyncDataBank;
    void BeginLoading(unsigned long index, CLipSyncDataBank& bank);
#endif
    class CData;
    CIVCountedPointer<CData> Data;
    float Duration;
};

#ifdef FABLE_RETAIL_LIPSYNC_ENTRY_SIZEOF
#include "engine/CResource.h"
#include "engine/CCountedPointer.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CLipSyncSampleData.h"
#include "engine/GFSizeof.h"
class CLipSyncDataBank;

// Ego_r's CData has its first counted pointer at +0x1c and the second at +0x24.
class CLipSyncDataBankEntry::CData : public CResource {
public:
    virtual ~CData();
    virtual bool UnloadResource();
    virtual bool IsResourceLoaded() const;
    virtual void OnResourceLoaded();
    unsigned long Sizeof() const {
        unsigned long size = sizeof(*this);
        size += GFPSizeof(LipSyncData);
        size += GFPSizeof(FileData);
        return size;
    }
private:
#ifdef FABLE_RETAIL_LIPSYNC_GETDATA_PASS33
    friend class CLipSyncDataBank;
public:
    void BuildLipSync();
private:
#endif
    CCountedPointer<CLipSyncSampleData> LipSyncData;
    CCountedPointer<CBankFileAsyncData> FileData;
    CLipSyncDataBankEntry* Owner;
    CLipSyncDataBank* Bank;
};
inline unsigned long CLipSyncDataBankEntry::Sizeof() const
{
    unsigned long size = sizeof(*this);
    if (Data.Get()) size += Data->Sizeof();
    return size;
}
#endif

#endif
#endif
