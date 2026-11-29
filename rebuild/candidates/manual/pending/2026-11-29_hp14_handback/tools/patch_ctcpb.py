#!/usr/bin/env python3
"""patch_ctcpb.py <in.h> <out.h>: HP14 item 1 (F506-2). In the flat (default) branch of engine/CTCPhysicsBase.h, an opt-in
FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS: the class derives from the polymorphic retail CTCBase (slots 0-27, FABLE_RETAIL_CTCBASE from
the includer) and declares CTCPhysicsBase's own retail slot list (the retail branch's declaration text, copied verbatim) in place
of the flat `__vftable` / `sub` / `_pad_0x08` words (CTCBase's vptr, ParentThing, ToBeRemoved / IsInGlobalUpdateTCs + pad); every
field after keeps its offset. Without the macro the preprocessed text is unchanged."""
import sys
L = open(sys.argv[1]).read().split('\n')
i0 = next(i for i, l in enumerate(L) if 'virtual ETCInterfaceType GetInterfaceType() const;' in l)
i1 = next(i for i, l in enumerate(L) if 'virtual ~CTCPhysicsBase();' in l)
lst = ['public:'] + L[i0:i1 + 1]   # GetInterfaceType (public in the retail branch) through the destructor
assert L[i0 - 4].strip() == 'public:' and 'STATTYPE' in L[i0 - 3]
p = next(i for i, l in enumerate(L) if l.startswith('#pragma pack(push, 1)') and i > i1)
assert L[p + 1] == 'class CTCPhysicsBase {' and L[p + 2] == 'public:' and '__vftable' in L[p + 3] and 'long             sub;' in L[p + 4] and '_pad_0x08' in L[p + 5]
pre = ['#ifdef FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS',
 '// HP14 opt-in (F506-2; RHP8-4 / RHP9-6 base first): CTCPhysicsBase\'s retail slot list for rows on this layout view (the CTCPhysicsLight',
 '// / CTCPhysicsControlled virtual-letter rows 0x007232E0, 0x00723320, 0x00723360, 0x00724F80). The base is the polymorphic retail CTCBase',
 '// (engine/CTCBase.h under FABLE_RETAIL_CTCBASE, which the includer defines: slots 0-27, vftable 0x0125BE0C), then the class\'s own',
 '// declarations in the retail branch\'s order and text (slots 28-96 of vftable 0x0125D2C4: 97 slots; GetOffsetVector is slot 28, the',
 '// first one past CTCBase\'s 28). The CTCBase subobject (vptr, ParentThing, ToBeRemoved / IsInGlobalUpdateTCs + pad, 0xc) takes the',
 '// place of the flat `__vftable` / `sub` / `_pad_0x08` words; every later field keeps its offset. Included before the pack push so',
 '// CTCBase keeps its own (natural) layout. Probe proof: evidence/i1 (vtproof).',
 '#ifndef FABLE_RETAIL_CTCBASE',
 '#error "FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS needs FABLE_RETAIL_CTCBASE (the polymorphic CTCBase) defined by the includer"',
 '#endif',
 '#include "engine/CTCBase.h"',
 'class C2DVector;', 'class C3DVector;', 'class CPersistContext;', 'class CPhysicsCollideResponse;', 'class CPhysicsDebugInfo;',
 'class CRightHandedSet;', 'class CTCParamsBase;', 'class CThingPhysicalDebugInfo;', 'class CThingPhysicsMeshInfo;',
 '#endif // FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS']
body = ['#ifdef FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS', 'class CTCPhysicsBase : public CTCBase {'] + lst + ['public:', '#else',
        L[p + 1], L[p + 2], L[p + 3], L[p + 4], L[p + 5], '#endif // FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS']
L = L[:p] + pre + [L[p]] + body + L[p + 6:]
for k, l in enumerate(L):
    if l.startswith('FABLE_STATIC_ASSERT_AT(398, offsetof(CTCPhysicsBase, __vftable)'):
        assert L[k + 1].startswith('FABLE_STATIC_ASSERT_AT(399, offsetof(CTCPhysicsBase, sub)')
        L = L[:k] + ['#ifndef FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS', L[k], L[k + 1], '#endif'] + L[k + 2:]; break
else: sys.exit('assert anchor missing')
open(sys.argv[2], 'w').write('\n'.join(L))
