// Behaviour test for 0x0098EFF0 CThreadedFileManager::SetObjectPriority (wfm4 TFM port onto engine/CThreadedFileManager.h).
// SetObjectPriority is NOT defined here: the grader links the row object, so the graded body runs (with its own pick-any copy of
// the Objects map's find). The test supplies what the row object leaves undefined: the pending map's operator[] (0x00991350, STLport
// lower_bound + insert form over the fixture tree) and an instrumented RemoveObjectFromPendingMap (0x0098E770; checks it runs under
// the lock before the priority changes, then takes the object off its queue). CloseAllStreamsForFile is a test-only hook here (a
// public member, so it can read the private queues); the real one is not linked.
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_CTHREADEDFILEMANAGER_SETOBJECTPRIORITY
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED   // _TREE_BOUNDS_OUTOFLINE leaves the erase bodies out: no copy of erase(first, last)
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#include "engine/CThreadedFileManager.h"
#include <stdlib.h>
#include <stdio.h>

// Real KERNEL32 critical sections; instrumented stand-ins only for the out-of-line callees the row object leaves undefined.
extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION*);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION*);
__declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int,unsigned long);
__declspec(dllimport) unsigned int __stdcall GlobalFlags(void*);
}
static int failures;
static void check(bool condition, const char* what) { if(!condition) { printf("FAIL %s\n", what); ++failures; } }

