// 0098e7d0 CThreadedFileManager::CloseAllStreamsForFile
// Flags:
// Leaf: ?CloseAllStreamsForFile@CThreadedFileManager@@QAEXPAVCThreadedFile@@@Z
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#include "engine/CThreadedFileManager.h"
#include "engine/CThreadedFileCallback.h"
#include "engine/CArray.h"

void CThreadedFileManager::CloseAllStreamsForFile(CThreadedFile* pfile)
{
    EnterCriticalSection(&CriticalSection);
    ++BlockPendingObjectProcessingRefCount;
    CArray<unsigned long> uids_in_file;
    {
        std::map<unsigned long, CFileObject*>::iterator it = Objects.begin();
        while (it != Objects.end()) {
            if (it->second->PFile == pfile)
                uids_in_file.push_back(it->first);
            ++it;
        }
    }
    // Inferred: both counted traversals written as while loops reproduce the three native lookup sites.
    long n = 0;
    while (n < uids_in_file.size()) {
        std::map<unsigned long, CFileObject*>::iterator itr = Objects.find(uids_in_file[n]);
        while (itr != Objects.end() && (itr->second->LoadingStatus == FILE_LOADING_STATUS_PENDING_LOCKED ||
            itr->second->LoadingStatus == FILE_LOADING_STATUS_READING ||
            itr->second->LoadingStatus == FILE_LOADING_STATUS_READ_COMPLETED)) {
            LeaveCriticalSection(&CriticalSection);
            SetEvent(Event);
            SleepEx(0, TRUE);
            EnterCriticalSection(&CriticalSection);
            itr = Objects.find(uids_in_file[n]);
        }
        if (itr != Objects.end()) {
            CFileObject& obj = *itr->second;
            if (obj.LoadingStatus == FILE_LOADING_STATUS_PENDING) {
                RemoveObjectFromPendingMap(&obj);
                if (obj.Desc.PCallback) {
                    LeaveCriticalSection(&CriticalSection);
                    obj.Desc.PCallback->OnFileReadCompletion(false);
                    EnterCriticalSection(&CriticalSection);
                    itr = Objects.find(uids_in_file[n]);
                }
            }
            if (itr != Objects.end()) {
                delete itr->second;
                Objects.erase(itr);
            }
        }
        ++n;
    }
    --BlockPendingObjectProcessingRefCount;
    LeaveCriticalSection(&CriticalSection);
}

#include <stdlib.h>
#include <stdio.h>

// The fixture uses real Win32 critical sections, events and alertable waits.
// The tree adapters implement only fixture setup and the erase operations exercised below.
extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION*);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION*);
__declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, const char*);
__declspec(dllimport) int __stdcall CloseHandle(void*);
__declspec(dllimport) void* __stdcall GetCurrentThread();
__declspec(dllimport) unsigned long __stdcall QueueUserAPC(void (__stdcall*)(unsigned long),void*,unsigned long);
__declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int,unsigned long);
__declspec(dllimport) unsigned int __stdcall GlobalFlags(void*);
}
static void check(bool condition) { if(!condition) abort(); }

