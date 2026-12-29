// Behaviour test for 0x009F4D40 CInputManager::IsEventInQueue(const CInputEvent&) const, linked with the row's object (the test only declares the function): a
// stored event matches with the same type and device number; a keyboard event (device type 2) also needs the same key, or the same character for the
// types 15 and 16; an event of any device type but 1, 2 and 3 never matches. Only the counted events are looked at.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
enum EInputEventType { kType0 }; enum EInputDeviceType { kDevice0 }; enum EInputKey { kKey0 };
class CInputEvent { public:                                // 0x34 bytes; the test's own order of the members, only the accessors read them
    long Type, Device, Number, Key, Char, Rest[8];
    EInputEventType GetType() const; EInputDeviceType GetDeviceType() const; long GetDeviceNumber() const; EInputKey GetKey() const; unsigned short GetChar() const;
};
EInputEventType CInputEvent::GetType() const { return (EInputEventType)Type; }
EInputDeviceType CInputEvent::GetDeviceType() const { return (EInputDeviceType)Device; }
long CInputEvent::GetDeviceNumber() const { return Number; }
EInputKey CInputEvent::GetKey() const { return (EInputKey)Key; }
unsigned short CInputEvent::GetChar() const { return (unsigned short)Char; }
class CInputManager { public:
    long Pad[4]; CInputEvent* First; CInputEvent* Last; CInputEvent* End; long Count;                  // EventStore +0x10, NoStoredEvents +0x1c
    static bool Run(const CInputManager& m, const CInputEvent& e) { return m.IsEventInQueue(e); }
protected:
    bool IsEventInQueue(const CInputEvent& event) const;
};
static CInputEvent Ev(long device, long type, long number, long key, long ch) { CInputEvent e; memset(&e, 0x5A, sizeof(e)); e.Device = device; e.Type = type; e.Number = number; e.Key = key; e.Char = ch; return e; }
int main()
{
    static CInputEvent store[8]; CInputManager m; memset(&m, 0x5A, sizeof(m)); CHECK(sizeof(CInputEvent) == 0x34);
    store[0] = Ev(1, 19, 2, 5, 5); store[1] = Ev(2, 15, 1, 0x41, 'a'); store[2] = Ev(2, 7, 1, 0x41, 'x'); store[3] = Ev(3, 34, 0, 1, 1); store[4] = Ev(4, 34, 9, 0, 0); store[5] = Ev(2, 16, 1, 0x43, 'c'); store[6] = Ev(2, 7, 1, 0x44, 'x');
    m.First = store; m.Last = m.End = store + 7; m.Count = 7; CInputManager before = m;
    CHECK(CInputManager::Run(m, Ev(1, 19, 2, 6, 6)) && !CInputManager::Run(m, Ev(1, 19, 3, 5, 5)) && !CInputManager::Run(m, Ev(1, 20, 2, 5, 5)));           // type and device number
    CHECK(CInputManager::Run(m, Ev(2, 15, 1, 0x99, 'a')) && !CInputManager::Run(m, Ev(2, 15, 1, 0x41, 'b')) && CInputManager::Run(m, Ev(2, 15, 1, 0, 0x10000 + 'a')));   // a character, 16 bits
    CHECK(CInputManager::Run(m, Ev(2, 16, 1, 0x99, 'c')) && !CInputManager::Run(m, Ev(2, 16, 1, 0x43, 'a')));
    CHECK(CInputManager::Run(m, Ev(2, 7, 1, 0x41, 'q')) && !CInputManager::Run(m, Ev(2, 7, 1, 0x42, 'x')) && CInputManager::Run(m, Ev(2, 7, 1, 0x44, 'q')));   // a key; the second one with this type matches too
    CHECK(CInputManager::Run(m, Ev(3, 34, 0, 7, 7)) && !CInputManager::Run(m, Ev(4, 34, 9, 0, 0)) && !CInputManager::Run(m, Ev(0, 19, 2, 5, 5)));
    CHECK(CInputManager::Run(m, Ev(1, 7, 1, 0, 0)));                                                    // the device type asked for counts, not the stored one
    m.Count = 3; CHECK(!CInputManager::Run(m, Ev(3, 34, 0, 1, 1)) && CInputManager::Run(m, Ev(2, 7, 1, 0x41, 0)));
    m.Count = 0; CHECK(!CInputManager::Run(m, Ev(1, 19, 2, 5, 5))); m.Count = 7; CHECK(memcmp(&m, &before, sizeof(m)) == 0);
    printf("009f4d40_TEST PASS\n");
    return 0;
}
