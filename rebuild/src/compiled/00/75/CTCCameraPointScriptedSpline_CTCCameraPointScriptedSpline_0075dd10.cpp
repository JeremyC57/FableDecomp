// CTCCameraPointScriptedSpline::CTCCameraPointScriptedSpline(CThing&) -- the spline camera point: empty splines, key cameras, message list and anim set, default tension 0.8
// Leaf: ??0CTCCameraPointScriptedSpline@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCCameraPointDefinitionBase(CThing&) (0x0075C180, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075DD10, 221 bytes, `ret 4`. Label correction: the catalog calls this
// row "CTCHeroRangedAttacks::CTCHeroRangedAttacks"; the vtable it stores, 0x0126A0BC, is CTCCameraPointScriptedSpline
// (rtti-vtables.tsv / RTTI locator); the real CTCHeroRangedAttacks ctor is 0x00789BB0.
// Callees: CTCCameraPointDefinitionBase::CTCCameraPointDefinitionBase(CThing&) @ 0x0075C180 (manifest
//          "CTCOpinionSource" is propagated), malloc @ 0x00BFEA0E (the list and tree header nodes),
//          CCharString::CCharString() @ 0x0099E4B0.
// Shape: one zero register (ebx) for every word after the vtable store: the five CCountedPointer<CCardinalSpline>
// members and the key-camera vector in declaration order, the STLport list head zeroed then given its 12-byte
// self-linked header node, the message string, EditPreviewIndex, the STLport set (header zeroed, 20-byte header
// allocated and stored, count zeroed, then _M_empty_initialize re-reading the header for colour / root / leftmost /
// rightmost); the remaining scalars and SelectedKeyCamera = KeyCameras.end() are body assignments.
// Layout: Ego_r.pdb CTCCameraPointScriptedSpline (0xDC) with retail 4-byte list heads and 12-byte containers:
// PTimingSpline +0x60, KeyCameras +0x68, SelectedKeyCamera +0x74, PPositionSpline +0x78 .. PAnimationSpeedSpline
// +0x90, MyMessages +0x98, MessageToBeSent +0x9C, NextCrossInvalid +0xA0, Tension +0xA4, PauseFor +0xA8,
// TimeToPlay +0xAC, EditPreviewIndex +0xB0, NodeToStartOn +0xB4, NodeToEndOn +0xB8, AnimationSpeed +0xBC,
// ValidAnimList +0xC0.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_VT_CTCCAMERAPOINT
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST
#define FABLE_RETAIL_VT_CTCCAMERAPOINTSCRIPTEDSPLINE
#include "engine/CTCCameraPointScriptedSpline.h"

CTCCameraPointScriptedSpline::CTCCameraPointScriptedSpline(CThing& thing)
    : CTCCameraPointDefinitionBase(thing), EditPreviewIndex(0.0f)
{
    PauseFor = 0.0f;
    NextCrossInvalid = false;
    AnimationSpeed = 0.0f;
    SelectedKeyCamera = KeyCameras.end();
    Tension = 0.8f;
}
