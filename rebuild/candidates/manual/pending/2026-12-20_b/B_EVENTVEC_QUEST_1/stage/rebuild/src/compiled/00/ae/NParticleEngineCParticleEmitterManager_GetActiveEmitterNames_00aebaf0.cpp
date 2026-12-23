// NParticleEngine::CParticleEmitterManager::GetActiveEmitterNames(vector<CCharString>& names) -- collect the distinct names of the live emitters with a count each, append " (n)"-style counts to the names, and return the total number of live emitters
// Leaf: ?GetActiveEmitterNames@CParticleEmitterManager@NParticleEngine@@QBEJAAV?$CArray@VCCharString@@@@@Z
// Naming wave 27 (family vl2, DECISIONS_W26 D6): GetActiveEmitterNames is const and takes a CArray<CCharString>& (Ego_r.pdb /
//   FableWin.pdb), CArray<T> over the STLport vector template whose __false_type grow-insert 0x00433530 takes the established
//   spelling. Was a non-const member over a CCharStringVector stand-in (?_M_insert_overflow@CCharStringVector@@..K_N).
// Naming wave 26 (family vlong): the vector is STLport 4.6 std::vector<long, allocator<long> >; its grow-insert 0x00440990 is the
//   protected ?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z (size_type unsigned int; the
//   own row's spelling, c689 queue). Was CLongVector::InsertGrow(..., const SScalarTag&, unsigned long, bool).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEBAF0, 0x192 bytes (padded to 416), `ret 4`.
// Callees: SGI __find for CCharString ranges 0x004B8E40 (__fastcall, random-access tag), CCharString copy 0x0099EC30,
//   vector<CCharString>::_M_insert_overflow 0x00433530, vector<long> insert-grow 0x00440990, GFIntToCharString 0x0099F830,
//   operator+(const char*, const CCharString&) 0x0099F690, operator+(const CCharString&, const char*) 0x0099F600 (all
//   __fastcall with the hidden result in ecx), CCharString::operator+= 0x0099F0A0, ~CCharString 0x0099EAE0, free 0x00BFEA14.
// Layout: local model: the manager's emitter list (STLport list<CParticleEmitter*>, node pointer at +0); the emitter's
//   dead bit is bit 5 of the byte at +0x40 and its name the CCharString at +0x140.
// Shape: STLport inline push_back on both vectors (the landed CVTalentlessBardScript::ProcessSongsMarriage 0x00EDABA0
//   CCharString body and the PushBackConstant 0x00BBAC20 long body); the find tag and the pushed count live in the dead
//   argument slot. The three template callees (__find, both vector grow paths) are instantiations of this TU, so they are
//   defined here noinline: the find body is a counted loop that, like the real SGI __find, clobbers edx (the caller then
//   keeps `last` in esi), and the visible grow bodies give retail's 0x14 frame (this and the list iterator spilled).
//   find/end/begin are read straight from the vector (no first/last locals) and names[i] is STLport's *(begin() + i).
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
CCharString __fastcall GFIntToCharString(long value);                           // 0x0099F830
CCharString __fastcall operator+(const char* left, const CCharString& right);   // 0x0099F690
CCharString __fastcall operator+(const CCharString& left, const char* right);   // 0x0099F600
namespace NParticleEngine {
class CParticleEmitter { public:
    unsigned char _pad00[0x40];
    unsigned short Priority : 3;                        // +0x40
    unsigned short IsScreenDisplacement : 1;
    unsigned short ReadZBuffer : 1;
    unsigned short Dead : 1;                            // +0x40 bit 5
    unsigned short _bits6 : 10;
    unsigned char _pad42[0x140 - 0x42];
    CCharString   Name;                                 // +0x140
};
struct SEmitterNode {
    SEmitterNode*     _M_next;
    SEmitterNode*     _M_prev;
    CParticleEmitter* _M_data;
};
class CParticleEmitterManager { public:
    SEmitterNode* Emitters;                             // +0x00 list<CParticleEmitter*> node
    long GetActiveEmitterNames(CArray<CCharString>& names) const;   // const, CArray<CCharString> (Ego_r.pdb / FableWin.pdb)
};
long CParticleEmitterManager::GetActiveEmitterNames(CArray<CCharString>& names) const
{
    std::vector<long> counts;
    for (SEmitterNode* it = Emitters->_M_next; it != Emitters; it = it->_M_next) {
        CParticleEmitter* emitter = it->_M_data;
        if (emitter && !(bool)emitter->Dead) {
            CArray<CCharString>::iterator found = std::find(names.begin(), names.end(), emitter->Name);
            if (found == names.end()) {
                names.push_back(emitter->Name);
                counts.push_back(1);
            } else
                ++counts[found - names.begin()];
        }
    }
    long total = 0;
    for (unsigned long i = 0; i < names.size(); ++i) {
        total += counts[i];
        names[i] += " (" + GFIntToCharString(counts[i]) + ")";
    }
    return total;
}
}