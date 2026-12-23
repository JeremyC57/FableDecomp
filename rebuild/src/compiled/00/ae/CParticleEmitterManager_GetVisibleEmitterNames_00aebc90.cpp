// CParticleEmitterManager::GetVisibleEmitterNames(vector<CCharString>& names) -- collect the names of the visible particle emitters, counting duplicates, then append " (count)" to each name; returns the number of visible emitters
// Leaf: ?GetVisibleEmitterNames@CParticleEmitterManager@NParticleEngine@@QBEJAAV?$CArray@VCCharString@@@@@Z
// Naming wave 26 (family vlong): the vector is STLport 4.6 std::vector<long, allocator<long> >; its grow-insert 0x00440990 is the
//   protected ?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z (size_type unsigned int; the
//   own row's spelling, c689 queue). Was CLongVector::_M_insert_overflow<Tag>(..., const Tag&, unsigned long, bool).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEBC90, length 383 bytes (+ int3 padding), `ret 4`.
// Callees: CParticleEmitter::IsVisible 0x00AED010, the SGI __find for CCharString ranges 0x004B8E40 (`__fastcall`, as the
// landed CQuestManager::SetCreatureGenerationEnabledDuringScript 0x004B3810), vector<CCharString>::push_back
// 0x0044BFF0, vector<long>::_M_insert_overflow 0x00440990, IntToCharString(long) 0x0099F830, operator+(const char*,
// const CCharString&) 0x0099F690, operator+(const CCharString&, const char*) 0x0099F600, CCharString::operator+=
// 0x0099F0A0, ~CCharString 0x0099EAE0, free 0x00BFEA14 (the local vector's storage).
// Strings: " (" 0x01244E6C, ")" 0x0122E020.
// Layout: CParticleEmitterManager's first member is the STLport list of emitters (the sentinel node pointer; nodes are
// {next, prev, CParticleEmitter*}); CParticleEmitter ushort bitfield group +0x40 (bit 5 Dead, PDB names; PDB offsets are +0xC: Ego_r's vector is 16 bytes), Name +0x140.
// Shape: a local STLport vector<long> of counts (three zeroed words, freed at the end); the find runs from the names'
// start to a cached finish; the count push_back is the inline STLport body (null-tested construct, overflow with
// `__true_type`, 1, true; the value and the tag homed in the dead `names` argument slot); the suffix is
// `" (" + IntToCharString(count) + ")"` appended with `+=`, the count load shared with the running total.
// Port: the row-local CCharString, FindString template, vector<CCharString> and vector<long> stand-ins are replaced by fable_string.h,
//   std::find of stlport/fable_algorithm.h and engine/CArray.h (as 0x00AEBAF0); name, scope, const and parameter from both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE    // as the home 0x00433530: the copy of vector<CCharString>::_M_insert_overflow is equal to it
#define FABLE_RETAIL_CARRAY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CArray.h"
CCharString __fastcall GFIntToCharString(long);                              // 0x0099F830
CCharString __fastcall operator+(const char* left, const CCharString& right);   // 0x0099F690
CCharString __fastcall operator+(const CCharString& left, const char* right);   // 0x0099F600

namespace NParticleEngine {
class CParticleEmitter { public:
    unsigned char _pad000[0x40];
    unsigned short Priority : 3;                        // +0x40 (PDB ushort bitfield group; PDB +0x4C, retail vector is 12 bytes)
    unsigned short IsScreenDisplacement : 1;
    unsigned short ReadZBuffer : 1;
    unsigned short Dead : 1;                            // +0x40 bit 5
    unsigned short ParticleCreationDisabled : 1;
    unsigned short ContinuousEmitter : 1;
    unsigned short _flags8 : 8;
    bool IsDead() const { return Dead; }
    unsigned char _pad042[0x140 - 0x42];
    CCharString   Name;                                 // +0x140
    bool IsVisible();                                   // 0x00AED010
};

struct CEmitterListNode {                               // STLport list node
    CEmitterListNode*                  _M_next;
    CEmitterListNode*                  _M_prev;
    CParticleEmitter* _M_data;
};

struct CEmitterListIterator {                           // STLport _List_iterator
    CEmitterListNode* _M_node;
    CEmitterListIterator(CEmitterListNode* node) : _M_node(node) {}
    CParticleEmitter*& operator*() const { return _M_node->_M_data; }
    CEmitterListIterator& operator++() { _M_node = _M_node->_M_next; return *this; }
    bool operator!=(const CEmitterListIterator& other) const { return _M_node != other._M_node; }
};
struct CEmitterList {                                   // STLport list<CParticleEmitter*> (the sentinel pointer)
    CEmitterListNode* _M_node;
    CEmitterListIterator begin() const { return CEmitterListIterator(_M_node->_M_next); }
    CEmitterListIterator end() const { return CEmitterListIterator(_M_node); }
};

class CParticleEmitterManager { public:
    CEmitterList Emitters;                              // +0x00
    long GetVisibleEmitterNames(CArray<CCharString>& names) const;
};

long CParticleEmitterManager::GetVisibleEmitterNames(CArray<CCharString>& names) const
{
    std::vector<long> counts;
    for (CEmitterListIterator it = Emitters.begin(); it != Emitters.end(); ++it) {
        if (*it && !(*it)->IsDead() && (*it)->IsVisible()) {
            CArray<CCharString>::iterator last = names.end();
            CArray<CCharString>::iterator first = names.begin();
            const CCharString& name = (*it)->Name;
            CArray<CCharString>::iterator found = std::find(first, last, name);
            if (found == last) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                names.push_back(name);                  // called out of line, 0x0044BFF0
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                counts.push_back(1);
            } else
                counts[found - first]++;
        }
    }
    long total = 0;
    for (int i = 0; i < names.size(); ++i) {
        total += counts[i];
        names[i] += " (" + GFIntToCharString(counts[i]) + ")";
    }
    return total;
}
}
