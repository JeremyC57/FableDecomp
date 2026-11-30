# NF511 P6 (2026-11-29): 0x0049E740 CWorld::DeleteCheckPointSave reads the CDriveManager datum through PClass

The checks are in `2026-11-29_landing_nf511_l1/README.md`.

- **The change:** the stand-in `extern CCountedPointer<CDriveManager> g_DriveManager` is replaced by
  `engine/CTBaseSingletonNoDefaultAlloc.h`. The row reads the datum through `CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get()`.
- **Leaf:** the partial Leaf is completed to `?DeleteCheckPointSave@CWorld_Methods@@SIXXZ`, and the self is unchanged. The respell to
  CWorld is F511-1 (NF512).
- **datum_witnesses:** one line; `row_sha1` equals NF511's.
- **Table:** no change. The table never recorded this row's binding, so 0x013CAA28 stays at 2 spellings. The binders of
  `g_DriveManager` drop to 0x009A60D0 alone.
