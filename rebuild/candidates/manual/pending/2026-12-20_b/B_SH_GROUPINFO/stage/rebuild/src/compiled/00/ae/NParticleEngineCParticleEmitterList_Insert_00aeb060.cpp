// NParticleEngine::CParticleEmitterList::Insert(CCountedPointer<NParticleEngine::CParticleEmitter>& emitter) -- add an emitter to the active list by priority: an empty list just takes it; otherwise dead emitters met on the way are erased and the new one goes in front of the first lower-priority emitter; at the end it is appended only while the list is under its maximum; returns whether it was added
// Leaf: ?Insert@CParticleEmitterList@NParticleEngine@@QAE_NAAV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEB060, 301 bytes, thiscall `ret 4`.
// Identity: Ego_r.pdb / FableWin.pdb ?Insert@CParticleEmitterList@NParticleEngine@@QAE_NAAV?$CCountedPointer@VCParticleEmitter@
//   NParticleEngine@@@@@Z (public, NON-const reference; the other Insert is the private (list&, const&, long) at 0x00AEB190, landed).
//   The bound ?Insert@CParticleEmitterList@@QAE_NAAUCEmitterPointer@@@Z is a descriptive stand-in (NAME_FIXES.tsv).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the STLport node allocator), operator delete 0x00BFE9BC (CCountedPointer's count
//   block), and the out-of-line COMDATs of std::list<CCountedPointer<NParticleEngine::CParticleEmitter> >: push_back 0x00AEC780,
//   push_front 0x00AEC740 and insert(iterator, const value_type&) 0x00AEC6F0 (iterator by value, result by hidden pointer; the
//   landed 0x00AEC6F0 names it list<CCountedPointer<CSpawnedFuncBase> >::insert -- its only caller is this row: NAME_FIXES.tsv).
// Layout: CParticleEmitterList as Ego_r.pdb (Active = STLport list, one word; MaxActiveEmitters +4); CCountedPointer from the
//   shared engine/CCountedPointer.h; CParticleEmitter is the local retail model of the landed siblings 0x00AEB190 / FindVisible
//   0x00AEB2D0 (Priority:3 / Dead in the ushort bit-field word at +0x40; engine/CParticleEmitter.h flattens that word -- header
//   debt), with the Ego_d.pdb inline IsDead() const.
// Shape (what matched): the STLport 4.6 list of the landed sibling 0x00AEB190 with two levers. (1) size() is STLport's
//   `distance(begin(), end())` whose input-iterator __distance copies the first iterator (`_InputIterator __it(__first)`): retail
//   compares the begin pointer before copying it into the loop register (`cmp esi,edi ; mov eax,esi`); a raw node loop copies
//   first. (2) the insert position is `--it; Active.insert(it, emitter);` (the walk pointer itself steps back, `mov esi,[esi+4]`,
//   then the by-value iterator is built in the argument slot); building iterator(it->_M_prev) loads into ecx. The first push_back
//   is expanded inline, the last one calls the COMDAT (VC7.1's own per-site choice); erase inlines CCountedPointer's destructor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_CREATE2D
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CPARTICLEEMITTER_GETPRIORITY
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_CPARTICLEEMITTERLIST_INSERT
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_CREATE2D
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_CREATEEMITTERS
#define FABLE_RETAIL_CPARTICLEEMITTER_SHOULDSPAWN
#define FABLE_RETAIL_CPARTICLEEMITTER_INTERPOLATETO
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_CPARTICLEEMITTERDATABASE_GETEMITTERTEMPLATE
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/C3DOrientationInterpolator.h"
#include "engine/C3DPositionInterpolator.h"
#include "engine/CCountedPointer.h"
#include "engine/CParticleEmitter.h"
#include "engine/CParticleEmitterManager.h"
#include "engine/CParticleEmitterDatabase.h"
namespace NParticleEngine {
extern CCountedPointer<CParticleEmitterDatabase> PEmitterDatabase;      // 0x013D2E14 (the name the landed Initialise 0x00AEBE20 binds)
}

// The real body of CParticleEmitterList::Insert (landed 0x00AEB060, NParticleEngineCParticleEmitterList_Insert_00aeb060.cpp), ported
// onto engine/CParticleEmitterList.h and the shared STLport list: out of line in this TU as in retail (0x00AEB060 precedes the row in
// the same object), so VC7.1 sees that it keeps neither the counted pointer's address nor its block.
#pragma auto_inline(off)
bool NParticleEngine::CParticleEmitterList::Insert(CCountedPointer<CParticleEmitter>& emitter)
{
    if (Active.size() == 0) {
        Active.push_back(emitter);
        return true;
    }
    for (std::list<CCountedPointer<CParticleEmitter> >::iterator it = Active.begin(); it != Active.end(); ) {
        if ((*it)->IsDead())
            it = Active.erase(it);
        else {
            if ((*it)->GetPriority() < emitter->GetPriority()) {
                if (it == Active.begin()) {
                    Active.push_front(emitter);
                    return true;
                }
                --it;
                Active.insert(it, emitter);
                return true;
            }
            ++it;
        }
    }
    if ((long)Active.size() < MaxActiveEmitters) {
        Active.push_back(emitter);
        return true;
    }
    return false;
}
#pragma auto_inline(on)

NParticleEngine::CParticleEmitter* NParticleEngine::CParticleEmitterManager::CreateInterpolatedEmitter(const CParticleEmitter* from,
    const CParticleEmitter* to, float interpolate, const C3DVector& position, const CRightHandedSet& orientation)
{
    CParticleEmitter* result = 0;
    if (from && from->ShouldSpawn(position) && to && to->ShouldSpawn(position)) {
        CCountedPointer<CParticleEmitter> emitter(from->DatabaseClone());
        if (ActiveEmitters.Insert(emitter)) {
            emitter->InterpolateTo(*to, interpolate);
            emitter->SetPosition(C3DPositionInterpolator(position, position));
            emitter->SetOrientation(C3DOrientationInterpolator(orientation, orientation));
            result = emitter.Get();
        }
    }
    return result;
}

NParticleEngine::CParticleEmitter* NParticleEngine::CParticleEmitterManager::CreateEmitter(long handle, const C3DVector& position,
    bool start, const CRightHandedSet& orientation)
{
    CParticleEmitter* emitter_template = PEmitterDatabase->GetEmitterTemplate(handle, start);
    CParticleEmitter* result = 0;
    if (emitter_template && emitter_template->ShouldSpawn(position) && !emitter_template->Is2DEmitter()) {
        CCountedPointer<CParticleEmitter> emitter(emitter_template->DatabaseClone());
        if (ActiveEmitters.Insert(emitter)) {
            emitter->SetPosition(C3DPositionInterpolator(position, position));
            emitter->SetOrientation(C3DOrientationInterpolator(orientation, orientation));
            result = emitter.Get();
        }
    }
    return result;
}

NParticleEngine::CParticleEmitter* NParticleEngine::CParticleEmitterManager::Create2DEmitter(long handle, const C2DVector& position,
    EEngine2DLayer layer, bool start, const CRightHandedSet& orientation)
{
    CParticleEmitter* emitter_template = PEmitterDatabase->GetEmitterTemplate(handle, start);
    CParticleEmitter* result = 0;
    if (emitter_template && emitter_template->Is2DEmitter()) {
        CCountedPointer<CParticleEmitter> emitter(emitter_template->DatabaseClone());
        if (ActiveEmitters.Insert(emitter)) {
            result = emitter.Get();
            result->Set2DPosition(position, layer);
            result->SetOrientation(C3DOrientationInterpolator(orientation, orientation));
        }
    }
    return result;
}