namespace std {
template<class K,class V,class KeyOfValue,class Compare,class A>
pair<typename _Rb_tree<K,V,KeyOfValue,Compare,A>::iterator,bool>
_Rb_tree<K,V,KeyOfValue,Compare,A>::insert_unique(const V& item)
{
    // Fixture setup only: an ordered (unbalanced) binary tree with the STLport header links.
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

#ifdef FABLE_RETAIL_STLP_TREE_ERASE_BODY
template<class Dummy>
_Rb_tree_node_base* __cdecl _Rb_global<Dummy>::_Rebalance_for_erase(
    _Rb_tree_node_base* node,_Rb_tree_node_base*& root,_Rb_tree_node_base*& first,_Rb_tree_node_base*& last)
{
    // Unlink without recolouring (the fixture trees are plain ordered trees); keeps leftmost / rightmost.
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
    else parent->_M_right=child;
    first=last=head;
    if(root) {
        first=last=root;
        while(first->_M_left) first=first->_M_left;
        while(last->_M_right) last=last->_M_right;
    }
    return node;
}
#endif
}

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CWideString::CWideString() {}
CWideString::~CWideString() {}
static int next_file;
CThreadedFile::CThreadedFile() : DeviceID(static_cast<EThreadedFileDeviceID>(next_file%2)),
    FileHandle(0), Length(0), PhysicalSortKey(100-next_file), OpenedForWrite(false), OpenFlag(true) { ++next_file; }

namespace std {
template<class K,class V,class C,class A>
V& map<K,V,C,A>::operator[](const K& k)
{
    iterator i=find(k);
    if(i==end()) i=insert(value_type(k,V())).first;
    return (*i).second;
}
}

static int removals;
static void* removed_object;
static int removed_priority;
static unsigned long step_uid;
static int step_expect_priority, step_expect_removals, step_expect_queue_device, step_expect_queue_priority;
static CThreadedFile* files[2];

void CThreadedFileManager::RemoveObjectFromPendingMap(CFileObject* object)
{
    ++removals; removed_object=object; removed_priority=object->Desc.Priority;
    check(CriticalSection.RecursionCount==1, "called under the lock");
    CPendingObjectSortKey key; key.Object=object;
    CPendingObjectMap& queue=DeviceQueue[object->PFile->PeekDeviceID()][object->Desc.Priority];
    std::map<CPendingObjectSortKey,CFileObject*>::iterator i=queue.Objects.find(key);
    check(i!=queue.Objects.end(), "object was in its old queue");
    if(i!=queue.Objects.end()) queue.Objects.erase(i);
}

CThreadedFileManager::CThreadedFileManager() : CurrentlyReadingObject(0), Initialised(true), ExitThread(false),
    ThreadFinished(false), NextObjectUID(1), BlockPendingObjectProcessingRefCount(0)
{
    InitializeCriticalSection(&CriticalSection);
    for(int d=0;d<THREADED_FILE_DEVICE_COUNT;++d)
        for(int q=0;q<THREADED_FILE_PRIORITY_COUNT;++q)
            DeviceQueue[d][q].CurrentPosition=DeviceQueue[d][q].Objects.end();
    static const EFileLoadingStatus status[5] = { FILE_LOADING_STATUS_PENDING, FILE_LOADING_STATUS_PENDING_LOCKED,
        FILE_LOADING_STATUS_READING, FILE_LOADING_STATUS_READ_COMPLETED, FILE_LOADING_STATUS_FINISHED };
    for(int n=0;n<10;++n) {
        CFileObject* obj=new CFileObject;
        obj->UID=100+n;
        obj->LoadingStatus=status[n%5];
        obj->Overlapped=0;
        obj->PFile=files[n/5];
        obj->Desc.FilePos=n;
        obj->Desc.Priority=THREADED_FILE_PRIORITY_NORMAL;
        if(obj->LoadingStatus<=FILE_LOADING_STATUS_PENDING_LOCKED) {
            CPendingObjectSortKey key; key.Object=obj;
            DeviceQueue[obj->PFile->PeekDeviceID()][obj->Desc.Priority].Objects[key]=obj;
        }
        Objects.insert(std::map<unsigned long,CFileObject*>::value_type(obj->UID,obj));
    }
}
CThreadedFileManager::~CThreadedFileManager()
{
    for(std::map<unsigned long,CFileObject*>::iterator i=Objects.begin();i!=Objects.end();++i) delete i->second;
    DeleteCriticalSection(&CriticalSection);
}
// Test hook: checks the state after one SetObjectPriority step.
void CThreadedFileManager::CloseAllStreamsForFile(CThreadedFile*)
{
    check(CriticalSection.RecursionCount==0 && CriticalSection.LockCount==-1, "lock released");
    std::map<unsigned long,CFileObject*>::iterator i=Objects.find(step_uid);
    if(i==Objects.end()) return;
    CFileObject* obj=i->second;
    check(obj->Desc.Priority==step_expect_priority, "object priority");
    if(step_expect_removals) check(removed_object==obj && removed_priority==THREADED_FILE_PRIORITY_NORMAL, "old queue left first");
    int count=0;
    for(int d=0;d<THREADED_FILE_DEVICE_COUNT;++d)
        for(int q=0;q<THREADED_FILE_PRIORITY_COUNT;++q) {
            CPendingObjectSortKey key; key.Object=obj;
            std::map<CPendingObjectSortKey,CFileObject*>::iterator j=DeviceQueue[d][q].Objects.find(key);
            if(j!=DeviceQueue[d][q].Objects.end()) {
                ++count;
                check(d==step_expect_queue_device && q==step_expect_queue_priority, "queued at [device][priority]");
                check(j->second==obj && j->first.Object==obj, "queue entry maps the object to itself");
            }
        }
    check(count==(step_expect_queue_device>=0?1:0), "queued exactly once (or not at all)");
}

int main()
{
    CThreadedFile a, b;   // device 0, device 1
    files[0]=&a; files[1]=&b;
    {
        CThreadedFileManager manager;
        struct Step { unsigned long uid; int priority; int expect_priority; int removals; int device; int queue_priority; } steps[] = {
            { 999, 1, 0, 0, -1, -1 },                                        // unknown UID
            { 100, THREADED_FILE_PRIORITY_NORMAL, THREADED_FILE_PRIORITY_NORMAL, 0, 0, THREADED_FILE_PRIORITY_NORMAL },   // same priority
            { 100, THREADED_FILE_PRIORITY_HIGH, THREADED_FILE_PRIORITY_HIGH, 1, 0, THREADED_FILE_PRIORITY_HIGH },          // pending
            { 101, THREADED_FILE_PRIORITY_LOW, THREADED_FILE_PRIORITY_LOW, 1, 0, THREADED_FILE_PRIORITY_LOW },             // pending locked
            { 102, THREADED_FILE_PRIORITY_HIGH, THREADED_FILE_PRIORITY_NORMAL, 0, -1, -1 },                                // reading
            { 103, THREADED_FILE_PRIORITY_HIGH, THREADED_FILE_PRIORITY_NORMAL, 0, -1, -1 },                                // read completed
            { 104, THREADED_FILE_PRIORITY_HIGH, THREADED_FILE_PRIORITY_NORMAL, 0, -1, -1 },                                // finished
            { 105, THREADED_FILE_PRIORITY_BLOCKING, THREADED_FILE_PRIORITY_BLOCKING, 1, 1, THREADED_FILE_PRIORITY_BLOCKING }, // device 1
            { 106, THREADED_FILE_PRIORITY_HIGHEST, THREADED_FILE_PRIORITY_HIGHEST, 1, 1, THREADED_FILE_PRIORITY_HIGHEST },
        };
        for(unsigned s=0;s<sizeof(steps)/sizeof(steps[0]);++s) {
            int r0=removals; removed_object=0;
            step_uid=steps[s].uid; step_expect_priority=steps[s].expect_priority; step_expect_removals=steps[s].removals;
            step_expect_queue_device=steps[s].device; step_expect_queue_priority=steps[s].queue_priority;
            manager.SetObjectPriority(steps[s].uid, static_cast<EThreadedFilePriority>(steps[s].priority));
            check(removals-r0==steps[s].removals, "RemoveObjectFromPendingMap calls");
            manager.CloseAllStreamsForFile(0);
        }
    }
    if(failures==0) puts("0098eff0_TEST PASS");
    return failures;
}
