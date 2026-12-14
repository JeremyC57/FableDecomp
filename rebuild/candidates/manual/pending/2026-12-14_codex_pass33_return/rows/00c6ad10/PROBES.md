# Reverb fade at 00C6AD10

The handoff flagged two name splits and three extra strong definitions. Apply the eight matching replacements listed in FAMILY.tsv with this row. The three neighboring mix operations now have their own units and their own tests. The assigned object exports just the named 89-byte member. No header change was necessary.

## How the isolated match was obtained

The pass 32 group matched but also defined both mono operations and the constant-gain multichannel operation. Removing them gave 14 differing bytes out of 89, starting at +6. Alternate loop bounds, pointer stepping, compound division, kernel declarations, and inline forms of the siblings did not fix the isolated primary. In VC 13.10.3077 the first six allocation priorities remained 60, 39, 32, 31, 31, 30 in both trials. The isolated build excluded EBX from their allowed sets immediately after compiling the 16-byte aligned kernel. Omitting alignment restored EBX but shortened the kernel to 192 bytes. That control was discarded.

PerChannel implements the common unsigned normalization in the constant-gain and ramp paths. The gain and signed step both undergo unsigned division before narrowing. Both calls expand in the assigned function. The helper has no surviving references. The trace gives EBX to the loop count and EBP to the gain, as required. The actual static MMX kernel is 211 bytes with both cookie operands verified. No function-address helper, external sibling, or added assembly is used.

## Bindings

* Replace the propagated fill label with CSalBaseReverb::MixSourceDiscreteMultichannelFade. SalSwReverb.obj identifies the method on the SDK software reverb. The retail fork uses the nonvirtual base receiver. GetReverb reads it from +17C. The 00C5C880 caller has separate paths for the ramp and constant mix, as do both mono callers. The gain flag is reset before ramping and the target gain becomes current afterward.
* 00C5C800, 00C5C880 and 00C54EA0 retain their SDK member identities. They use g_pSal at 0143BC2C instead of CSoftwareMixer and CVolumeScaler models. The new direct targets are 00C6AC60, 00C6AC90, 00C6ACC0 and 00C6AD10. All fields in each old and new body bind to the same retail addresses. Older unrelated global aliases remain in the frozen tree.
* 00C6AA10 and 00C6AAE0 use the SDK file-local mmxMixUnaligned and mmxMixFadeUnaligned names. Remove the old free-function guess for 00C6AAE0. The wrapper used to give the ramp kernel its same-unit ABI remains the pre-existing MixQuadsMMX_00c6aae0 test entry in that companion only. Both versions of the wrapper also match one another after the call rename. It has no retail address and is not an extra method in the assigned object. The constant kernel owner retains its external entry for direct testing.
* All eight replacements regrade identically to their frozen primaries. FAMILY.tsv covers 13 bodies including the four private copies. FAMILY_FIELDS.tsv records the cookie, global and call targets. The three voice getters expand completely. No vftable is emitted by production.

## Tests

The assigned object and its FABLE_PORTABLE twin each passed 210 ramp cases. The unified voice test exercised 420 gain transitions in both native orders and on the portable implementation. An additional link found LNK2005 on CodaFree even when inline. FABLE_TEST_WITH_CODA removes that observer when using the actual 00C3C360 and 00C3C370 allocation callbacks and the 00C3C830 and 00C3C840 destructor objects. Those two orders passed 420 cases each. The PE comparison verifies 22 selections including their final operand bytes. Each voice caller also passed 8,192 standalone cases. All eight replacements have their own optimized-object tests.
