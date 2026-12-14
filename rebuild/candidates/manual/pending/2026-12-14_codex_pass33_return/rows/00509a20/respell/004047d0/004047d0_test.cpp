#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <new>
class CBaseClass {public:CBaseClass();virtual ~CBaseClass();};
class CStringParser : public CBaseClass {public:CStringParser();virtual ~CStringParser();unsigned char body[36];};
class CCharString {public:const char* p;CCharString();~CCharString();};
class CStringParserCommentBoundaries {};
namespace std {template<class T>class allocator{};template<class T,class A>class _List_base {public:void* node;~_List_base();};}
static unsigned stringInit,stringFini,baseInit,baseFini,listFini;
static unsigned char* owner;
inline CBaseClass::CBaseClass(){++baseInit;}
inline CBaseClass::~CBaseClass(){++baseFini;}
inline CCharString::CCharString():p("live"){++stringInit;}
inline CCharString::~CCharString(){assert(p);++stringFini;}
template<class T,class A>std::_List_base<T,A>::~_List_base(){
    assert((unsigned char*)this==owner+20 && node);void** links=(void**)node;assert(links[0]==node && links[1]==node);free(node);++listFini;
}
template std::_List_base<CStringParserCommentBoundaries,std::allocator<CStringParserCommentBoundaries> >::~_List_base();
static void destroy(CBaseClass* p){delete p;}
int main(){
    {CBaseClass base;CCharString s;assert(s.p);}
    for(unsigned i=0;i<8192;++i){
        stringInit=stringFini=baseInit=baseFini=listFini=0;
        CStringParser* parser=new CStringParser;owner=(unsigned char*)parser;
        assert(baseInit==1 && stringInit==2);destroy(parser);
        assert(baseFini==1 && stringFini==2 && listFini==1);
    }
    puts("004047d0_TEST PASS 8192 virtual parser deletions and nested member lifetimes");
}
