// NCameraModes::CProjectileWeapon::~CProjectileWeapon() -- implicit camera-mode destructor: free the Attractors vector storage (+0xf0), then NCameraModes::CBase::~CBase (tail jump)
// Leaf: ??1CProjectileWeapon@NCameraModes@@UAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0087B660, 30 bytes: push esi ; mov esi,ecx ; mov eax,[esi+0F0h] ; test eax,eax ; je ;
//   push eax ; call free ; add esp,4 ; mov ecx,esi ; pop esi ; jmp 0x0056E0E0.
// Identity (proven): the only caller is 0x0087B640 (call at 0x0087B643), slot 0 (scalar deleting destructor) of vtable
//   0x01277804, RTTI .?AVCProjectileWeapon@NCameraModes@@ (rtti-vtables.tsv; RTTI base NCameraModes::CBase, rtti_bases.tsv),
//   the vtable the landed constructor 0x00879620 stores. Ego_r.pdb lists the class's ctor, ??_E and members but NO destructor;
//   FableWin.pdb (debug) has the generated ??1CProjectileWeapon@NCameraModes@@UAE@XZ: compiler-generated, hence no vtable store
//   and the straight tail jump to ~CBase 0x0056E0E0 (landed, Ego_r ??1CBase@NCameraModes@@UAE@XZ). The manifest label
//   "CTCInventoryItem::OnDie" is propagated from the byte-identical twin 0x007D9EF0.
// Callees: free 0x00BFEA14 (STLport malloc allocator, vector<C3DVector>::~vector), NCameraModes::CBase::~CBase 0x0056E0E0.
// Layout (Ego_r.pdb - 0x24; retail CBase 0xA4, landed 0x0056E0E0): ShotFiredTimer +0xa4, Finished +0xa8, XAxis +0xa9 / YAxis
//   +0xb5 / ZAxis +0xc1 (C3DVector packs to 1: the landed GetCamPosOffsetXY reads XAxis at +0xa9, Ego_r has it at +0xcd), Phi
//   +0xd0 .. DeltaLockDeltaHeightParam +0xec, Attractors (vector<C3DVector>) +0xf0, MaxZoomInFOV +0xfc, MinZoomInFOV +0x100,
//   ZoomInFOV +0x104 (GetDefaultFOV 0x0087B630 `fld [ecx+104h]`). The base is modelled locally (no engine header for
//   NCameraModes::CBase; engine/CBase.h is an unrelated namesake).
// Shape: STLport 4.6 vector over the malloc allocator: ~vector's _Destroy is a no-op for C3DVector, ~_Vector_base frees the
//   storage behind the null test. The class declares no destructor; the constructor is defined here (as retail's
//   CProjectileWeapon TU does, 0x00879620) so the vftable, the scalar deleting destructor and the implicit destructor are emitted.
// TU: thin row of 0x00879620, whose object makes this function. No code of its own.
#include "../src/compiled/00/87/NCameraModesCProjectileWeapon_CProjectileWeapon_00879620.cpp"
