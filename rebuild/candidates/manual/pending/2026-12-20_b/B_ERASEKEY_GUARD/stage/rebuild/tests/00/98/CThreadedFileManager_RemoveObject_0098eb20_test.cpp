// Behaviour test for 0x0098EB20 CThreadedFileManager::RemoveObject (wfm4 TFM port onto engine/CThreadedFileManager.h).
// RemoveObject is NOT defined here: the grader links the row object, so the graded body runs. The test supplies what the row
// object leaves undefined: the Objects map's find (0x009902D0) and erase(iterator) (0x00990430) over a plain ordered tree, an
// instrumented RemoveObjectFromPendingMap (0x0098E770; records its argument and can flip the status, so the re-read is tested), a
// counting replacement operator delete (0x00BFE9BC). EnterCriticalSection / LeaveCriticalSection / GlobalFree are the real KERNEL32.
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_OBJECT_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_CTHREADEDFILE_OBJECT_FIND_DECL
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_UNUSED   // _TREE_BOUNDS_OUTOFLINE leaves the erase bodies out: no copy of erase(first, last)
#define FABLE_RETAIL_STLP_TREE_ERASE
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
template<class K,class V,class KeyOfValue,class Compare,class A>
typename _Rb_tree<K,V,KeyOfValue,Compare,A>::iterator _Rb_tree<K,V,KeyOfValue,Compare,A>::find(const K& key)
{
    _Link_type y=this->_M_header._M_data;
    for(_Link_type x=_M_root(); x;) {
        if(!_M_key_compare(_S_key(x),key)) {y=x;x=_S_left(x);}
        else x=_S_right(x);
    }
    if(y==this->_M_header._M_data || _M_key_compare(key,_S_key(y))) y=this->_M_header._M_data;
    return iterator(y);
}
static _Rb_tree_node_base* fixture_unlink(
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
template<class K,class V,class KeyOfValue,class Compare,class A>
void _Rb_tree<K,V,KeyOfValue,Compare,A>::erase(iterator position)
{
    _Link_type y=(_Link_type)fixture_unlink(position._M_node,this->_M_header._M_data->_M_parent,
        this->_M_header._M_data->_M_left,this->_M_header._M_data->_M_right);
    this->_M_header.deallocate(y,1);
    --_M_node_count;
}
}

static int deletes;
static void* last_deleted;
void operator delete(void* p) { ++deletes; last_deleted=p; free(p); }

enum { UID_PENDING=10, UID_LOCKED=11, UID_READING=12, UID_COMPLETED=13, UID_FINISHED=14, UID_FREED=15, UID_TURNS_READING=16 };
static unsigned long pending_calls;
static void* pending_arg;
static void* allocation;
static void* objects[7];

void CThreadedFileManager::RemoveObjectFromPendingMap(CFileObject* object)
{
    ++pending_calls; pending_arg=object;
    check(CriticalSection.RecursionCount==1, "called under the lock");
    if(object->UID==UID_TURNS_READING) object->LoadingStatus=FILE_LOADING_STATUS_READING;   // the row must re-read the status
}

CThreadedFileManager::CThreadedFileManager() : CurrentlyReadingObject(0), Initialised(true), ExitThread(false),
    ThreadFinished(false), NextObjectUID(1), BlockPendingObjectProcessingRefCount(0)
{
    InitializeCriticalSection(&CriticalSection);
    static const EFileLoadingStatus status[7] = { FILE_LOADING_STATUS_PENDING, FILE_LOADING_STATUS_PENDING_LOCKED,
        FILE_LOADING_STATUS_READING, FILE_LOADING_STATUS_READ_COMPLETED, FILE_LOADING_STATUS_FINISHED, FILE_LOADING_STATUS_FINISHED,
        FILE_LOADING_STATUS_PENDING };
    for(int n=0;n<7;++n) {
        CFileObject* obj=new CFileObject;
        obj->UID=UID_PENDING+n;
        obj->LoadingStatus=status[n];
        obj->Overlapped=0;
        if(obj->UID==UID_FREED) { allocation=GlobalAlloc(2,32); obj->Overlapped=static_cast<_OVERLAPPED*>(allocation); }
        Objects.insert(std::map<unsigned long,CFileObject*>::value_type(obj->UID,obj));
        objects[n]=obj;
    }
    check(Objects.find(UID_PENDING)!=Objects.end() && Objects.find(99)==Objects.end(), "fixture find");
}
CThreadedFileManager::~CThreadedFileManager()
{
    check(CriticalSection.RecursionCount==0 && CriticalSection.LockCount==-1, "lock free at the end");
    check(Objects.size()==4, "three removed, four kept (locked, reading, completed, turned reading)");
    check(Objects.find(UID_LOCKED)!=Objects.end() && Objects.find(UID_READING)!=Objects.end() &&
          Objects.find(UID_COMPLETED)!=Objects.end() && Objects.find(UID_TURNS_READING)!=Objects.end(), "the kept objects");
    while(Objects.size()) {
        std::map<unsigned long,CFileObject*>::iterator i=Objects.begin();
        CFileObject* obj=i->second; Objects.erase(i); delete obj;
    }
    DeleteCriticalSection(&CriticalSection);
}

int main()
{
    {
        CThreadedFileManager manager;
        struct Step { unsigned long uid; bool result; int deleted; unsigned long pending; int object; } steps[] = {
            { 99, true, 0, 0, -1 },                       // unknown UID: nothing happens
            { UID_LOCKED, false, 0, 0, -1 },              // being read: kept
            { UID_READING, false, 0, 0, -1 },
            { UID_COMPLETED, false, 0, 0, -1 },
            { UID_PENDING, true, 1, 1, 0 },               // pending: off its queue, deleted, erased
            { UID_FINISHED, true, 1, 0, 4 },              // finished: deleted, erased
            { UID_FREED, true, 1, 0, 5 },                 // OVERLAPPED block freed by the destructor
            { UID_TURNS_READING, false, 0, 1, -1 },       // re-read after the pending removal: now reading, kept
            { UID_PENDING, true, 0, 0, -1 },              // already gone
        };
        for(unsigned s=0;s<sizeof(steps)/sizeof(steps[0]);++s) {
            int d0=deletes; unsigned long p0=pending_calls; pending_arg=0; last_deleted=0;
            bool r=manager.RemoveObject(steps[s].uid);
            check(r==steps[s].result, "return value");
            check(deletes-d0==steps[s].deleted, "delete count");
            check(pending_calls-p0==steps[s].pending, "RemoveObjectFromPendingMap calls");
            if(steps[s].object>=0) check(last_deleted==objects[steps[s].object], "the found object is the one deleted");
            if(steps[s].pending && steps[s].object>=0) check(pending_arg==objects[steps[s].object], "pending removal argument");
        }
        check(GlobalFlags(allocation)==0x8000, "OVERLAPPED block freed");
    }
    if(failures==0) puts("0098eb20_TEST PASS");
    return failures;
}
