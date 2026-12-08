# 0x00AE2E20 header overlay (B12A run 17)

| header | opt-in | what it adds | evidence | row |
|---|---|---|---|---|
| engine/CArray.h | FABLE_RETAIL_CARRAY_PUSHBACK_FASTPATH | `CArray::push_back` as the inline fast path (construct at finish, else STLport vector::push_back) | Ego_r.pdb ?push_back@?$CArray@K@@QAEXABK@Z (Lionhead's own push_back); retail calls vector<unsigned long>::_M_insert_overflow 0x00464ACE directly at the seed site 0x00AE2F36 and expands the others. Carried from the 2026-11-07 hand849 overlay, re-added to the CURRENT repo header (add-only, default branch unchanged). | 0x00AE2E20 |
