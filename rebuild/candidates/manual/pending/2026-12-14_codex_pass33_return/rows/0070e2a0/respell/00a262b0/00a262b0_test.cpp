#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
class CBankFileAsyncData {public:bool finished;bool IsFinished()const;bool WaitUntilFinished();};
class CCharString {public:const char* text;CCharString(const char*,long=-1);~CCharString();};
class CPhysicsMesh {public:void* table;mutable unsigned refs;};
template<class T>class CIVCountedPointer {public:T* p;CIVCountedPointer(const CIVCountedPointer& r):p(r.p){if(p)++p->refs;}};
class CResource {
    void ListRemove();void ListInsert(CResource*,CResource*);
public:
    void* table;unsigned refs;void* list;CResource* prev;CResource* next;unsigned size,frame;
    void CheckLinks(CResource* first,CResource* last){ListRemove();ListInsert(first,last);}
};
class CPhysicsMeshInfo {public:
    class CMeshData:public CResource{public:CBankFileAsyncData* file;void* info;CPhysicsMesh* mesh;void BuildMesh();};
    void* table;unsigned bank,index;mutable CMeshData* data;
    void BeginLoading()const;
    CIVCountedPointer<const CPhysicsMesh> GetMesh()const;
};
struct ResourceList {void* table;CResource head;unsigned resourceCount,allocated,maximum,frame;};
static CBankFileAsyncData task;static CPhysicsMesh mesh;static CPhysicsMeshInfo info;
static CPhysicsMeshInfo::CMeshData data;static ResourceList list;
static unsigned loads,polls,waits,builds,progress,strings,destroyed,removes,inserts,errors;
inline bool CBankFileAsyncData::IsFinished()const{++polls;return finished;}
inline bool CBankFileAsyncData::WaitUntilFinished(){++waits;return finished=true;}
inline CCharString::CCharString(const char* value,long size):text(value){if(size!=-1)++errors;++strings;}
inline CCharString::~CCharString(){++destroyed;}
inline void __fastcall DisplayProgress(const CCharString& s,bool b,float frac,bool c){if(strcmp(s.text,"Asset Wait: Physics Mesh")||b||frac!=-1||c)++errors;++progress;}
inline void CResource::ListRemove(){if(this!=&data)++errors;++removes;}
inline void CResource::ListInsert(CResource* a,CResource* b){if(this!=&data||a!=::list.head.prev||b!=&::list.head)++errors;++inserts;}
inline void CPhysicsMeshInfo::BeginLoading()const{if(this!=&info)++errors;data=&::data;data->file=&task;++loads;}
inline void CPhysicsMeshInfo::CMeshData::BuildMesh(){if(this!=&::data)++errors;mesh=&::mesh;++builds;}
int main(){
    list.head.prev=&list.head;info.BeginLoading();data.BuildMesh();data.CheckLinks(list.head.prev,&list.head);
    task.IsFinished();task.WaitUntilFinished();{CCharString s("Asset Wait: Physics Mesh");DisplayProgress(s,false,-1,false);}
    for(unsigned i=0;i<8192;++i){
        bool exists=(i&1)!=0,ready=(i&2)!=0,hasFile=(i&4)!=0,done=(i&8)!=0,hasList=(i&16)!=0,update=(i&32)!=0;
        info.data=exists?&data:0;data.mesh=exists&&ready?&mesh:0;data.file=exists&&hasFile?&task:0;task.finished=done;
        mesh.refs=3+i%5;list.frame=i+1;data.list=hasList?&list:0;data.frame=update?i:list.frame;
        loads=polls=waits=builds=progress=strings=destroyed=removes=inserts=0;
        CIVCountedPointer<const CPhysicsMesh> result=info.GetMesh();
        bool need=!exists||!ready;bool blocking=need&&!done;
        if(result.p!=&mesh || mesh.refs!=4+i%5 || loads!=unsigned(need&&(!exists||!hasFile)) ||
           polls!=unsigned(need) || builds!=unsigned(need) || waits!=unsigned(blocking) || progress!=unsigned(blocking) ||
           strings!=unsigned(blocking)||destroyed!=unsigned(blocking)||removes!=unsigned(hasList&&update)||inserts!=removes||
           (hasList&&update&&data.frame!=list.frame)||errors)return 1;
    }
    puts("00a262b0_TEST PASS 8192 physics mesh load, wait, touch and counted-return cases");return 0;
}
