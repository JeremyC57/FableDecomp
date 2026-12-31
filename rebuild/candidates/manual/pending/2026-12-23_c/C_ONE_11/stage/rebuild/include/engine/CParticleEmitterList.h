#ifndef FABLE_ENGINE_CPARTICLEEMITTERLIST_H
#define FABLE_ENGINE_CPARTICLEEMITTERLIST_H
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
// Layout: both original PDB type records and donor Update02F3F4C0;
// native B0DC20 member accesses use the original retail container sizes.
#ifdef FABLE_RETAIL_EMITTER_MANAGER_PREPARE_PASS32
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CParticleEmitter.h"
#endif
namespace NParticleEngine {
class CParticleEmitter;
class CParticleEmitterList {
#ifdef FABLE_RETAIL_CPARTICLEEMITTERLIST_INSERT
public:
 // Opt-in (chunk Q28, row 0x00AEB790): Ego_r.pdb / FableWin.pdb
 // ?Insert@CParticleEmitterList@NParticleEngine@@QAE_NAAV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@Z (0x00AEB060).
 bool Insert(CCountedPointer<CParticleEmitter>& emitter);              // 0x00AEB060
#endif
#ifdef FABLE_RETAIL_EMITTER_MANAGER_PREPARE_PASS32
public:
 typedef std::list<CCountedPointer<CParticleEmitter> > EmitterList;
 EmitterList::iterator Begin() { return Active.begin(); }
 EmitterList::iterator End() { return Active.end(); }
 EmitterList::iterator Erase(EmitterList::iterator it) { return Active.erase(it); }
private:
 bool Insert(EmitterList&, const CCountedPointer<CParticleEmitter>&,long);
public:
 void FindVisible(EmitterList& visible,long maxCount,const ::CEnginePrimitivePrepareInfo& info);
#endif
private:std::list<CCountedPointer<CParticleEmitter> > Active;long MaxActiveEmitters;
};
#ifdef FABLE_RETAIL_EMITTER_MANAGER_PREPARE_PASS32
#ifndef FABLE_RETAIL_EMITTER_LIST_INSERT_DECL_ONLY
inline bool CParticleEmitterList::Insert(std::list<CCountedPointer<CParticleEmitter> >& visible,
                                  const CCountedPointer<CParticleEmitter>& emitter, long maxCount)
{
    std::list<CCountedPointer<CParticleEmitter> >::iterator it = visible.begin();
    long count = visible.size();
    float distance = emitter->GetDistanceToCam();
    int priority = emitter->GetPriority();
    if (count == 0 || (*it)->GetPriority() < priority ||
        ((*it)->GetPriority() == priority && (*it)->GetDistanceToCam() > distance)) {
        visible.push_front(emitter);
        return true;
    }
    for (++it; it != visible.end(); ++it) {
        if ((*it)->GetPriority() < priority || ((*it)->GetPriority() == priority && (*it)->GetDistanceToCam() > distance)) {
            --it;
            visible.insert(it, emitter);
            return true;
        }
    }
    if (count < maxCount) {
        visible.push_back(emitter);
        return true;
    }
    return false;
}
#endif
#ifndef FABLE_RETAIL_EMITTER_LIST_FIND_VISIBLE_OWNER_PASS32
inline
#endif
void CParticleEmitterList::FindVisible(EmitterList& visible,long maxCount,const CEnginePrimitivePrepareInfo& info)
{
    float time = info.Interpolate.Current.WFInterpolate;
    float bulletTime = info.Interpolate.BulletTimeCurrent.WFInterpolate;
    EmitterList::iterator it = Begin();
    while (it != End()) {
        CCountedPointer<CParticleEmitter>& entry = *it;
        CParticleEmitter* emitter = entry.Get();
        if (emitter->IsDead()) {
            it = Erase(it);
        } else if (emitter->IsInitialised()) {
            bool isVisible;
            if (emitter->GetAlwaysUpdate())
                isVisible = emitter->IsVisible(time,info);
            else
                isVisible = emitter->IsVisible(bulletTime,info);
            if (isVisible && Insert(visible, entry, maxCount)) {
                while (visible.size() > static_cast<unsigned long>(maxCount)) {
                    visible.back()->ClearAll(info.Engine);
                    visible.pop_back();
                }
                ++it;
            } else if (!entry->IsContinuous() && entry->CanDieIfOffsceen()) {
                entry->Kill();
                it = Erase(it);
            } else {
                entry->ClearAll(info.Engine);
                ++it;
            }
        } else {
            emitter->Initialise(info.Engine);
            ++it;
        }
    }
}
#endif
}
FABLE_STATIC_ASSERT_AT(19, sizeof(NParticleEngine::CParticleEmitterList)==8);
#endif