namespace std {
template<class K,class V,class KeyOfValue,class Compare,class A>
pair<typename _Rb_tree<K,V,KeyOfValue,Compare,A>::iterator,bool>
_Rb_tree<K,V,KeyOfValue,Compare,A>::insert_unique(const V& item)
{
    _Link_type head=this->_M_header._M_data;
    _Link_type parent=head;
    _Link_type current=_M_root();
    bool left=true;
    while(current) {
        parent=current;
        if(_M_key_compare(KeyOfValue()(item),_S_key(current))) left=true;
        else if(_M_key_compare(_S_key(current),KeyOfValue()(item))) left=false;
        else return pair<iterator,bool>(iterator(current),false);
        current=left?_S_left(current):_S_right(current);
    }
    _Link_type node=this->_M_header.allocate(1);
    new (&node->_M_value_field) V(item);
    node->_M_left=0;
    node->_M_right=0;
    node->_M_parent=parent;
    node->_M_color=true;
    if(parent==head) head->_M_parent=head->_M_left=head->_M_right=node;
    else if(left) { parent->_M_left=node; if(head->_M_left==parent) head->_M_left=node; }
    else { parent->_M_right=node; if(head->_M_right==parent) head->_M_right=node; }
    ++_M_node_count;
    return pair<iterator,bool>(iterator(node),true);
}

template<class K,class V,class KeyOfValue,class Compare,class A>
typename _Rb_tree<K,V,KeyOfValue,Compare,A>::_Link_type _Rb_tree<K,V,KeyOfValue,Compare,A>::_M_lower_bound(const K& key) const
{
    _Link_type best=this->_M_header._M_data;
    for(_Link_type node=_M_root(); node;) {
        if(!_M_key_compare(_S_key(node),key)) {best=node;node=_S_left(node);}
        else node=_S_right(node);
    }
    return best;
}

template<class K,class V,class KeyOfValue,class Compare,class A>
typename _Rb_tree<K,V,KeyOfValue,Compare,A>::_Link_type _Rb_tree<K,V,KeyOfValue,Compare,A>::_M_upper_bound(const K& key) const
{
    _Link_type best=this->_M_header._M_data;
    for(_Link_type node=_M_root(); node;) {
        if(_M_key_compare(key,_S_key(node))) {best=node;node=_S_left(node);}
        else node=_S_right(node);
    }
    return best;
}

template<class K,class V,class KeyOfValue,class Compare,class A>
void _Rb_tree<K,V,KeyOfValue,Compare,A>::erase(iterator first,iterator last)
{
    while(first!=last) erase(first++);
}

template<class Dummy>
_Rb_tree_node_base* __cdecl _Rb_global<Dummy>::_Rebalance_for_erase(
    _Rb_tree_node_base* node,_Rb_tree_node_base*& root,_Rb_tree_node_base*& first,_Rb_tree_node_base*& last)
{
    // Fixture trees use ordinary ordered links. The owner supplies the balancing policy in the game.
    _Rb_tree_node_base* head=root->_M_parent;
    _Rb_tree_node_base* parent=node->_M_parent;
    _Rb_tree_node_base* child=node->_M_left?node->_M_left:node->_M_right;
    if(node->_M_left && node->_M_right) {
        child=node->_M_right;
        while(child->_M_left) child=child->_M_left;
        if(child->_M_parent!=node) {
            child->_M_parent->_M_left=child->_M_right;
            if(child->_M_right) child->_M_right->_M_parent=child->_M_parent;
            child->_M_right=node->_M_right;
            child->_M_right->_M_parent=child;
        }
        child->_M_left=node->_M_left;
        child->_M_left->_M_parent=child;
    }
    if(child) child->_M_parent=parent;
    if(root==node) root=child;
    else if(parent->_M_left==node) parent->_M_left=child;
    else {check(parent->_M_right==node);parent->_M_right=child;}
    first=last=head;
    if(root) {
        first=last=root;
        while(first->_M_left) first=first->_M_left;
        while(last->_M_right) last=last->_M_right;
    }
    return node;
}
}

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CWideString::CWideString() {}
CWideString::~CWideString() {}
bool CThreadedFileCallback::OnFileReadBegin(void**,EThreadedFilePriority) {return true;}
void CThreadedFileCallback::OnFileReadCompletion(bool) {abort();}

static int next_file;
CThreadedFile::CThreadedFile() : DeviceID(static_cast<EThreadedFileDeviceID>(next_file++%2)),
    FileHandle(0), Length(0), PhysicalSortKey(next_file), OpenedForWrite(false), OpenFlag(true) {}

enum Scenario { Empty, OtherFile, Finished, Pending, PendingCursor, NoCursor, WithMemory,
    Callback, ReentrantCallback, WaitPendingLocked, WaitReading, WaitCompleted, DisappearsDuringWait, Mixed };
static Scenario scenario;
static CThreadedFile* wanted_file;
static CThreadedFile* other_file;
static CThreadedFileManager* current_manager;
static CRITICAL_SECTION* current_lock;
static long* block_count;
static int callbacks, waits, cases;
static void* last_allocation;
static void* state_slot;
static void (*mark_finished)(void*);
static CThreadedFileCallback** callback_slot;
template<class Status> static void finish_read(void* slot) { *static_cast<Status*>(slot)=static_cast<Status>(4); }
static void __stdcall on_wait(unsigned long) {
    check(current_lock->RecursionCount==0 && *block_count==1);
    ++waits; mark_finished(state_slot);
    if(scenario==DisappearsDuringWait) current_manager->CloseAllStreamsForFile(wanted_file);
}
class TestCallback : public CThreadedFileCallback {
public:
    void OnFileReadCompletion(bool success) {
        check(!success && current_lock->RecursionCount==0 && *block_count==1);
        ++callbacks;
        if(scenario==ReentrantCallback) {
            *callback_slot=0;
            mark_finished(state_slot);
            current_manager->CloseAllStreamsForFile(wanted_file);
        }
    }
};
static TestCallback* cb;

