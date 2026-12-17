// Behaviour test for 0x0098E770 CThreadedFileManager::RemoveObjectFromPendingMap (wfm4 TFM port onto engine/CThreadedFileManager.h).
// The member is NOT defined here (declared through FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL): the grader links the row object, so the graded body runs, with its own pick-any _M_find /
// iterator operator++ / erase(const key_type&) copies. The test supplies the out-of-line pieces the row object leaves undefined
// (_M_lower_bound, _M_upper_bound, erase(first, last), _Rebalance_for_erase) and drives the private member from the manager's
// constructor (a member, so it may call it); the destructor checks every queue.
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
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
}

// Scenario: which object the queue cursor points at before the call, and which object is removed (indexes into A, B, C).
enum { CURSOR_END = 3 };
static int cursor_at, remove_index, expect_cursor, cases;
static CThreadedFile* file;

CThreadedFileManager::CThreadedFileManager() : CurrentlyReadingObject(0), Initialised(true), ExitThread(false),
    ThreadFinished(false), NextObjectUID(1), BlockPendingObjectProcessingRefCount(0)
{
    InitializeCriticalSection(&CriticalSection);
    for(int d=0;d<THREADED_FILE_DEVICE_COUNT;++d)
        for(int q=0;q<THREADED_FILE_PRIORITY_COUNT;++q)
            DeviceQueue[d][q].CurrentPosition=DeviceQueue[d][q].Objects.end();
    const int device=file->PeekDeviceID();
    CFileObject* objects[4];
    for(int n=0;n<4;++n) {
        CFileObject* obj=new CFileObject;
        obj->Desc.FilePos=n*0x800;
        obj->Desc.Priority=n==3?THREADED_FILE_PRIORITY_HIGH:THREADED_FILE_PRIORITY_BELOW_NORMAL;   // D sits in another queue
        obj->PFile=file;
        obj->UID=NextObjectUID++;
        obj->Overlapped=0;
        obj->LoadingStatus=FILE_LOADING_STATUS_PENDING;
        CPendingObjectSortKey key; key.Object=obj;
        DeviceQueue[device][obj->Desc.Priority].Objects.insert(std::map<CPendingObjectSortKey,CFileObject*>::value_type(key,obj));
        Objects.insert(std::map<unsigned long,CFileObject*>::value_type(obj->UID,obj));
        objects[n]=obj;
    }
    CPendingObjectMap& queue=DeviceQueue[device][THREADED_FILE_PRIORITY_BELOW_NORMAL];
    CPendingObjectMap& other=DeviceQueue[device][THREADED_FILE_PRIORITY_HIGH];
    other.CurrentPosition=other.Objects.begin();
    if(cursor_at!=CURSOR_END) {
        CPendingObjectSortKey key; key.Object=objects[cursor_at];
        queue.CurrentPosition=queue.Objects.find(key);
    }
    {   // An empty queue's erase(const key_type&) removes nothing (also instantiates this TU's copies of the out-of-line pieces).
        CPendingObjectSortKey key; key.Object=objects[0];
        check(DeviceQueue[1-device][0].Objects.erase(key)==0, "erase on an empty queue");
    }
    RemoveObjectFromPendingMap(objects[remove_index]);
    // The removed object is gone from its queue, the other two remain in order.
    check(queue.Objects.size()==2, "two objects left in the queue");
    int seen=0;
    for(std::map<CPendingObjectSortKey,CFileObject*>::iterator i=queue.Objects.begin();i!=queue.Objects.end();++i) {
        check(i->second!=objects[remove_index], "removed object absent");
        check(i->first.Object==i->second, "key and value agree");
        ++seen;
    }
    check(seen==2, "iteration sees two");
    if(expect_cursor==CURSOR_END) check(queue.CurrentPosition==queue.Objects.end(), "cursor at end");
    else check(queue.CurrentPosition!=queue.Objects.end() && queue.CurrentPosition->second==objects[expect_cursor], "cursor object");
    check(other.Objects.size()==1 && other.CurrentPosition==other.Objects.begin(), "other priority queue untouched");
    for(int d=0;d<THREADED_FILE_DEVICE_COUNT;++d)
        for(int q=0;q<THREADED_FILE_PRIORITY_COUNT;++q)
            if(&DeviceQueue[d][q]!=&queue && &DeviceQueue[d][q]!=&other)
                check(DeviceQueue[d][q].Objects.size()==0, "other queues empty");
    check(Objects.size()==4, "the UID map is not touched");
    ++cases;
}
CThreadedFileManager::~CThreadedFileManager()
{
    for(std::map<unsigned long,CFileObject*>::iterator i=Objects.begin();i!=Objects.end();++i) delete i->second;
    DeleteCriticalSection(&CriticalSection);
}

int main()
{
    CThreadedFile first, second;   // device 0 and device 1
    static const int table[][3] = {   // cursor before, removed, cursor after
        {1,1,2}, {0,1,0}, {CURSOR_END,2,CURSOR_END}, {2,2,CURSOR_END}, {0,0,1}, {2,0,2}, {1,2,1}, {CURSOR_END,0,CURSOR_END} };
    for(int f=0;f<2;++f) {
        file=f?&second:&first;
        for(unsigned t=0;t<sizeof(table)/sizeof(table[0]);++t) {
            cursor_at=table[t][0]; remove_index=table[t][1]; expect_cursor=table[t][2];
            CThreadedFileManager manager;
        }
    }
    check(cases==16, "all cases ran");
    if(failures==0) puts("0098e770_TEST PASS");
    return failures;
}
