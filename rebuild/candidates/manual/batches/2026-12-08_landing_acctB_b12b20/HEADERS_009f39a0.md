# Header overlay for row 0x009F39A0 (b1208 run 20, B12B)
Copy of the current rebuild/include/engine/CSurface.h with one add-only section (0 lines removed); pin_asserts.py: pinned 0.

| Header | Opt-in macro | What it adds | Evidence |
|---|---|---|---|
| engine/CSurface.h | `FABLE_RETAIL_CSURFACE_COPYTOMEMORY` | public `void CopyToMemory(const C2DBoxI* dest_area, void* pdest, const C2DBoxI* src_area, long dest_pitch);` (0x009F39A0), declaration only, before the FABLE_RETAIL_CSURFACE_LOCK block. No layout change. | Ego_r.pdb 0x00B476B0 / FableWin.pdb 0x030C7BC0 ?CopyToMemory@CSurface@@QAEXPBVC2DBoxI@@PAX0J@Z; parameter names from FableWin lib_surface.obj S_BPREL32 records. |
