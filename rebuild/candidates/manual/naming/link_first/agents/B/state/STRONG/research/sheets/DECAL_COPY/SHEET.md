# DECAL_COPY: __copy and __copy_backward over pair<pair<long,long>,CEngineTextureDecal>

## Names
- 00bee7b0 ??$__copy@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@PAU12@H@std@@YIPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z. STLport header form; landed 00bef510 binds it. Element: CEngineTextureDecal, Ego_r.pdb.
- 00bee4e0 ??$__copy_backward@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@PAU12@H@std@@YIPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z. STLport header form; landed 00bef2b0 binds it.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00bee7b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DECAL_COPY/src/00bee7b0.cpp): explicit instantiation from the header; the made-up name and the row-local pair, decal and CRetailVector go. Its call then names vector<CCompositeBlendDesc>::operator= (006cade0) rightly.
- 00bee4e0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DECAL_COPY/src/00bee4e0.cpp): the same for the backward copy.

## Settled: do not decide again
- The open finding is 00bee7b0; 00bee4e0 is its twin under the same kind of made-up name and costs nothing more.
- No header edit. Independent of BLEND_ASSIGN: neither row emits a copy of 006cade0.

## Read or inferred
- Drafts only read, NOT compiled. HEAD passes the tag by value, the header by const reference: one unread stack slot either way.

STATUS: READY TO TRY (compile both drafts, compare with 00bef510). Both rows are claimed.
