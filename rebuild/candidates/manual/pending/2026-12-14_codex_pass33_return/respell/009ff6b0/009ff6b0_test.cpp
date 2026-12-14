#define FRAME_FORCE
#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cassert>

struct _RTL_CRITICAL_SECTION { unsigned words[6]; };
struct Bank {
    unsigned prefix[83];
    _RTL_CRITICAL_SECTION lock;
    unsigned rest[12];
    unsigned frame;
};
static Bank bank;
static unsigned checked, waited, begun, uploaded, level;
static bool succeeded;
#ifdef FABLE_TEST_RESOURCE_GROUP
class CCriticalSectionLock {
    _RTL_CRITICAL_SECTION& lock;
    bool locked;
public:
    CCriticalSectionLock(_RTL_CRITICAL_SECTION& s, bool tryOnly):lock(s),locked(true) {
        assert(!tryOnly && &s==&bank.lock);
        ++checked;
    }
    ~CCriticalSectionLock() { assert(locked); }
};
#endif
class CBankFileAsyncData {
public:
    unsigned prefix[10];
    Bank* bank;
    unsigned data[6];
    bool finished, other, restart;
#ifdef FABLE_TEST_RESOURCE_GROUP
    bool IsFinished() const;
#else
    bool IsFinished() const { ++checked; return finished; }
#endif
    bool WaitUntilFinished() { assert(!finished); ++waited; finished=true; return false; }
};
class CResourceList;
class CResource {
public:
    unsigned prefix[2];
    CResourceList* list;
    CResource *prev, *next;
    unsigned size, used;
    void RemoveFromResourceList();
    void SetAsUnloadable();
#ifndef FABLE_TEST_RESOURCE_GROUP
    void exercise() { ListRemove(); ListInsert(prev,next); }
private:
    void ListRemove() {
        prev->next=next;
        next->prev=prev;
    }
    void ListInsert(CResource* p, CResource* n) {
        prev=p; next=n; p->next=n->prev=this;
    }
#endif
};
class CResourceList {
public:
    unsigned prefix;
    CResource head;
    unsigned count, bytes, capacity, frame, debug, delay, unloaded;
    void reset(CResource& item, CResource& other, bool connected) {
        frame=41; delay=5;
        head.prev=head.next=&other;
        other.next=other.prev=&head;
        other.list=this;
        count=1; bytes=7;
        item.size=25;
        item.prev=item.next=0;
        item.list=0;
        if (connected) {
            item.prev=&head;
            item.next=&other;
            item.list=this;
            head.next=other.prev=&item;
            ++count; bytes+=25;
        }
    }
    void verify(CResource& item, CResource& other, bool connected, bool moved) {
        assert(bytes==(connected?32:7) && count==(connected?2:1));
        assert(item.list==(connected?this:0));
        assert(head.next==(connected && !moved ? &item : &other));
        assert(head.prev==(connected && moved ? &item : &other));
        assert(head.next->prev==&head && head.prev->next==&head);
        if (connected) assert(item.prev->next==&item && item.next->prev==&item);
        else assert(!item.next && !item.prev);
    }
};
#ifndef FABLE_TEST_RESOURCE_GROUP
inline void CResource::RemoveFromResourceList() {
    if (list) {
        --list->count; list->bytes-=size;
        ListRemove();
        prev=next=0;
        list=0;
    }
}
inline void CResource::SetAsUnloadable() { if (list) used=list->frame-list->delay; }
#endif
class CVolumeTexture {};
struct Count { long refs; void (__fastcall *release)(void*); void* value; };
struct Managed : CResource { unsigned info[3]; CVolumeTexture* texture; Count* count; };
struct Graphic { unsigned header[8]; Bank* bank; };
static CResourceList frameList, textureList;
static CResource framePeer, texturePeer;
static bool reconnect;
class CGraphicInfoFrame {
public:
    class CFrameData : public CResource {
    public:
        unsigned frame, managed;
        Managed* volume;
        unsigned loading[2];
        CBankFileAsyncData* read;
        unsigned count;
        signed char current, pending, touched;
        unsigned stamp;
        CGraphicInfoFrame* owner;
        bool UploadFrame(bool force) {
            assert(force && read && read->finished && !list && !prev && !next);
            ++uploaded;
            frameList.reset(*this,framePeer,reconnect);
            return succeeded;
        }
    };
    unsigned prefix[2];
    CFrameData* data;
    Graphic* graphic;
    void BeginLoading(unsigned long request, unsigned long flags) const {
        assert(request==level && !flags);
        ++begun;
    }
    bool GetVolumeTexture(CVolumeTexture** out,unsigned long request) const;
    bool force(unsigned long flags) const { return InternalGetFrameForcedLoading(flags); }
private:
    bool InternalGetFrameForcedLoading(unsigned long flags) const;
};

