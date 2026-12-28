// PKCBufferedReaderParams.h: the three words that a PKCBufferedReader is built with. Moved out of libpk/PKCBufferedReader.h, unchanged, so that a unit with the
// template form of libpk/PKCMailbox.h can use it: PKCBufferedReader.h needs the untyped mailbox, and the two cannot meet in one unit.
#ifndef FABLE_LIBPK_PKCBUFFEREDREADERPARAMS_H
#define FABLE_LIBPK_PKCBUFFEREDREADERPARAMS_H
// Native C3AB00 parameter-value constructor and C4B300 config reads.
struct PKCBufferedReaderParams {
 unsigned long Granularity,ExtraBuffers,BaseBuffers;
 PKCBufferedReaderParams(unsigned long g,unsigned long e,unsigned long b):Granularity(g),ExtraBuffers(e),BaseBuffers(b){}
#ifdef FABLE_RETAIL_PKCBUFFEREDREADERPARAMS_DEFAULT_CTOR
 // Opt-in (row 0x00C48D90 SOpenArgs::SOpenArgs): three zero words, expanded there.
 PKCBufferedReaderParams():Granularity(0),ExtraBuffers(0),BaseBuffers(0){}
#endif
};
#endif
