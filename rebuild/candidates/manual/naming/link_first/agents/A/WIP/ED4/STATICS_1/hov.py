"""GAlreadyHovered (0x013B8AD4): the three users that bind other names"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
fresh('0055bb40','0055bbf0','0053d970')
INC='#define FABLE_RETAIL_STLP_LIST\n#include "stlport/fable_containers.h"\n'
def cut(t,a,b,new=''):
    i=t.index(a); j=t.index(b,i); return t[:i]+new+t[j:]
def one(t,a,b): assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
t,n=rd(path('0055bb40')); t=cut(t,'template <class T> struct SListNode {','class CComponentRoot {'); i=t.index('namespace NUISystem {\nclass C2DBoxI'); t=t[:i]+INC+'\n'+t[i:]
t=one(t,'public:\n    static CRetailList<CHoverable*> GAlreadyHovered;','protected:\n    static std::list<CHoverable*> GAlreadyHovered;      '[:-6]); t=t.replace('CRetailList<CHoverable*>::iterator','std::list<CHoverable*>::iterator')
t=one(t,'    static bool __fastcall GIsAnyAlreadyHovered(','public:\n    static bool __fastcall GIsAnyAlreadyHovered('); wr(path('0055bb40'),t,n)
t,n=rd(path('0055bbf0')); i=t.index('#include <stddef.h>'); j=t.index('namespace NUISystem {\nenum EEvent'); t=t[:i]+'#define FABLE_RETAIL_STLP_FIND_INPUT\n#define FABLE_RETAIL_STLP_FIND_IF_INPUT\n'+INC+'#include "stlport/fable_algorithm.h"\n'+'\n'+t[j:]
t=cut(t,'namespace std {\nstruct _List_node_base','namespace NUISystem {\nclass CComponent;')
t=one(t,'public:\n    static std::list<CComponent*> GHoveredComponents;   // 0x013B8AD4\n    CComponent* AsComponent() { return (CComponent*)this; }\n','protected:\n    static std::list<CHoverable*> GAlreadyHovered;      // 0x013B8AD4\npublic:\n')
t=t.replace('std::list<CComponent*>::iterator','std::list<CHoverable*>::iterator').replace('GHoveredComponents','GAlreadyHovered').replace('AsComponent()','this'); wr(path('0055bbf0'),t,n)
t,n=rd(path('0053d970')); t=cut(t,'#include <stdlib.h>\nnamespace NUISystem {\nstruct CHoveredList','void CMenuEntry::OnUnhovered()','namespace NUISystem {\n'); 
t=one(t,'class CClickable : public CChangingStateComponent {','class CHoverable : public CChangingStateComponent {\nprotected:\n static std::list<CHoverable*> GAlreadyHovered;   // 0x013B8AD4\n};\nclass CClickable : public CHoverable {')
t=one(t,' HoveredComponents_013b8ad4.erase(HoveredComponents_013b8ad4.find(this));',' std::list<CHoverable*>::iterator it = std::find(GAlreadyHovered.begin(), GAlreadyHovered.end(), this);\n if (it != GAlreadyHovered.end())\n  GAlreadyHovered.erase(it);')
i=t.index('#include "fable_compiler.h"'); t=t[:i]+'#define FABLE_RETAIL_STLP_FIND_INPUT\n#define FABLE_RETAIL_STLP_FIND_IF_INPUT\n'+INC+'#include "stlport/fable_algorithm.h"\n'+t[i:]; wr(path('0053d970'),t,n)
