import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
new(S,'005ed940','''// CArray<CEnginePrimitiveHandle>::push_back() -- append a default handle
// Leaf: ?push_back@?$CArray@VCEnginePrimitiveHandle@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005ED940, 181 bytes (+ 11 int3).
// Name: PDB name (Lionhead's argument-less push_back; only CArray has one in the PDBs); its callers append to CArray<CEnginePrimitiveHandle> members.
// Shape: the handle local, vector::push_back expanded (placement copy or _M_insert_overflow 0x004413C0), the handle's destructor.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_compiler.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CArray.h"
template void CArray<CEnginePrimitiveHandle>::push_back();
''')
VEC='''struct CCharStringVector {                                  // STLport vector<CCharString>
    CCharString* _M_start;
    CCharString* _M_finish;
    CCharString* _M_end_of_storage;
    CCharStringVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    ~CCharStringVector();                                   // 0x00414EA0
    CCharString* begin() { return _M_start; }
    CCharString* end() { return _M_finish; }
};
'''
ed(S,'005f05e5',(VEC,'''namespace std { template<> vector<CCharString>::~vector(); }   // 0x00414EA0, out of line
typedef std::vector<CCharString> CCharStringVector;
enum EHeroAbility;
'''),('class CTCInventoryAbilities : public NInventory::CTCInventoryBase {\npublic:\n    void AddAbilityToCorrectList(long ability, CCharStringVector* toGive, CCharStringVector* toTake);   // 0x005EEFB7\n','class CTCInventoryAbilities : public NInventory::CTCInventoryBase {\n    void AddAbilityToCorrectList(EHeroAbility ability, CCharStringVector& toGive, CCharStringVector& toTake) const;   // 0x005EEFB7 (private, const: both PDBs)\npublic:\n'),
('AddAbilityToCorrectList(ability, &toGive, &toTake);','AddAbilityToCorrectList((EHeroAbility)ability, toGive, toTake);'))
VL='''struct CLongVector {                                 // STLport vector<long> (retail 12 bytes)
    long* _M_start;
    long* _M_finish;
    long* _M_end_of_storage;
    CLongVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    void resize(unsigned long size, const long& value);   // 0x004428F0
};
'''
ed(S,'0057cdb5',(VL,'namespace std {\ntemplate<> void vector<long>::resize(unsigned int size, const long& value);   // 0x004428F0, out of line\ntemplate<> vector<long>::~vector();\n}\ntypedef std::vector<long> CLongVector;\n'))
ed(S,'00a86e20',('#include "engine/C3DVector.h"\n\nnamespace std {\n','#include "engine/C3DVector.h"\n\nnamespace std {\n')) if 0 else None
new(S,'00a86e20','''// CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet(float radius, const C3DVector& from, const C3DVector& to, std::vector<long>& faces) const -- add each of the leaf's triangle indices not yet stamped in this query to the result, stamping them
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A86E20, length 115 bytes (+ int3 padding), `ret 10h`.
// Leaf: ?GetPossibleCollisionSet@CPhysicsFacesSegmentLeaf@@MBEXMABVC3DVector@@0AAV?$vector@JV?$allocator@J@std@@@std@@@Z
// Name: both PDBs (protected virtual const, slot 4 of the vtable 0x0129DEA4; a leaf ignores the query volume). The classes come from engine/CPhysicsFacesSegmentLeaf.h
//   and engine/CIPhysicsFacesSegmentBase.h: the search number 0x013D2D44 is LastSearchIdentifier, the table of stamps 0x013D2D48 is LastSearchIndex.
// Callee: vector<long>::_M_insert_overflow 0x00440990. The unsigned short index is widened for push_back's const long& in the dead `faces` argument slot.
#define FABLE_RETAIL_CIPHYSICSFACESSEGMENTBASE_LASTSEARCH
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#define FABLE_RETAIL_FACE_LEAF_CTOR_PASS33
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/C3DVector.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"

void CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet(float radius, const C3DVector& from, const C3DVector& to, std::vector<long>& faces) const
{
    long count = TriangleListIndex.size();
    for (long i = 0; i < count; ++i) {
        unsigned short index = TriangleListIndex[i];
        if (LastSearchIndex[index] != LastSearchIdentifier) {
            LastSearchIndex[index] = LastSearchIdentifier;
            faces.push_back(index);
        }
    }
}
''')
new(S,'005f891f','''// std::list<CWideString>::insert(iterator position, const CWideString& x) -- STLport 4.6: create the node and link it in front of the position
// Leaf: ?insert@?$list@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAE?AU?$_List_iterator@VCWideString@@U?$_Nonconst_traits@VCWideString@@@std@@@2@U32@ABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F891F, thiscall (this is not used), `ret 0Ch`. Callee: _M_create_node 0x005F80A1.
// Name: PDB name.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template std::list<CWideString>::iterator std::list<CWideString>::insert(std::list<CWideString>::iterator, const CWideString&);
''')

