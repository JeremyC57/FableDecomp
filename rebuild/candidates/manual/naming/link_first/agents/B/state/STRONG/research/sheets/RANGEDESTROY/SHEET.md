# RANGEDESTROY: five range destroys: __destroy_aux<T*> (size) and _Destroy<T*> (speed)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 004dbe73 ??$__destroy_aux@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@std@@YIXPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@0@0ABU__false_type@0@@Z. Element: 007890C7 (vector::_M_clear) calls it and is itself called only by landed 007893AE _M_insert_overflow of vector<pair<CIntelligentPointer<CThing>,long> >; stride 12, one ~CBaseIntelligentPointer per element (read). Its size neighbour 004DBE58 is the CTargetPoint instance.
- 00594697 ??$__destroy_aux@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@@std@@YIXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@0ABU__false_type@0@@Z. Element: it calls landed ~pair 005930F3 of exactly this pair; its callers are ~vector 00594BE8 and _M_clear 00594C10 of the same vector (read).
- 00cd3625 void __fastcall std::__destroy_aux<struct CScreenFilterSThingByPass *>(struct CScreenFilterSThingByPass *, struct CScreenFilterSThingByPass *, struct std::__false_type const &). Element: 00CD3D0B (_M_clear) is called by landed 00CD3DCD _M_insert_overflow of vector<CScreenFilterSThingByPass>; stride 16, ~CScriptThing 004AA840 per element (read).
- 006c3510 void __fastcall std::_Destroy<class C3DSkeletalBoneMorph *>(class C3DSkeletalBoneMorph *, class C3DSkeletalBoneMorph *). Name already bound by landed 00A46790, its only caller (read).
- 006e2200 ??$_Destroy@PAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@std@@@std@@YIXPAU?$pair@KV?$CParticleUpdateParamDesc@KK@NParticleEngine@@@0@0@Z. Name already bound by landed 006E22F0, its only caller; landed 00414E00 and 009F6720 have the same spelling form (read).
- 00cd2725 void __fastcall std::__destroy_aux<class CScriptGameResourceObjectScriptedThingBase *>(class CScriptGameResourceObjectScriptedThingBase *, class CScriptGameResourceObjectScriptedThingBase *, struct std::__false_type const &). Right at HEAD; landed 00CD319B and 00CD3228 bind it (read). Only the binder 00CD325F is wrong.
- 004e366b void __fastcall std::__destroy_aux<class NCreatureHitNotification::CFlash *>(class NCreatureHitNotification::CFlash *, class NCreatureHitNotification::CFlash *, struct std::__false_type const &). Self spelling right (read); nothing binds it wrongly.
## Rows to edit (5; symbols, drafts and opt-ins: rows.tsv)
- 004dbe73 (home): explicit instantiation of the shared __destroy_aux (draft in src/, form of landed 004DBE58 and 004DA5A1); strong -> pick-any
- 00594697 (home): explicit instantiation of the shared __destroy_aux (draft in src/, form of landed 004DBE58; types as landed 005930F3); strong -> pick-any
- 00cd3625 (home): explicit instantiation of the shared __destroy_aux (draft in src/, form of landed 004DBE58; headers as landed 00CD2757); strong -> pick-any
- 006c3510 (home): explicit instantiation of the shared _Destroy(first, last) (draft in src/, form of landed 009F6720; class as landed 0088B610); strong -> pick-any
- 006e2200 (home): name only: the local _Destroy is a template on the element (`template <class _Tp> _Destroy(_Tp*, _Tp*)`); make it STLport's template on the iterator (`template <class _ForwardIter> _Destroy(_ForwardIter, _ForwardIter)`) and instantiate it with the pointer type; `__value_type` replaces _Tp in the trait line
## Settled, do not decide again
- The homes do not wait for their binders: the binders use AutoTinyFinishRead_<addr> names that no row defines, so the alias table maps them to the new selves.
- The three size homes take `#pragma optimize("s", on)` at the head of the row (as 004DBE58), never after the includes at the end.
- 00591B7F holds a 29-byte copy of 00594697 (retail 27): HDR_SIZE_VECDTOR makes its ~vector declaration-only, which removes that copy. Build this sheet with or after HDR_SIZE_VECDTOR.
- A binder of 35 bytes that calls the range destroy and frees is ~vector when an owner destructor calls it, _M_clear when _M_insert_overflow calls it (read from the call sites).
## Read or inferred, other groups
- Read: retail bytes, call sites, landed names. Inferred: the drafts give the bytes; 00594697 needs ~pair to stay a call (005930F3), which it does at /O1 in retail. If c1 expands it, keep the present body and only change the types.

STATUS: READY TO TRY (compile the 4 drafts and 006E2200)
