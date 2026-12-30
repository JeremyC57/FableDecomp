#ifndef FABLE_ENGINE_CLIPSYNCDATABANKENTRY_H
#define FABLE_ENGINE_CLIPSYNCDATABANKENTRY_H
#if defined(FABLE_RETAIL_DISPLAYNEXTMESSAGE_PASS30) || defined(FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES)
#include "engine/CIVCountedPointer.h"
// Ego_r TPI: Data is offset zero, Duration offset four. Native reads the float at +4.
class CLipSyncDataBankEntry {
public:
#ifdef FABLE_RETAIL_CLIPSYNCDATABANKENTRY_CTOR
    // Opt-in (row 0x00A43FF0 vector<CLipSyncDataBankEntry>::resize(n)): FableWin.pdb ??0CLipSyncDataBankEntry@@QAE@XZ, inline in retail
    // (null pointer and 0.0f stored for the temporary of resize(n, _Tp())).
    CLipSyncDataBankEntry() : Duration(0.0f) { }
#endif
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
#ifdef FABLE_RETAIL_LIPSYNC_CDATA_COMPGEN_DTOR
    // Opt-in (row 0x00A42980 and its file): the constructor stands in the class (BeginLoading expands it, 0x00A43580 is its copy). Ego_r.pdb and FableWin.pdb mark the
    // destructor as the compiler's, so the class declares none.
    // Needs FABLE_RETAIL_LIPSYNC_GETDATA_PASS33 (BuildLipSync, BeginLoading).
    CData(CLipSyncDataBankEntry& owner, CLipSyncDataBank& bank) : Owner(&owner), Bank(&bank) { }
#else
    virtual ~CData();
#endif
    virtual bool UnloadResource();
    virtual bool IsResourceLoaded() const;
    virtual void OnResourceLoaded();
#ifdef FABLE_RETAIL_LIPSYNC_CDATA_SIZEOF_ONE
    // Opt-in (row 0x00A43DF0, whose file defines it): FableWin.pdb has it on lines 425-430 of lib_lipsync_data_bank.cpp. No layout change.
    unsigned long Sizeof() const;                                        // 0x00A42AF0
#endif
#ifndef FABLE_RETAIL_LIPSYNC_CDATA_SIZEOF_ONE
    unsigned long Sizeof() const {
        unsigned long size = sizeof(*this);
        size += GFPSizeof(LipSyncData);
        size += GFPSizeof(FileData);
        return size;
    }
#endif
private:
#ifdef FABLE_RETAIL_LIPSYNC_CDATA_COMPGEN_DTOR
    friend class CLipSyncDataBankEntry;
#endif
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
