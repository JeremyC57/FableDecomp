# 0x00C5E4E0 CSalOutputKS::Create -- MATCHED (b1208 run 19, first grade, flags /GS)
What made it match: retail is the GameCODA 2.10 SDK source compiled with /GS. CODAApi.lib Release/SalOutputKS.obj is the same code
without its relocations resolved; CODAApiDbg.lib CodeView gave the local names (hDsoundLibrary, pfnGetClassObject, pIClassFactory,
pKsPropertySet, result, desc, dsed, dwLen) and the callback ?dsEnumDevices@@YGHPAU_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA@@PAX@Z
(retail 0x00C5E220). The SDK is in $W/sdk (sha256 checked); it stays on the lane.
CSalFile::Create / IsOpen are inline in retail (0x00C5E606..0x00C5E61A): new add-only opt-in FABLE_RETAIL_CSALFILE_CREATE in engine/CSalOutputKS.h
(touches A-area header, CSal*). First fg call hung because the overlay's bare-name includes did not resolve; the sibling headers were copied
unchanged into hdr/engine (cmp identical) and the regrade matched. The hang wrote no ATTEMPTS line: 1 grade.
Self-check: vt PASS; vland strict RELOCATION_MATCH PASS, no WARN (payload flags /GS).
Pick-any: none needed. The ?IsOpen@CSalFile and ?Create@CSalFile COMDATs are not bound in reloc_bindings and the leaf does not reference
them (inlined; only .debug$F relocs). Leaf .text references __GUID_00000000_0000_0000_0000_000000000000 (bound at HEAD as
?g_anyDeviceGuid@@3U_GUID@@B 0x012B8FF4, see NAME_FIXES) and dsEnumDevices (unbound, no landed row).
Row-local models: the COM interfaces (IUnknown, IClassFactory, IKsPropertySet), the extern "C" GUIDs, DSPROPERTY_DIRECTSOUNDDEVICE_ENUMERATE_A_DATA,
DeviceDescription {GUID DeviceId; char Interface[260];}. The landed sibling 0x00C5DB40 (descriptive CDSoundAccelerationQuery::FindDeviceInterface)
models the same things locally; a shared header could hold them later (coordinator).
Name basis: dsEnumDevices, __GUID_00000000_..., CSalFile::Create / IsOpen (and the SDK local names) appear in NO PDB name set (FableWin,
Ego_r, Ego_d carved: grep empty). The Release and Debug SDK libs are one source, so these are one-source SDK names: the coordinator lists
them in rebuild/oracles/descriptive_names.tsv (basis: GameCODA 2.10 SDK). CSalOutputKS::Create itself is the row's PDB name.
Retail operands at leaf +0x98 = 0x012B8FF4 and +0xDF = 0x00C5E220 (checked in the lane listing).
Pick-any checker (pass26) printed nothing: no copy is bound, so there is nothing to check; pk.py not run for the same reason.
