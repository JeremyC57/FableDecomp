#ifndef FABLE_LIBPK_CSTREAMSOUNDBANK_H
#define FABLE_LIBPK_CSTREAMSOUNDBANK_H
#include "libpk/PKCTRList.h"
#include "libpk/CStreamBlockReader.h"
// Descriptive keyed lookup, native FindByKey slot17,20-byte native prefix.
class CStreamBankLookup:public PKCTRList<void> {
public:
 CStreamBankLookup();
 virtual int IsEqual(const void*,const void*)const;
 virtual int IsLess(const void*,const void*)const;
 virtual int IsKeyEqual(const void*,const void*)const;
 virtual int IsKeyLess(const void*,const void*)const;
 virtual void TransferAllFrom(CStreamBankLookup*);
 virtual void* FindByKey(const void*);
 unsigned char Unrecovered08[12];
};
// Native accessed prefix: block-reader4, sample lookup38,allocation key4c,driver lookup50.
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
// P50STREAM opt-in (row 0x00C12E50): the streamed bank is the object LHA::CEngine::PlayEvent receives as LHA::CBank&; the
// row reads it at offset 0 with no adjustment, so the interface is its first base and the +0 word is that base's vfptr.
#include "engine/LHA_CBank.h"
class CStreamSoundBank : public LHA::CBank {
public:
 // The concrete bank implements the interface (declarations only; nothing here defines or calls them).
 virtual void DeleteMe();
 virtual unsigned int GetAudioDriverCount();
 virtual LHA::CDriver* GetAudioDriver(unsigned int index);
 virtual void RemoveDeferredTriggerTable();
 virtual int GetDeferredTriggerParams(unsigned int key, unsigned int& offset, unsigned int& size);
 virtual bool SetBinaryLocation(const unsigned short* path);
 virtual ~CStreamSoundBank();
#else
class CStreamSoundBank {
public:
 unsigned char Unrecovered00[4];
#endif
 CStreamBlockReader* m_pStream;
#ifdef FABLE_RETAIL_CSTREAMSOUNDBANK_SAMPLE_ARRAY
 // Retail opt-in (NE3, 2026-12-22): the bank's sample pointer array (0x00C0ECE0 / 0x00C0EDF0 build it at +0x2C), walked by CSoundEventManager::ReleaseBank 0x00C12140.
 unsigned char Unrecovered08[0x24];
 struct CSample** Samples;                                            // +0x2c
 long SampleCapacity;                                                 // +0x30
 unsigned long SampleCount;                                           // +0x34
#else
 unsigned char Unrecovered08[0x30];
#endif
 CStreamBankLookup m_samples;
 long m_padding;
 CStreamBankLookup m_drivers;
};
#endif
