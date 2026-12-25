#ifndef FABLE_LIBPK_PKCONESHOTQUEUE_H
#define FABLE_LIBPK_PKCONESHOTQUEUE_H
// libpk\\PKCOneShotQueue.h: the queue of one message (the file name in Take's assert text gives the class name). The five messages of CInstance's
// channels (0x00C39130) are descriptive names (libpk has no PDB or RTTI).
#include <string.h>
class CInstanceFinalMessage { public: unsigned int Words[1]; CInstanceFinalMessage() { Words[0] = 0; } };
class CInstanceFormatMessage { public: unsigned int Words[3]; CInstanceFormatMessage() { memset(Words, 0, sizeof(Words)); } };
class CInstanceFrameMessage { public: unsigned int Words[3]; CInstanceFrameMessage() { memset(Words, 0, sizeof(Words)); } };
struct SInstanceStartMessage { unsigned int Words[4]; SInstanceStartMessage() { memset(Words, 0, sizeof(Words)); } };
class CInstanceStopMessage { public: unsigned int Words[1]; CInstanceStopMessage() { Words[0] = 0; } };
template <class T> class PKCOneShotQueue {
public:
    PKCOneShotQueue();
    virtual T Take();                                  // slot 0
    virtual void Put(const T& value);                  // slot 1
    virtual int HasValue();                            // slot 2
    virtual int Count();                               // slot 3
    T   Value;                                         // +0x04
    int Filled;
};
#ifdef FABLE_RETAIL_PKCONESHOTQUEUE_CTOR
template <class T> PKCOneShotQueue<T>::PKCOneShotQueue() : Filled(0) { }
#endif
#ifdef FABLE_RETAIL_PKCONESHOTQUEUE_COUNT
template <class T> int PKCOneShotQueue<T>::HasValue() { return Filled != 0; }
template <class T> int PKCOneShotQueue<T>::Count() { return Filled; }
#endif
#endif
