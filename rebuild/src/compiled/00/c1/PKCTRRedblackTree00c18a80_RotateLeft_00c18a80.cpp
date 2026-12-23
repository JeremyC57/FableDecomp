// PKCTRRedblackTree::RotateLeft(PKCTRRedblackNode* x) -- rotates node x left: its right child y takes its place, y's left subtree becomes x's right one, x becomes y's left child
// Leaf: ?RotateLeft@PKCTRRedblackTree@@QAEXPAUPKCTRRedblackNode@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C18A80, 73 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. the only references are the calls in this unit; the class is that of libpk/PKCTRRedblackTree.h, whose functions log as ".\\PKCTRRedblackTree.cpp".
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): it stood as RotateLeft_00c18a80@PKCTRRedblackTree_00c18a80, and the units of the two fix-ups each defined it again under a class name of their own.
// Shape: the textbook (Niemann) rotation; the sentinel's address is formed once, and a null parent (not the sentinel) means x was the root.
// TU: the four neighbours in retail's order: RotateLeft 0x00C18A80, RotateRight 0x00C18AD0, InsertFixup 0x00C18B20 and DeleteFixup 0x00C18C00; the last three are Option S thin
//   rows of this one. The compiler has to see the rotations when it compiles the fix-ups: they leave ecx alone, so `this` is never loaded again after a call. auto_inline is off
//   for them because retail calls them.
// InsertFixup: called by Add 0x00C18E20; recolours on a red uncle, otherwise rotates, then blackens the root. RED and BLACK stay in ebx and ebp; the two red-uncle arms share a tail.
// DeleteFixup: called by Remove 0x00C19340 after it unlinks a black node; walks x up while it is a black node other than the root, recolouring and rotating around its sibling.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
#include "libpk/PKCTRRedblackTree.h"

#pragma auto_inline(off)
void PKCTRRedblackTree::RotateLeft(PKCTRRedblackNode* x)
{
    PKCTRRedblackNode* y = x->Right;
    x->Right = y->Left;
    if (y->Left != &Sentinel) y->Left->Parent = x;
    if (y != &Sentinel) y->Parent = x->Parent;
    if (x->Parent) {
        if (x == x->Parent->Left)
            x->Parent->Left = y;
        else
            x->Parent->Right = y;
    } else {
        Root = y;
    }
    y->Left = x;
    if (x != &Sentinel) x->Parent = y;
}

void PKCTRRedblackTree::RotateRight(PKCTRRedblackNode* x)
{
    PKCTRRedblackNode* y = x->Left;
    x->Left = y->Right;
    if (y->Right != &Sentinel) y->Right->Parent = x;
    if (y != &Sentinel) y->Parent = x->Parent;
    if (x->Parent) {
        if (x == x->Parent->Right)
            x->Parent->Right = y;
        else
            x->Parent->Left = y;
    } else {
        Root = y;
    }
    y->Right = x;
    if (x != &Sentinel) x->Parent = y;
}
#pragma auto_inline(on)

void PKCTRRedblackTree::InsertFixup(PKCTRRedblackNode* x)
{
    while (x != Root && x->Parent->Colour == PKCTR_RED) {
        if (x->Parent == x->Parent->Parent->Left) {
            PKCTRRedblackNode* y = x->Parent->Parent->Right;
            if (y->Colour == PKCTR_RED) {
                x->Parent->Colour = PKCTR_BLACK;
                y->Colour = PKCTR_BLACK;
                x->Parent->Parent->Colour = PKCTR_RED;
                x = x->Parent->Parent;
            } else {
                if (x == x->Parent->Right) {
                    x = x->Parent;
                    RotateLeft(x);
                }
                x->Parent->Colour = PKCTR_BLACK;
                x->Parent->Parent->Colour = PKCTR_RED;
                RotateRight(x->Parent->Parent);
            }
        } else {
            PKCTRRedblackNode* y = x->Parent->Parent->Left;
            if (y->Colour == PKCTR_RED) {
                x->Parent->Colour = PKCTR_BLACK;
                y->Colour = PKCTR_BLACK;
                x->Parent->Parent->Colour = PKCTR_RED;
                x = x->Parent->Parent;
            } else {
                if (x == x->Parent->Left) {
                    x = x->Parent;
                    RotateRight(x);
                }
                x->Parent->Colour = PKCTR_BLACK;
                x->Parent->Parent->Colour = PKCTR_RED;
                RotateLeft(x->Parent->Parent);
            }
        }
    }
    Root->Colour = PKCTR_BLACK;
}

void PKCTRRedblackTree::DeleteFixup(PKCTRRedblackNode* x)
{
    while (x != Root && x->Colour == PKCTR_BLACK) {
        if (x == x->Parent->Left) {
            PKCTRRedblackNode* w = x->Parent->Right;
            if (w->Colour == PKCTR_RED) {
                w->Colour = PKCTR_BLACK;
                x->Parent->Colour = PKCTR_RED;
                RotateLeft(x->Parent);
                w = x->Parent->Right;
            }
            if (w->Left->Colour == PKCTR_BLACK && w->Right->Colour == PKCTR_BLACK) {
                w->Colour = PKCTR_RED;
                x = x->Parent;
            } else {
                if (w->Right->Colour == PKCTR_BLACK) {
                    w->Left->Colour = PKCTR_BLACK;
                    w->Colour = PKCTR_RED;
                    RotateRight(w);
                    w = x->Parent->Right;
                }
                w->Colour = x->Parent->Colour;
                x->Parent->Colour = PKCTR_BLACK;
                w->Right->Colour = PKCTR_BLACK;
                RotateLeft(x->Parent);
                x = Root;
            }
        } else {
            PKCTRRedblackNode* w = x->Parent->Left;
            if (w->Colour == PKCTR_RED) {
                w->Colour = PKCTR_BLACK;
                x->Parent->Colour = PKCTR_RED;
                RotateRight(x->Parent);
                w = x->Parent->Left;
            }
            if (w->Right->Colour == PKCTR_BLACK && w->Left->Colour == PKCTR_BLACK) {
                w->Colour = PKCTR_RED;
                x = x->Parent;
            } else {
                if (w->Left->Colour == PKCTR_BLACK) {
                    w->Right->Colour = PKCTR_BLACK;
                    w->Colour = PKCTR_RED;
                    RotateLeft(w);
                    w = x->Parent->Left;
                }
                w->Colour = x->Parent->Colour;
                x->Parent->Colour = PKCTR_BLACK;
                w->Left->Colour = PKCTR_BLACK;
                RotateRight(x->Parent);
                x = Root;
            }
        }
    }
    x->Colour = PKCTR_BLACK;
}
