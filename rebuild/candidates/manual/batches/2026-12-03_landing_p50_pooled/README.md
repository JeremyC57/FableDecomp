# park50 continuation landing (2026-12-03): the CPooledResource co-rows of 0x00C12E50 onto the libpk headers

Hand-back: `pending/2026-12-03_park50_continuation/pooled/` (porter P50STREAM, unit `UNITS/pooled`). Severable from the new row
0x00C12E50, which binds these header spellings when it lands.

## Rows

- 0x00C266E0 `CPooledResource::CPooledResource` (was the stand-in `CNavigationTask_012b3fdc`), 0x00C26550 `CPooledResource::~CPooledResource`
  (was the placeholder `??1T`), 0x00C265B0 `CPooledResource::Release` (manager type now `CSoundEventManager`, as the header declares).
  Row-local models dropped for libpk/CPooledResource.h, libpk/CPKVoiceParams.h, libpk/CSoundEventManager.h and
  libpk/CHandleBasedMemoryPool_012b4098.h. Three add-only opt-ins: `FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50`,
  `FABLE_RETAIL_CPOOLEDRESOURCE_ISACTIVE_P50`, `FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50` (no landed includer changes: OBJ EQUAL x25).
- Names: libpk light descriptive names (owner vendor rule 2026-11-04/11-12), basis `style`, registered in descriptive_names.tsv.
  Vtable 0x012B3FDC respelled `??_7CPooledResource@@6B@`.
- Coordinator confirms RT-1: the `CHandleBasedMemoryPool_012b4098` spellings are the owner's 2026-10-31 decision, not stand-ins.
  Debt kept (DEBT.tsv in the hand-back): 0x00C203A0 stand-in (respell already queued); 0x00C265B0 split v binder 0x00C267E0 (2 -> 2,
  follow-up F-P50STREAM-1: port 0x00C267E0 onto the libpk headers).

## Gates

lander 3 landed, 0 held; tracker exactly 00c266e0 standin -> agree_descriptive, 00c26550 split_unknown -> agree_descriptive, 012b3fdc
standin -> agree_std; pk 0 leaf-referenced NEQ (one NOADDR n/n pick-any inline `??0CPKVoiceParams`); witness 3 of 3 rows, control 2 of 2.
The hand-back carried no `head/payload.json`, so land_check pre crashed inside its stale stage without a STOPPED line; the coordinator
ran the stale stage at HEAD by hand (stash, stage_stale: orig equals HEAD, 6 files; pk heads captured) before pk and witness.
