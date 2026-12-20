// Retail opt-in (Codex pass20): SDK CodeView and native00c3d470; PROCESS branch only, default preserved.
#ifndef FABLE_CCODAOBJECT_H
#define FABLE_CCODAOBJECT_H
#include "engine/CCodaObjectBase.h"
// Layout: SDK release CCodaObject has the vptr plus two links, 12 bytes.
// Native CCodaSource m_ffCaps+0c, queue+54 and buffer+78 confirm it.
class CCodaObject:public CCodaObjectBase {
public:
#ifdef FABLE_RETAIL_CCODAOBJECT_CTOR
 // Retail opt-in (NFB24 run objctor, row 0x00C4CF20): the SDK 2.10 out-of-line constructor ??0CCodaObject@@QAE@XZ (native 0x00C4CF20, byte-identical to the SDK Object.obj COMDAT; eight retail call sites). Add-only: the default branch declares none..
 CCodaObject();
#endif
 virtual ~CCodaObject();
#if !defined(FABLE_RETAIL_CCODACONTEXT_PROCESS) && !defined(FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS) && !defined(FABLE_RETAIL_PASS22_CCODA3D_CREATE) && !defined(FABLE_RETAIL_CCODAOBJECT_CTOR)
 // (FABLE_RETAIL_CCODAOBJECT_CTOR, NFB24 run objctor: retail vftable 0x012B8778 has the destructor slot only, so a translation unit that
 //  emits a derived vftable must not see the nine stand-in slots.)
 virtual bool IsBuffer()const;
 virtual bool IsContext()const;
 virtual bool IsCreated()const;
 virtual bool IsEnvironment()const;
 virtual bool IsEAX()const;
 virtual bool IsListener()const;
 virtual bool IsSource()const;
 virtual bool IsReverb()const;
 virtual bool IsVoice()const;
#elif defined(FABLE_RETAIL_CCODACONTEXT_PROCESS)
 CCodaObject* GetNext()const{return m_pNext;}
#endif
#ifdef FABLE_RETAIL_CCODAOBJECT_LINKS
 // Retail opt-in (CX1_CODALIST_1; add-only, default off): the SDK 2.10 list-link members ?Insert@CCodaObject@@QAEXPAV1@0@Z
 // (0x00C4CED0) and ?Remove@CCodaObject@@QAEXXZ (0x00C4CEF0), byte-identical to CODAApi.lib Object.obj, and the public inline
 // GetNext (CodeView ?GetNext@CCodaObject@@QBEPAV1@XZ) that CCodaObjectList's members read.
 void Insert(CCodaObject* pPrev, CCodaObject* pNext);
 void Remove();
#if !defined(FABLE_RETAIL_CCODACONTEXT_PROCESS) && !defined(FABLE_RETAIL_CCODA3DSOURCE_COMMIT)
 CCodaObject* GetNext()const{return m_pNext;}
#endif
#endif
#if defined(FABLE_RETAIL_CCODA3DSOURCE_COMMIT) && !defined(FABLE_RETAIL_CCODACONTEXT_PROCESS)
 // Retail opt-in (hand3c, row 0x00C41FB0 CCoda3DSource::Commit): SDK 2.10 CodeView ?GetNext@CCodaObject@@QBEPAV1@XZ (Dbg COMDAT:
 // return m_pNext); the same body as the PROCESS branch above.
 CCodaObject* GetNext()const{return m_pNext;}
#endif
private:CCodaObject* m_pPrev;CCodaObject* m_pNext;
};
#endif
