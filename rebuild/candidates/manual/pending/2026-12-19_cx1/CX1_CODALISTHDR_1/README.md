# CX1_CODALISTHDR_1: guarded, default-off GameCODA SDK list opt-ins on the shared CCodaObject / CCodaContext headers (CCodaObject::Insert / Remove / GetNext, the eight CCodaObjectList members)

CX1 link-first hand kit (header-only kit (no rows), prerequisite of CX1_CODALIST_1, as CX1_CODAQHDR_1 was of CX1_CODAQ_1: CODALIST_1's thin rows 0x00C33100 / 0x01215040 include 0x00C3DDE0's source, which the header step cannot compile against HEAD headers). Hand-assembled from CX1_CODALIST_1's hdr.patch (`logs/edits.patch`). Built at 5320e9a488. Gated at 5320e9a488: `KIT_CX1_CODALISTHDR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (0).** .

**Headers.** Two guarded, add-only opt-ins (default off; no includer defines either macro):
- engine/CCodaObject.h FABLE_RETAIL_CCODAOBJECT_LINKS: the GameCODA SDK 2.10 list-link members `void Insert(CCodaObject* pPrev, CCodaObject* pNext);` and `void Remove();` (CODAApi.lib Object.obj ?Insert@CCodaObject@@QAEXPAV1@0@Z / ?Remove@CCodaObject@@QAEXXZ, byte-identical to retail 0x00C4CED0 / 0x00C4CEF0), and the SDK's public inline GetNext (CodeView ?GetNext@CCodaObject@@QBEPAV1@XZ) unless the PROCESS / COMMIT profiles already declare it.
- engine/CCodaContext.h FABLE_RETAIL_CCODAOBJECTLIST_API: the eight CCodaObjectList members CreateStatic / Release / GetFree / Add / Remove / AddFree / RemoveFree / RemoveFreeObject (CODAApi.lib ObjectList.obj spellings, byte-identical to retail 0x00C3C8C0..0x00C3CA50), skipping those the CREATE3D / PASS22_CCODACONTEXT_CREATE profiles declare. Under this macro only, the header does not emit its empty `class CCodaObject : public CCodaObjectBase { };` stand-in (the row includes engine/CCodaObject.h) and CCodaContext takes the native CCodaObjectBase base the SETERROR / PASS22 profiles already use. Both conditions are extended by `defined(FABLE_RETAIL_CCODAOBJECTLIST_API)` only.

**No rows.** The proof is step 4b: every includer of the two headers is equivalent (0 differ). CX1_CODALIST_1 then puts the ten list primitives and three binders on the opt-ins with no header change of its own.

**Link items cleared (0).** none (prerequisite of CX1_CODALIST_1).

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: guarded, default-off GameCODA SDK list opt-ins on the shared CCodaObject / CCodaContext headers (CCodaObject::Insert / Remove / GetNext and the eight CCodaObjectList members), 0 rows, 0 tracker moves (CX1 kit CX1_CODALISTHDR_1)`
- Body: `Two guarded, default-off opt-ins declare the GameCODA SDK 2.10 object-list API that CX1_CODALIST_1's rows define and call: CCodaObject::Insert / Remove and the inline GetNext on engine/CCodaObject.h, and the eight CCodaObjectList members on engine/CCodaContext.h; no includer's object changes. Built at 5320e9a488: 0 moves expected (none).`
