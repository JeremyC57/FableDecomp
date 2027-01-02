#ifndef FABLE_LIBPK_PKCBUFFEREDREADER_H
#define FABLE_LIBPK_PKCBUFFEREDREADER_H
#ifdef FABLE_RETAIL_PKCBUFFEREDREADER_POLL_PASS23
#ifndef FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#define FABLE_RETAIL_PKCMAILBOX_BUFFEREDREADER_PASS23
#endif
#include "libpk/PKCMailbox.h"
// Layout: actual native reader00c4b160 uses mailbox+48 and outstanding+68.
// Untouched leading state remains opaque; no fields or vtable are fabricated.
// Class stem is the original PKCBufferedReader.cpp assertion; field and Poll
// names are descriptive, with unavailable original libpk symbols documented.
#if defined(FABLE_RETAIL_CSEGMENTFILE_PASS23) || defined(FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23)
#include "libpk/PKCBufferedReaderParams.h"
#endif
#ifdef FABLE_RETAIL_PKCBUFFEREDREADER_STREAM
// The switch in 0x00C4AFD0 shows the values: 0 adds the current position, 1 the size (+0x20), 2 takes the offset as it is. Descriptive names.
enum ESeekOrigin { SEEK_ORIGIN_CURRENT = 0, SEEK_ORIGIN_END = 1, SEEK_ORIGIN_START = 2 };
#endif
#ifdef FABLE_RETAIL_PKCBUFFEREDREADER_MEMBERS
// Opt-in (the constructor 0x00C4B300 and the destructor 0x00C4B270): the whole class, 0x70 bytes, class table 0x012B8458. The constructor proves which
// block is which: +0x04 gets one byte per buffer, all 0xFF, +0x1C the memory, block size times number of buffers. Descriptive names.
#include "libpk/PKCStaticQueue.h"
#include "libpk/PKCBufferedReaderParams.h"
class PKCReadSource {                                    // where the data comes from
public:
 virtual bool GetSize(unsigned long* size) = 0;          // slot 0
};
class PKCBufferedReader {
public:
 PKCBufferedReader(void* source,const PKCBufferedReaderParams& params);   // 0x00C4B300
 ~PKCBufferedReader();                                   // 0x00C4B270
 virtual void OnReadComplete(bool success,unsigned char* pRequestId);     // slot 0: 0x00C4AB90
 void ReturnAllBuffers();                                // 0x00C4B010
 #ifdef FABLE_RETAIL_PKCBUFFEREDREADER_STREAM
 // Opt-in (rows 0x00C8BB20 and 0x00C4AFD0): the reader as vorbisfile.c uses it. Descriptive names (libpk has no PDB), the spellings of the landed rows. Declarations only.
 unsigned long Tell();                                   // 0x00C4AA20
 bool Seek(long offset, ESeekOrigin origin);             // 0x00C4AFD0: works out the absolute offset, then calls Seek(unsigned long) 0x00C4AA40
 bool Seek(unsigned long offset);                        // 0x00C4AA40
 #endif
 unsigned char* m_pBufferStates;                         // +0x04 one byte per buffer: 0xFF free or read, 0xFE claimed, else the first buffer of its read
 unsigned long m_blockSize;                              // +0x08
 unsigned long m_lookAhead;                              // +0x0C blocks
 unsigned long m_lookBehind;                             // +0x10 blocks
 unsigned long m_bufferCount;                            // +0x14
 PKCReadSource* m_pSource;                               // +0x18
 unsigned char* m_pBufferMemory;                         // +0x1C
 unsigned long m_size;                                   // +0x20 of the source, in bytes
 unsigned long m_firstBlock;                             // +0x24 of the window
 unsigned long m_firstBuffer;                            // +0x28 the buffer of that block
 unsigned long m_blockCount;                             // +0x2C in the window
 unsigned long m_position;                               // +0x30 in the window, in bytes
 PKCStaticQueue<unsigned long> m_requests;               // +0x34 the ids of the finished reads
#ifdef FABLE_RETAIL_PKCMAILBOX_TEMPLATE
 PKCMailbox<unsigned long> m_mailbox;                    // +0x48
#else
 PKCMailbox m_mailbox;                                   // +0x48
#endif
 long m_outstanding;                                     // +0x68 reads that are under way
 long m_completedReadOffset;                             // +0x6C
};
#else
class PKCBufferedReader {
public:
#if defined(FABLE_RETAIL_CSEGMENTFILE_PASS23) || defined(FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23)
 PKCBufferedReader(void* source,const PKCBufferedReaderParams& params);
#endif
#ifdef FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
 // Native C4B270 is the real destructor called by the Ogg member owner.
 ~PKCBufferedReader();
#endif
#ifdef FABLE_RETAIL_PKCBUFFEREDREADER_WAIT_PASS23
 unsigned char _unknown00[4];unsigned char* m_slotOwners;unsigned char _unknown08[0x0c];unsigned long m_slotCount;unsigned char _unknown18[0x30];
#elif defined(FABLE_RETAIL_LIBPK_WORD_MEMBERS)
 // Opt-in: 0x00C16F00 has a local reader and no security cookie under /GS. That shows only that no byte array stands here; the unnamed members are unknown.
 unsigned long _unknown00;unsigned char* m_slotOwners;unsigned long _unknown08[3];unsigned long m_slotCount;unsigned long _unknown18[12];
#else
 unsigned char _unknown00[0x48];
#endif
#ifdef FABLE_RETAIL_PKCMAILBOX_TEMPLATE
 PKCMailbox<unsigned long> m_mailbox;   // beside the class template (row 0x00C47F10); the same 0x20 bytes
#else
 PKCMailbox m_mailbox;
#endif
 long m_outstanding;
#if defined(FABLE_RETAIL_CSEGMENTFILE_PASS23) || defined(FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23)
 // Native C4B300 initializes the final word+6c; range-wrapper fields start+70.
 long m_completedReadOffset;
#endif
#ifdef FABLE_RETAIL_PKCBUFFEREDREADER_WAIT_PASS23
 bool WaitForSlot(unsigned long slot);
#endif
 void ReturnBuffer(bool* more);
 #ifdef FABLE_RETAIL_PKCBUFFEREDREADER_GETSIZE_SEEK
 // NF56 opt-in (row 0x00C3AA50 CBufferedRangeReader::SetRange): the size getter (returns +0x20) and the absolute seek, out of line at
 // 0x00C4AA30 / 0x00C4AA40. No libpk PDB or SDK symbol exists: descriptive names, the spellings the landed binders already use
 // (?GetSize@PKCBufferedReader@@QAEKXZ from 0x00C89C10, ?Seek@PKCBufferedReader@@QAE_NK@Z from 0x00C4AFD0). Declarations only.
 unsigned long GetSize();
 bool Seek(unsigned long offset);
 #endif
 #ifdef FABLE_RETAIL_PKCBUFFEREDREADER_STREAM
 // Opt-in (rows 0x00C8BB20 and 0x00C4AFD0): the reader as vorbisfile.c uses it. Descriptive names (libpk has no PDB), the spellings of the landed rows. Declarations only.
 unsigned long Tell();                                   // 0x00C4AA20
 bool Seek(long offset, ESeekOrigin origin);             // 0x00C4AFD0: works out the absolute offset, then calls Seek(unsigned long) 0x00C4AA40
 #endif
 #ifdef FABLE_RETAIL_PKCBUFFEREDREADER_RETURNALLBUFFERS
 // Opt-in (NF42 round 5, row 0x00C4B010): ReturnBuffer(0) until m_outstanding (+0x68) is zero. No libpk PDB or SDK symbol exists:
 // descriptive name, the landed row's method name (was on the address-named class CBufferOwner_00c4b010). Declaration only.
 void ReturnAllBuffers();
 #endif
 #ifdef FABLE_RETAIL_PKCBUFFEREDREADER_READBLOCK
 // Opt-in (row 0x00C3A9E0): the landed row 0x00C4B890. Descriptive name (libpk has no PDB). Declaration only.
 bool ReadBlock(void* buffer, unsigned long size);
 #endif
 void Refill();
 bool PollReadCompletion();
};
#endif
#endif
#endif
