#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_DEQUE_PASS22_POP
#define FABLE_RETAIL_GUILDSEAL_DEQUE_POP_PASS30
#include "fable_string.h"
#include "stlport/fable_deque.h"


#include <new>
#include <stdio.h>
#include <stdlib.h>

typedef std::pair<CCharString, long> Message;
typedef std::deque<Message> MessageDeque;
namespace std {
template<> void deque<Message>::pop_front();  // resolved by the production object
}

static CCharString* destroyed;
static unsigned long destructors, transitions;
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() { destroyed = this; ++destructors; }

namespace std {
// The terminal transition is an independently linked collaborator in the retail body.
template<> void deque<Message>::_M_pop_front_aux()
{
    ++transitions;
    _M_start._M_cur->~Message();
}
}
class MessageFixture : public MessageDeque {
public:
    Message* Prepare(unsigned int slot) {
        _M_start._M_cur = _M_start._M_first + slot;
        _M_finish = _M_start;
        return new (_M_start._M_cur) Message();
    }
    Message* Current() const { return _M_start._M_cur; }
    void Empty() { _M_finish = _M_start; }
};

int main()
{
    unsigned int cases = 0;
    for (unsigned int round = 0; round < 64; ++round) {
        for (unsigned int slot = 0; slot < 16; ++slot) {
            MessageFixture queue;
            Message* front = queue.Prepare(slot);
            const unsigned long previous_calls = transitions;
            destroyed = 0;
            queue.pop_front();
            if (destroyed != &front->first || destructors != cases+1 ||
                transitions != previous_calls + (slot == 15) ||
                queue.Current() != (slot == 15 ? front : front+1))
                return 1;
            queue.Empty();
            ++cases;
        }
    }
    printf("00655fe9_TEST PASS (%u cases)\n", cases);
    return 0;
}