import re,glob,os
t=open(glob.glob(os.environ['W']+'/rebuild/src/compiled/*/*/*_006d41f0.cpp')[0],encoding='latin1').read()
a=t.index('int __fastcall Compare(const char*,const char*);'); b=t.index('struct CPersistContext {unsigned int State;};')
i=t.index('namespace N006d41f0 {')
hd(S,'engine/CStringParser.h',('''class CStringParser {
''','''class CStringParser {
#ifdef FABLE_RETAIL_CSTRINGPARSER_READASSYMBOL_DECL
    // Opt-in (row 0x006D41F0, which has its own CCharString): ?ReadAsSymbol@CStringParser@@QAE?AVCCharString@@XZ in all three PDB name sets. Declaration only.
public:
    class CCharString ReadAsSymbol();                                    // 0x009BA790
#endif
'''),base='head')
STR='''extern "C" int __cdecl strcmp(const char*,const char*);
#pragma intrinsic(strcmp)
class CCharString;
template<class T> class CBasicString {
 friend class CCharString;
 const T* PData;
public:
 bool operator==(const T*) const;                      // 0x004115A0
protected:
 static long __fastcall Compare(const T*,const T*);    // 0x00411570
};
class CCharString {
 CBasicString<char>* PStringData;
public:
 CCharString();CCharString(const CCharString&);~CCharString();
 FABLE_FORCEINLINE bool Equal(const char* s) const {if(!PStringData)return strcmp(s,"")==0;return *PStringData==s;}
 FABLE_FORCEINLINE bool CompareEqual(const char* s)const{if(!PStringData)return strcmp(s,"")==0;return CBasicString<char>::Compare(PStringData->PData,s)==0;}   // operator== expanded
};
'''
t=t[:a]+t[b:]
t=t[:i]+STR+t[i:]
t=t.replace('{N006d41f0::CCharString Default;','{CCharString Default;').replace('struct Element {CCharString first;','struct Element { ::CCharString first;')
t=t.replace('CStringParser& p=static_cast<N006d41f0::Parser&>(parser);','').replace(' N006d41f0::Parser& p=static_cast<N006d41f0::Parser&>(parser);\n',' CStringParser& p=parser;\n').replace('p.ReadAsString()','p.ReadAsSymbol()')
t=t.replace('#include "engine/CStringParser.h"\n','#define FABLE_RETAIL_CSTRINGPARSER_READASSYMBOL_DECL\n#include "engine/CStringParser.h"\n')
new(S,'006d41f0',t)
new(S,'00a16d50','''// CNavQuadTreeMap::CNavQuadTreeMap() -- the implicit default constructor: a null counted quad-tree pointer and an empty section name; the map index and the map area are left as they are
// Leaf: ??0CNavQuadTreeMap@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A16D50. Callee: CCharString::CCharString() 0x0099E4B0.
// Name: the layout is CNavQuadTreeMap of Ego_r.pdb (CCountedPointer at +0, five longs, CCharString at +0x1C) and the function stands among the members of
//   list<CNavQuadTreeMap> (copy constructor 0x00A16960, insert 0x00A17480), whose insert(iterator) expands this same constructor. Unreferenced in retail.
//   Was GetDefaultVal of CPhysicalPrimitiveInit, a class of 8 bytes in Ego_r.pdb.
// Unit (Option S): the compiler writes this constructor and it has no text of its own. The unit of 0x00A17480 emits it.
#include "../src/compiled/00/a1/stdlistCNavQuadTreeMap_insert_00a17480.cpp"
''')
