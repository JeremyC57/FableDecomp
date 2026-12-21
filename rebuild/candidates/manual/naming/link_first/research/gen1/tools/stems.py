#!/usr/bin/env python3
"""stems.py: GEN1 step 4. Writes $GEN/FAMILY_STEMS.tsv (draft for main) from CANDIDATES.tsv and the stem table below.
One line per stand-in family (the shared self spelling). The stem says what the bodies do; it names a class only where a row's class is
evidenced (RTTI vftable owner with no shared header; a ctor storing the table at slot 0 whose own name is proven). Propagated catalog
labels (CTCCarryable, CLandscapeBackgroundPatch, CTCVillage, CActiveFile, CThingSwitch, ...) are never class evidence and are dropped."""
import os, sys, csv, re, collections, pickle
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from shapes import demangle_parts, shape_key
S = os.environ['S']; GEN = os.environ.get('GEN', S + '/gen1')
# family -> (stem, basis in a few words). rename target follows from the shape (free / C: function; member: member; ctor / dtor / op: class).
STEMS = {
 '?Reset@AutoTinyCountedHandle@@QAEXXZ': ('ReleaseCountedObject', 'drops one intrusive reference (count after the vptr), deletes through vtable slot 1 at zero, nulls the handle'),
 '?Release@CIVCP@@QAEXXZ': ('ReleaseCountedObject', 'same body family as Reset@AutoTinyCountedHandle: intrusive release through vtable slot 1, then null'),
 '?Get@T@@QAEHXZ': ('GetIntMember', 'returns one int member of this'),
 '_Compare@8': ('PointersEqual', '__stdcall (a, b): returns a == b'),
 '?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z': ('ResetListIfNotEmpty', 'if the count is non-zero: frees the node chain, points the sentinel at itself, zeroes the count'),
 '?Run@T@@QAEXH@Z': ('ForwardToDelegate', 'calls virtual slot N of the object at this+4 with (this, arg)'),
 '?Clear@List@@QAEXXZ': ('FreeAllListNodes', 'frees every node of a circular list and leaves the sentinel empty'),
 '?GetAddr@T@@QAEPAUSub@@XZ': ('GetMemberAddress', 'returns the address of a member of this'),
 '?Run@T@@QAEXXZ': ('ForwardToDelegate', 'calls virtual slot N of the object at this+4 with this'),
 '?VecDel@T@@QAEPAXI@Z': ('ScalarDeletingDestructor', 'runs a destructor on this, frees this when flags & 1, returns this'),
 '?AddChildPrimitive@T@@QAEDXZ': ('ReturnZeroChar', 'returns a zeroed char (memset of one byte)'),
 '?Do@T@@QAEXPAH@Z': ('ForwardValueToDelegate', 'reads *arg and passes it to virtual slot 0 of the object at this+4'),
 '?Fixup@T@@QAEPAU1@XZ': ('AdvanceIterator', 'replaces the node pointer with its successor (tree increment helper), returns this'),
 '?VecDel@Slot@@QAEPAXI@Z': ('CountedSlotDeletingDestructor', 'releases a counted-pointer slot (count block, release callback), clears it, frees this when flags & 1'),
 '?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z': ('ReleaseAndFreeBuffer', 'calls a release helper on the object, then frees its buffer pointer if set'),
 '?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z': ('ScalarDeletingDestructor', 'destructor call then operator delete when flags & 1 (scalar shape; the class in the old name is a propagated label)'),
 '?OnInitialActivate@@YIXPAVCTCVillage@@@Z': ('FlushPendingValue', 'if the pending flag is set: passes (target, context, value) to a sink, clears the flag'),
 '?Hook@T@@QAEXXZ': ('DoNothing', 'empty body (lone ret)'),
 '?Dest_val@@YIXPAUPair@@@Z': ('DestroyCountedPairValue', 'releases the counted control block held by a pair element'),
 '@VecDelDtor@12': ('ScalarDeletingDestructor', 'member destructor then operator delete when flags & 1'),
 '?Destroy@Pair@@QAEXXZ': ('DestroyPairMembers', 'destroys the second then the first member'),
 '?Assign@AutoTinyCountedHandle@@QAEXPAU1@@Z': ('AssignCountedObject', 'intrusive counted-pointer assignment: release old, add-ref new'),
 '?Assign@CIVCP@@QAEXPBU1@@Z': ('AssignCountedObject', 'intrusive counted-pointer assignment: release old, add-ref new'),
 '?IsNewDestinationGoingToResetNavigation@T@@QAE_NPAX@Z': ('QueryDelegate', 'returns virtual slot N of the object at this+4 called with (this, arg)'),
 '?Get@T@@QAE_NXZ': ('ReturnFalse', 'returns false'),
 '?Hook@T@@QAEXH@Z': ('DoNothing', 'empty body, one stack argument'),
 '?OnReadFinished@@YIXPAUCActiveFile@@@Z': ('ReleaseAndFreeBuffer', 'calls a release helper on the object, then frees its buffer pointer if set'),
 '?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z': ('FreeAllListNodes', 'frees every node of a circular list (the old name is another address\'s propagated label)'),
 '?IsNewDestinationGoingToResetNavigation@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z': ('QueryDelegate', 'returns a virtual call on the object at this+4 with (this, arg)'),
 '?DisplayProgress@@YIXXZ': ('FreeGlobalIfSet', 'frees one global heap pointer when it is set'),
 '?Adopt@CIVCP@@QAEXPAUObj@@@Z': ('AdoptCountedObject', 'releases the held intrusive object and takes the new one'),
 '?CEngineSubPrimitiveText_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z': ('ScalarDeletingDestructor', 'member destructors then operator delete when flags & 1'),
 '?CircularLinkedList_InitializeSmall@@YIPAPAXPAPAXPAX1@Z': ('AllocateListSentinel', 'allocates a list sentinel node and links it to itself'),
 '?Get@T@@QAEHH@Z': ('GetIntValue', 'returns an int (member or constant), one ignored argument'),
 '?CThingSwitch_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z': ('ScalarDeletingDestructor', 'member destructors then operator delete when flags & 1'),
 '?CGuiVarTransferBool_TransferToGui@@YIXPAVCGuiVarTransferBool@@@Z': ('FlushPendingValue', 'passes (target, context, value) to a sink, clears the pending flag'),
 '?M@S@@QAEPAU1@XZ': ('AdvanceIterator', 'replaces the node pointer with its successor (tree increment), returns this'),
 '?Init@T@@QAEPAU1@XZ': ('ZeroMembers', 'zeroes leading members, returns this'),
 '?Init@T@@QAEPAU1@H@Z': ('ZeroMembers', 'zeroes leading members, returns this (one ignored argument)'),
 '?Advance@T@@QAEPADXZ': ('GetOffsetPointer', 'returns a member pointer plus a constant offset'),
 '?TransferToGui@@YIXPAVCGuiVarTransferBool@@@Z': ('FlushPendingValue', 'passes (target, context, value) to a sink, clears the pending flag'),
 '?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@YIPAXPAXHI@Z': ('ScalarDeletingDestructor', 'destructor then operator delete when flags & 1'),
 '?Set@T@@QAEXH@Z': ('SetIntMember', 'stores the argument in one int member'),
 '?IsSet@T@@QAE_NXZ': ('IsMemberNonZero', 'returns member != 0'),
 '?StdList_Initialize@@YIPAPAXPAPAXPAX1@Z': ('AllocateListSentinel', 'allocates a list sentinel node and links it to itself'),
 '?GetCellBoundingBox@@YADKK@Z': ('CallHelperWithScratchByte', 'forwards (a, b) to a helper with the address of a local byte, returns its char'),
 '?Init@T@@QAEPAU1@HH@Z': ('StoreMemberReturnThis', 'stores the second argument in a member, returns this'),
 '?Assign@T@@QAEAAU1@H@Z': ('StoreMemberReturnThis', 'stores the argument in a member, returns *this'),
 '_Advance': ('OffsetPointer', 'returns the argument plus a constant'),
 '?CActiveFile__OnReadFinished@@YIXPAUCActiveFile@@@Z': ('ReleaseAndFreeBuffer', 'calls a release helper on the object, then frees its buffer pointer if set'),
 '?_Dest_val@DestPair@@QAEXXZ': ('DestroyCountedPairValue', 'releases the intrusive counted pointer held by a pair element'),
 '?thingbuilding_ip_equal@@YI_NPAUCIntelligentPointer@@0@Z': ('IntelligentPointersEqual', 'compares the items of two intelligent pointers (proven CBaseIntelligentPointer::GetPItem callee)'),
 '?std_list_ctor@@YIPAPAXPAPAXPAX1@Z': ('AllocateListSentinel', 'allocates a list sentinel node and links it to itself'),
 '?AtLeast@T@@QAEHXZ': ('CompareMembersAtLeast', 'returns member_c >= member_4'),
 '?Get@T@@QAEHHH@Z': ('GetIntMember', 'returns one int member, two ignored arguments'),
 '?RenderMeshPrimitiveBlocks@@YIXXZ': ('ClearGlobalList', 'clears a global list and frees its sentinel'),
 '?Dest_val@@YIXPAUCIVCountedPointer@@PAX@Z': ('ReleaseCountedObject', 'intrusive release through vtable slot 1, then null (allocator destroy hook)'),
 '?Self@T@@QAEPAU1@H@Z': ('ReturnThis', 'returns this, one ignored argument'),
 '_Forward': ('ForwardCall', 'tail call to one fixed function'),
 '?CThingComponentSet_dtor@@YIXPAVCThingComponentSet@@@Z': ('FreeArrayMember', 'delete[] a member array, null it and clear a flag'),
 '?Dest_val@@YIXPAUCIVCountedPointer@@@Z': ('ReleaseCountedObject', 'intrusive release through vtable slot 1, then null (allocator destroy hook)'),
 '?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z': ('FinishReadAndFreeBuffer', 'passes the resource to a finish helper, then frees it'),
 '?_Cons_val@@YIXPAUWPair@@0@Z': ('ConstructPairCopy', 'placement copy-construct of a pair element (string first member)'),
 '?_Umove_EWeaponClass@@YIPAUEWeaponClass@@PAUAllocT@@HPAU1@@Z': ('ConstructElement', 'forwards one element to an allocator construct helper'),
 '?RBTree_GetMaxNodePtr@@YIPAPAXPAPAX@Z': ('MoveIteratorToMaximum', 'replaces the node pointer with the subtree maximum, returns the iterator'),
 '?CreateCRC@@YIXXZ': ('InvokeGlobalArrayReverse', 'calls one member on each element of a global array, last to first'),
 '?Dest_val@@YIXPAUHost@@@Z': ('DestroyElementMembers', 'runs the member destructors of one element (allocator destroy hook)'),
 '?Dest_val@@YIXPAUCountedPtr@@@Z': ('ReleaseCountedObject', 'intrusive release through vtable slot 1, then null'),
 '?Self@T@@QAEPAU1@XZ': ('ReturnThis', 'returns this'),
 '?FreeBuffer@T@@QAEXXZ': ('ReleaseAndFreeBuffer', 'releases a range, then frees the buffer member'),
 '?IsNull@T@@QAE_NXZ': ('IsMemberNull', 'returns member == 0'),
 '?pair_long_long_____Cons_val@@YIXPAUMyPair@@0@Z': ('ConstructPairCopy', 'placement copy-construct of a pair element (string first member)'),
 '?clear@CRetailList_CountedPointer@@QAEXXZ': ('ClearCountedPointerList', 'releases every counted-pointer node of a list, frees the nodes'),
 '?DList_Init_0xc@@YIPAPAXPAPAXPAX1@Z': ('AllocateListSentinel', 'allocates a list sentinel node and links it to itself'),
 '?FindInTreeRange@@YI?AUSTreeIterator@@U1@0ABJ@Z': ('FindKeyInTreeRange', 'searches a red-black tree range for a key'),
 '??1T@@QAE@XZ': ('EmptyPolymorphic', 'class rename: an empty destructor of a polymorphic class (re-installs the vptr)'),
 '?Get@T@@QAEDXZ': ('GetCharMember', 'returns one char member'),
 '?erase@CRetailVector_pod8@@QAEPAUSElement8@@PAU2@0@Z': ('EraseRange', 'erases [first, last) of an 8-byte POD vector'),
 '?std_list_InitEmpty@@YIPAPAXPAPAXPAX1@Z': ('AllocateListSentinel', 'allocates a list sentinel node and links it to itself'),
 '?std_list_Allocate_Node@@YIPAPAXPAPAXPAX1@Z': ('AllocateListSentinel', 'allocates a list sentinel node and links it to itself'),
 '?SwapKeyedRecord@@YIXAAUSKeyedRecord@@0@Z': ('SwapRecords', 'swaps two 16-byte keyed records'),
 '?Get@T@@QAE_NH@Z': ('ReturnTrue', 'returns true, one ignored argument'),
 '?Hook@T@@QAEXHH@Z': ('DoNothing', 'empty body, two stack arguments'),
 '?TransferOut@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z': ('TransferOutLong', 'virtual: transfers the pointed-to long out through CPersistTraitsSLONG::TransferOut'),
 '?allocate@CRetailAllocator_12@@QAEPAUelement@1@KPBX@Z': ('Allocate12ByteElements', 'malloc(count * 12) or null'),
 '@DeleteIfSet@4': ('DeleteIfSet', 'deletes the object when the pointer is set'),
 '?GetMapwhoPosition@CTCPhysicsBase_Methods@@QAE?AVC3DVector@@XZ': ('GetOffsetPosition', 'returns a 3D position offset by a 2D vector'),
 '?OnKill@@YIXPAUAutoTinyOwnedList@@@Z': ('ResetListIfNotEmpty', 'if the count is non-zero: frees the node chain, resets the sentinel, zeroes the count'),
 '?CTCInventoryItem_OnDie@@YIXPAVCTCInventoryItem@@@Z': ('FreeMemberBuffer', 'frees one member buffer'),
 '?find@CRetailTree_ulongkey@@QAE?AUiterator@1@ABK@Z': ('FindUnsignedKey', 'red-black tree find for an unsigned long key'),
 '?Cons_val_pair@@YIXPAUPairT@@0@Z': ('ConstructPairCopy', 'placement copy-construct of a pair element'),
 '?SetMiniMapRegionExitTextOffsetX@@YIPAVCRegion@@PAV1@@Z': ('AdvanceIterator', 'advances a tree iterator, returns it'),
 '?Cons_val@@YIXPAUPair@@0@Z': ('ConstructPairCopy', 'placement copy-construct of a pair element'),
 '?CRegion_SetMiniMapRegionExitTextOffsetX@@YIXPAVCRegion@@HPAHH@Z': ('AdvanceIteratorReturnOld', 'advances a tree iterator member (tree increment) and returns the old node through the out argument'),
 '@Is_94b330@8': ('CallPredicate', 'returns the result of one predicate call'),
 '?GetPointType_CTCCameraPointFixedPoint_@@YI_NPAVCTCCameraPointDefinitionBase@@PAXPAPAV1@@Z': ('MatchPointType', 'type test helper returning bool'),
 '_CPUAheadCounterCallback': ('CounterCallback', 'callback that bumps a counter'),
 '@ilog@4': ('IntegerLog', 'integer logarithm'),
 '@ilog2@4': ('IntegerLog2', 'integer base-2 logarithm'),
 '?CAssoc_ScalarDeletingDestructor@@YIPAXPAXHI@Z': ('ScalarDeletingDestructor', 'destructor then operator delete when flags & 1'),
}
DTOR_TREE = re.compile(r'^\?\?1CRetailTree_erase[0-9a-f]{8}@@QAE@XZ$')
I = pickle.load(open(GEN + '/idx/idx.pkl', 'rb'))
R = list(csv.DictReader(open(GEN + '/CANDIDATES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE))
fam = collections.defaultdict(list)
for r in R: fam[r['self'] if r['lane'] == 'R9' else r['self'] + '\t' + r['lane'] + ':' + r['address']].append(r)
def row_class(r):
    cl = sorted(set(x.split('@')[0] for x in r['vft_slots'].split(';') if x))
    return cl[0] if len(cl) == 1 else ''
out = []; missing = []
for s, l in sorted(fam.items(), key=lambda x: (-len(x[1]), x[0])):
    s = s.split('\t')[0]
    k, ident, cls = demangle_parts(s); sk = shape_key(s)
    target = {'ctor': 'class', 'dtor': 'class', 'op': 'class'}.get(k, 'member' if cls else 'function')
    lane = ','.join(sorted(set(r['lane'] for r in l)))
    if DTOR_TREE.match(s):
        stem, basis = 'RedBlackTreeDestructor', 'class rename; the same class declares Erase (the tree erase at the address in its name), so a 1:1 class rename also respells that callee binding: expected to leave the generator (LEFT, to agents)'
    elif lane != 'R9':
        stem, basis = '(callers\' spelling)', 'R8b: the self takes the callers\' spelling %s; not a generated name; held out of the pilot, needs main' % l[0]['proposed']
    elif s in STEMS: stem, basis = STEMS[s]
    else: stem, basis = 'NEEDS_STEM', ''; missing.append(s)
    cev = collections.Counter(row_class(r) for r in l if row_class(r))
    cevs = ';'.join('rtti_vftable_owner:%s x%d' % kv for kv in cev.items()) or 'none'
    ex = l[0]; a = ex['address']; new_ident = (('%s_%s_%s' % (row_class(ex).replace('::', '_'), stem, a)) if row_class(ex) else '%s_%s' % (stem, a))
    if target == 'class': new_ident = '%s_%s' % (stem, a)
    out.append((s, sk, target, ident if target != 'class' else cls, stem, cevs, str(len(l)), lane, new_ident, basis))
with open(GEN + '/FAMILY_STEMS.tsv', 'w') as f:
    f.write('# GEN1 draft 2026-12-21 for main. family = current shared stand-in self spelling; rename = which identifier becomes <stem>_<addr>\n')
    f.write('# (function: free / C name; member: the member name, class token kept; class: ctor/dtor/op class, 1:1 rename of the HEAD struct).\n')
    f.write('# class_evidence: per-row RTTI vftable owner (no shared header); such a row gets <Class>_<stem>_<addr>; none = class-less stem.\n')
    f.write('family\tshape\trename\told_identifier\tstem\tclass_evidence\tmembers\tlane\texample_new_identifier\tbasis\n')
    for x in out: f.write('\t'.join(x) + '\n')
print('families', len(out), 'rows', sum(int(x[6]) for x in out), 'missing stems', len(missing))
for m in missing: print('  MISSING', m)
c = collections.Counter(x[4] for x in out); print('distinct stems', len(c))
