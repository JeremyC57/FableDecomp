#ifndef FABLE_ENGINE_ACTION_EVENTS_H
#define FABLE_ENGINE_ACTION_EVENTS_H
// Original Ego_r class records and native RTTI vtables 0125c0d8 through 0125c1a0.
// Layout: the base is 20 bytes; native allocation sizes agree with every derived field.
#include "engine/CBaseClass.h"
#include "fable_string.h"
class CCreatureActionBase;class CThingCreatureBase;class CGameCameraManager;
enum EQuakeStrength {QUAKE_STRENGTH_WEAK=0, QUAKE_STRENGTH_MEDIUM=1, QUAKE_STRENGTH_STRONG=2, QUAKE_STRENGTH_MADNESS=3};
enum EQuakeLength {QUAKE_LENGTH_SHORT=0, QUAKE_LENGTH_MEDIUM=1, QUAKE_LENGTH_LONG=2, QUAKE_LENGTH_CONTINUOUS=3};
namespace NCreatureAction {
class CActionEventBase:public CBaseClass {
public:
 virtual void Dispatch(CCreatureActionBase&)=0;
 virtual CCharString GetHook()const=0;
 virtual CActionEventBase* Alloc(long,CThingCreatureBase&,CGameCameraManager&)const=0;
 virtual bool SetDataFromString(const CCharString&)=0;
protected:
 CActionEventBase():Finished(false){}
#ifdef FABLE_RETAIL_ACTION_EVENTS_CLASS_BODIES
 // Opt-in (row 0x006932B0 CCreatureActionBase::RegisterActionEventTypes): the bodies that the classes hold. FableWin.pdb has these constructors, GetHook and
 // Alloc behind their first user, that function (numbers 16 to 61 of creature_action_base.obj); its object writes them all.
 CActionEventBase(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera):Finished(false),ActivationFrame(activationFrame),PThing(&thing),PCameraManager(&camera){}
#endif
#if defined(FABLE_RETAIL_ACTION_EVENT_SHOT_PASS30) || defined(FABLE_RETAIL_ACTION_EVENT_PARTICLE_PASS32)
 // FableWin 0x02837100 and the inlined +0x0C receiver in Dispatch.
 CThingCreatureBase& GetThing() { return *PThing; }
#endif
private:
 bool Finished;long ActivationFrame;CThingCreatureBase*PThing;CGameCameraManager*PCameraManager;
};
class CActionEventTriggerParticle:public CActionEventBase {
public:
 CActionEventTriggerParticle(){}
 virtual void Dispatch(CCreatureActionBase&);
#ifdef FABLE_RETAIL_ACTION_EVENTS_CLASS_BODIES
 CActionEventTriggerParticle(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera):CActionEventBase(activationFrame,thing,camera){ DropRatherThanAttach=false; }
 virtual CCharString GetHook()const{return CCharString("PARTICLE",-1);}
 virtual CActionEventBase* Alloc(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera)const{return new CActionEventTriggerParticle(activationFrame,thing,camera);}
#else
 virtual CCharString GetHook()const;
 virtual CActionEventBase* Alloc(long,CThingCreatureBase&,CGameCameraManager&)const;
#endif
protected:
 virtual bool SetDataFromString(const CCharString&);
private:
 long AttachmentFlags; // +20
 CCharString AttachmentObject; // +24
 CCharString EffectName; // +28
 bool Weapon; // +32
 bool DropRatherThanAttach; // +33
};
class CActionEventCameraShake:public CActionEventBase {
public:
 CActionEventCameraShake(){}
 virtual void Dispatch(CCreatureActionBase&);
#ifdef FABLE_RETAIL_ACTION_EVENTS_CLASS_BODIES
 CActionEventCameraShake(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera):CActionEventBase(activationFrame,thing,camera){ Global=false; }
 virtual CCharString GetHook()const{return CCharString("RUMBLE",-1);}
 virtual CActionEventBase* Alloc(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera)const{return new CActionEventCameraShake(activationFrame,thing,camera);}
#else
 virtual CCharString GetHook()const;
 virtual CActionEventBase* Alloc(long,CThingCreatureBase&,CGameCameraManager&)const;
#endif
protected:
 virtual bool SetDataFromString(const CCharString&);
private:
 EQuakeStrength Strength; // +20
 EQuakeLength Length; // +24
 bool Global; // +28
};
class CActionEventSound:public CActionEventBase {
public:
 CActionEventSound(){}
 virtual void Dispatch(CCreatureActionBase&);
#ifdef FABLE_RETAIL_ACTION_EVENTS_CLASS_BODIES
 CActionEventSound(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera):CActionEventBase(activationFrame,thing,camera){ }
 virtual CCharString GetHook()const{return CCharString("SOUND",-1);}
 virtual CActionEventBase* Alloc(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera)const{return new CActionEventSound(activationFrame,thing,camera);}
#else
 virtual CCharString GetHook()const;
 virtual CActionEventBase* Alloc(long,CThingCreatureBase&,CGameCameraManager&)const;
#endif
protected:
 virtual bool SetDataFromString(const CCharString&);
private:
};
class CActionEventShot:public CActionEventBase {
public:
 CActionEventShot(){}
 virtual void Dispatch(CCreatureActionBase&);
#ifdef FABLE_RETAIL_ACTION_EVENTS_CLASS_BODIES
 CActionEventShot(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera):CActionEventBase(activationFrame,thing,camera){ }
 virtual CCharString GetHook()const{return CCharString("SHOT",-1);}
 virtual CActionEventBase* Alloc(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera)const{return new CActionEventShot(activationFrame,thing,camera);}
#else
 virtual CCharString GetHook()const;
 virtual CActionEventBase* Alloc(long,CThingCreatureBase&,CGameCameraManager&)const;
#endif
protected:
 virtual bool SetDataFromString(const CCharString&);
private:
};
class CActionEventExplosion:public CActionEventBase {
public:
 CActionEventExplosion(){}
 virtual void Dispatch(CCreatureActionBase&);
#ifdef FABLE_RETAIL_ACTION_EVENTS_CLASS_BODIES
 CActionEventExplosion(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera):CActionEventBase(activationFrame,thing,camera){ ExplosionDefIndex=-1; Dummy=false; UseActionHelper=false; }
 virtual CCharString GetHook()const{return CCharString("EXPLOSION",-1);}
 virtual CActionEventBase* Alloc(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera)const{return new CActionEventExplosion(activationFrame,thing,camera);}
#else
 virtual CCharString GetHook()const;
 virtual CActionEventBase* Alloc(long,CThingCreatureBase&,CGameCameraManager&)const;
#endif
protected:
 virtual bool SetDataFromString(const CCharString&);
private:
 CCharString AttachmentObject; // +20
 long ExplosionDefIndex; // +24
 bool Dummy; // +28
 bool UseActionHelper; // +29
};
class CActionEventAddObject:public CActionEventBase {
public:
 CActionEventAddObject(){}
 virtual void Dispatch(CCreatureActionBase&);
#ifdef FABLE_RETAIL_ACTION_EVENTS_CLASS_BODIES
 CActionEventAddObject(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera):CActionEventBase(activationFrame,thing,camera){ DestroyOnExit=false; }
 virtual CCharString GetHook()const{return CCharString("CARRYTHINGADD",-1);}
 virtual CActionEventBase* Alloc(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera)const{return new CActionEventAddObject(activationFrame,thing,camera);}
#else
 virtual CCharString GetHook()const;
 virtual CActionEventBase* Alloc(long,CThingCreatureBase&,CGameCameraManager&)const;
#endif
protected:
 virtual bool SetDataFromString(const CCharString&);
private:
 CCharString Object; // +20
 CCharString Hand; // +24
 bool DestroyOnExit; // +28
};
class CActionEventRemoveObject:public CActionEventBase {
public:
 CActionEventRemoveObject(){}
 virtual void Dispatch(CCreatureActionBase&);
#ifdef FABLE_RETAIL_ACTION_EVENTS_CLASS_BODIES
 CActionEventRemoveObject(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera):CActionEventBase(activationFrame,thing,camera){ }
 virtual CCharString GetHook()const{return CCharString("CARRYTHINGREMOVE",-1);}
 virtual CActionEventBase* Alloc(long activationFrame,CThingCreatureBase& thing,CGameCameraManager& camera)const{return new CActionEventRemoveObject(activationFrame,thing,camera);}
#else
 virtual CCharString GetHook()const;
 virtual CActionEventBase* Alloc(long,CThingCreatureBase&,CGameCameraManager&)const;
#endif
protected:
 virtual bool SetDataFromString(const CCharString&);
private:
 CCharString Hand; // +20
};
}
#endif