CThreadedFileManager::CThreadedFileManager() : CurrentlyReadingObject(0), Initialised(true),
    ExitThread(false),ThreadFinished(false), NextObjectUID(1), BlockPendingObjectProcessingRefCount(0)
{
    InitializeCriticalSection(&CriticalSection);
    Event=CreateEventA(0,1,0,0); check(Event!=0);
    current_manager=this; current_lock=&CriticalSection; block_count=&BlockPendingObjectProcessingRefCount;
    callbacks=waits=0; last_allocation=0; state_slot=0; callback_slot=0;
    for(int d=0;d<THREADED_FILE_DEVICE_COUNT;++d)
        for(int q=0;q<THREADED_FILE_PRIORITY_COUNT;++q)
            DeviceQueue[d][q].CurrentPosition=DeviceQueue[d][q].Objects.end();
    int count=(scenario==Empty?0:scenario==Mixed?4:scenario==PendingCursor?3:1);
    for(int n=0;n<count;++n) {
        CFileObject* obj=new CFileObject;
        obj->Desc.Priority=THREADED_FILE_PRIORITY_NORMAL;
        obj->Desc.FilePos=n;
        obj->PFile=(scenario==OtherFile || (scenario==Mixed && n==2))?other_file:wanted_file;
        obj->PManager=this;
        const unsigned long mixed_ids[]={30,10,40,20};
        obj->UID=scenario==Mixed?mixed_ids[n]:NextObjectUID++;
        obj->Overlapped=0;
        obj->LoadingStatus=FILE_LOADING_STATUS_PENDING;
        if(scenario==Finished || scenario==Mixed || scenario==OtherFile || scenario==WithMemory)
            obj->LoadingStatus=FILE_LOADING_STATUS_FINISHED;
        if(scenario==WaitPendingLocked) obj->LoadingStatus=FILE_LOADING_STATUS_PENDING_LOCKED;
        if(scenario==WaitReading || scenario==DisappearsDuringWait) obj->LoadingStatus=FILE_LOADING_STATUS_READING;
        if(scenario==WaitCompleted) obj->LoadingStatus=FILE_LOADING_STATUS_READ_COMPLETED;
        if(scenario==Callback || scenario==ReentrantCallback) obj->Desc.PCallback=cb;
        if(scenario==WithMemory) {
            last_allocation=GlobalAlloc(2,32); check(last_allocation!=0);
            obj->Overlapped=static_cast<_OVERLAPPED*>(last_allocation);
        }
        if(obj->LoadingStatus==FILE_LOADING_STATUS_PENDING) {
            CPendingObjectSortKey key;key.Object=obj;
            CPendingObjectMap& queue=DeviceQueue[obj->PFile->PeekDeviceID()][obj->Desc.Priority];
            queue.Objects.insert(std::map<CPendingObjectSortKey,CFileObject*>::value_type(key,obj));
            if(scenario==PendingCursor && n==1) queue.CurrentPosition=queue.Objects.find(key);
            else if(scenario!=NoCursor && scenario!=PendingCursor) queue.CurrentPosition=queue.Objects.begin();
        }
        Objects.insert(std::map<unsigned long,CFileObject*>::value_type(obj->UID,obj));
        state_slot=&obj->LoadingStatus;mark_finished=&finish_read<EFileLoadingStatus>;callback_slot=&obj->Desc.PCallback;
    }
    if(scenario==WaitPendingLocked || scenario==WaitReading || scenario==WaitCompleted || scenario==DisappearsDuringWait)
        check(QueueUserAPC(on_wait,GetCurrentThread(),0)!=0);
}

CThreadedFileManager::~CThreadedFileManager()
{
    check(BlockPendingObjectProcessingRefCount==0 && CriticalSection.RecursionCount==0);
    check(Objects.size()==((scenario==OtherFile || scenario==Mixed)?1u:0u));
    check(callbacks==((scenario==Callback || scenario==ReentrantCallback)?1:0));
    const bool waited=scenario==WaitPendingLocked || scenario==WaitReading || scenario==WaitCompleted || scenario==DisappearsDuringWait;
    check(waits==(waited?1:0));
    check(WaitForSingleObjectEx(Event,0,0)==(waited?0u:258u));
    if(last_allocation) check(GlobalFlags(last_allocation)==0x8000);
    {
        for(int d=0;d<THREADED_FILE_DEVICE_COUNT;++d)
            for(int q=0;q<THREADED_FILE_PRIORITY_COUNT;++q) {
                const CPendingObjectMap& queue=DeviceQueue[d][q];
                check(queue.Objects.size()==0);
                check(queue.CurrentPosition==queue.Objects.end());
            }
    }
    for(std::map<unsigned long,CFileObject*>::iterator i=Objects.begin();i!=Objects.end();++i) {
        check(i->second->PFile==other_file);
        delete i->second;
    }
    check(CloseHandle(Event)!=0); DeleteCriticalSection(&CriticalSection);
    ++cases;
}

int main() {
    TestCallback callback;
    cb=&callback;
    CThreadedFile file,other;
    for(int device=0;device<2;++device) {
    wanted_file=device?&other:&file;other_file=device?&file:&other;
    for(int i=Empty;i<=Mixed;++i) {
        scenario=static_cast<Scenario>(i);
        CThreadedFileManager manager;
        manager.CloseAllStreamsForFile(wanted_file);
    }
    }
    check(cases==28);
    puts("0098e7d0_TEST PASS");
    return 0;
}