// CCodeSectionManager::DeregisterSection(CCharString short_name) -- drop a registered code section: unload it if loaded, erase its short
// name, and for a real handle erase its long name and its descriptor.
// Flags: /O2 /Oy /W3 
// Leaf: ?DeregisterSection@CCodeSectionManager@@QAEXVCCharString@@@Z
// Naming (agent DEF73 run dereg, 2026-12-09): was ?RemoveSection@CCodeSectionManager@CodeSections@@QAEXVCCharString@@@Z (a descriptive name in
//   a made-up namespace). Ego_r.pdb + FableWin.pdb: ?DeregisterSection@CCodeSectionManager@@QAEXVCCharString@@@Z, the void(CCharString) member
//   whose name fits (class at global scope; the others are the Load / UnloadSectionLongName wrappers); the body erases the name from ShortNameToHandle, LongNameToHandle and
//   SectionDesc, and ~CScriptInfoManager 0x00CB5B90 calls it for every section name it registered. GetSection is the PDB private
//   ?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z (0x009F0240); its `name` / `active` are LongName +4 / Loaded +8.
// Debt: the three maps are still walked through the row-local tree views below (namespace CodeSections, made-up; five table lines).
#include "fable_compiler.h"
#include <stdlib.h>
#define FABLE_RETAIL_CCODESECTIONMANAGER_DEREGISTERSECTION
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#include "engine/CCodeSectionManager.h"
namespace CodeSections {
// Layout: CCharString4 bytes, map12 bytes, tree node string+10/value+14.
struct _Rb_tree_node {unsigned color;_Rb_tree_node*parent,*left,*right;CCharString name;unsigned value;};
struct _Rb_index_node {unsigned color;_Rb_index_node*parent,*left,*right;unsigned key,value;};
struct _Rb_tree_iterator{_Rb_tree_node*node;_Rb_tree_iterator(){} FABLE_FORCEINLINE _Rb_tree_iterator(const _Rb_tree_iterator&v):node(v.node){}};
_Rb_tree_node* __cdecl _Rb_tree_rebalance_for_erase(_Rb_tree_node*,_Rb_tree_node*&, _Rb_tree_node*&, _Rb_tree_node*&);
struct CStringSectionMap{_Rb_tree_node*header;unsigned count,pad;_Rb_tree_node*find(const CCharString&);void erase(_Rb_tree_iterator);};
struct CSectionIndexMap{_Rb_tree_node*header;unsigned count,pad;_Rb_tree_iterator find(const unsigned&);void erase(_Rb_tree_iterator);};
__declspec(noinline) _Rb_tree_iterator CSectionIndexMap::find(const unsigned&key){
 _Rb_index_node*x=(_Rb_index_node*)header->parent;_Rb_index_node*y=(_Rb_index_node*)header;
 while(x){if(x->key>=key){y=x;x=x->left;}else x=x->right;}
 if(y==(_Rb_index_node*)header||key<y->key)y=(_Rb_index_node*)header;_Rb_tree_iterator out;out.node=(_Rb_tree_node*)y;return out;
}
}
using namespace CodeSections;
void CCodeSectionManager::DeregisterSection(CCharString name){
 CStringSectionMap&names=*(CStringSectionMap*)&ShortNameToHandle;
 _Rb_tree_node*node=names.find(name);
 if(node!=names.header){unsigned index=node->value;
  if(GetSectionDesc(index).Loaded && index!=~0u && GetSectionDesc(index).Loaded)GetSectionDesc(index).Loaded=false;
  _Rb_tree_node*removed=_Rb_tree_rebalance_for_erase(node,names.header->parent,names.header->left,names.header->right);
  removed->name.~CCharString();if(removed)free(removed);--names.count;
  if(index>0){CCharString copy(GetSectionDesc(index).LongName);_Rb_tree_node*p=((CStringSectionMap*)&LongNameToHandle)->find(copy);if(p!=((CStringSectionMap*)&LongNameToHandle)->header){_Rb_tree_iterator it;it.node=p;((CStringSectionMap*)&LongNameToHandle)->erase(it);}_Rb_tree_iterator it=((CSectionIndexMap*)&SectionDesc)->find(index);if(it.node!=((CSectionIndexMap*)&SectionDesc)->header)((CSectionIndexMap*)&SectionDesc)->erase(it);}
 }
}