int main() {
    CGraphicInfoFrame frame;
    CGraphicInfoFrame::CFrameData data;
    CBankFileAsyncData read;
    Graphic graphic;
#ifndef FRAME_FORCE
    Managed vol;
    CVolumeTexture texture, sentinel;
    Count count={3,0,&texture};
#endif
    read.bank=&bank;
    graphic.bank=&bank;
    frame.graphic=&graphic;
    assert(sizeof(data)==0x44 && sizeof(frame)==16 && sizeof(frameList)==0x3c);
    assert((char*)&bank.frame-(char*)&bank==0x194 && (char*)&read.finished-(char*)&read==0x44);
    read.finished=false;
    data.read=&read;
    assert(!read.WaitUntilFinished() && read.IsFinished());
    frameList.reset(data,framePeer,false);
    reconnect=false;
    data.UploadFrame(true);
#ifdef FABLE_TEST_RESOURCE_GROUP
    { CCriticalSectionLock test(bank.lock,false); }
#else
    frameList.reset(data,framePeer,true);
    data.exercise(); data.SetAsUnloadable(); data.RemoveFromResourceList();
#endif
    frame.BeginLoading(0,0);
    for (unsigned i=0;i<16384;++i) {
        checked=begun=uploaded=waited=0;
        frame.data=&data;
        read.finished=(i&1)!=0;
        read.restart=true;
        data.read=(i&2)?&read:0;
        succeeded=(i&4)!=0;
        reconnect=(i&8)!=0;
        bool connected=(i&16)!=0;
        frameList.reset(data,framePeer,connected);
        data.used=31;
#ifdef FRAME_FORCE
        unsigned flags=(i&32)?(i<<4)|8:i<<4;
        bool result=frame.force(flags);
        bool loading=data.read!=0;
        assert(result==(loading && succeeded));
        assert(data.used==((result && reconnect && (flags&8))?36:31));
        frameList.verify(data,framePeer,loading?reconnect:connected,false);
#else
        if (i%23==0) frame.data=0;
        data.volume=(i&32)?&vol:0;
        vol.texture=(i&64)?&texture:0;
        vol.count=(i&128)?&count:0;
        vol.used=(i&256)?41:30;
        textureList.reset(vol,texturePeer,!!(i&512));
        data.current=(i&1024)?-1:2;
        data.touched=(i&2048)?-1:4;
        data.stamp=(i&4096)?42:40;
        bank.frame=42;
        level=(i&8192)?i%7:6;
        bool loading=frame.data && data.read;
        bool hasVolume=frame.data && data.volume;
        bool refresh=hasVolume && (data.stamp!=42 || level<=static_cast<unsigned>(data.touched));
        bool listed=loading?reconnect:connected;
        bool frameMoved=listed && refresh && level<=static_cast<unsigned>(data.current);
        bool textureMoved=refresh && vol.list && vol.used!=41;
        unsigned texStamp=textureMoved?41:vol.used;
        unsigned frameStamp=refresh?42:data.stamp;
        signed char finest=refresh && level<static_cast<unsigned>(data.touched)?static_cast<signed char>(level):data.touched;
        CVolumeTexture* out=&sentinel;
        bool result=frame.GetVolumeTexture(&out,level);
        assert(begun==1 && result==(hasVolume && vol.texture));
        assert(out==(result?&texture:&sentinel) && count.refs==3);
        assert(data.used==(frameMoved?41:31) && vol.used==texStamp);
        assert(data.touched==finest && data.stamp==frameStamp);
        textureList.verify(vol,texturePeer,!!(i&512),textureMoved);
        frameList.verify(data,framePeer,listed,frameMoved);
#endif
        assert(checked==unsigned(loading) && uploaded==checked && waited==unsigned(loading && !(i&1)));
#ifdef FABLE_TEST_RESOURCE_GROUP
        assert(read.restart==!(loading && (i&1)));
#endif
    }
#ifdef FRAME_FORCE
    puts("009ff6b0_TEST PASS 16384 loading, upload and unload cases");
#else
    puts("009ff710_TEST PASS 16384 texture, LRU and lifetime cases");
#endif
}
