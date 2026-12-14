// Flags: /O2 /Oy /W3
// Leaf: ?RemoveFromTree@CMemoryAllocatorVariableSize@@IAEXPAVCMemoryArea@1@@Z
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_ALLOCATOR_REMOVE_TREE_PASS32
#define FABLE_RETAIL_ALLOCATOR_INSERT_TREE_PASS32
#include "engine/CMemoryAllocatorVariableSize.h"

// Option S owner (lib_memory_allocator_variable_size.obj): the six red-black tree methods in retail address order:
// 0x00A64680 RotateLeft, 0x00A646E0 RotateRight, 0x00A64740 InsertFixup, 0x00A64910 RemoveFromTreeFixup,
// 0x00A64E70 InsertIntoTree, 0x00A64EF0 RemoveFromTree. Both PDBs give all six as ordinary (non-inline) methods of this object.
// Retail inlines every rotation into its caller except one RotateRight call in RemoveFromTreeFixup (+0x106); RotateLeft has no retail caller.
enum { RB_RED = 0, RB_BLACK = 1 };
void CMemoryAllocatorVariableSize::RotateLeft(CMemoryArea* node)
{
    CMemoryArea* child = node->PRightChild;
    node->PRightChild = child->PLeftChild;
    if (child->PLeftChild)
        child->PLeftChild->PParentArea = node;
    child->PParentArea = node->PParentArea;
    if (!node->PParentArea)
        PTreeRoot = child;
    else if (node == node->PParentArea->PLeftChild)
        node->PParentArea->PLeftChild = child;
    else
        node->PParentArea->PRightChild = child;
    child->PLeftChild = node;
    node->PParentArea = child;
}

void CMemoryAllocatorVariableSize::RotateRight(CMemoryArea* node)
{
    CMemoryArea* child = node->PLeftChild;
    node->PLeftChild = child->PRightChild;
    if (child->PRightChild)
        child->PRightChild->PParentArea = node;
    child->PParentArea = node->PParentArea;
    if (!node->PParentArea)
        PTreeRoot = child;
    else if (node == node->PParentArea->PLeftChild)
        node->PParentArea->PLeftChild = child;
    else
        node->PParentArea->PRightChild = child;
    child->PRightChild = node;
    node->PParentArea = child;
}

void CMemoryAllocatorVariableSize::InsertFixup(CMemoryArea* area)
{
    while (area != PTreeRoot && area->PParentArea->Colour == RB_RED &&
           area->PParentArea != PTreeRoot) {
        CMemoryArea* grandParent = area->PParentArea->PParentArea;
        if (area->PParentArea == grandParent->PLeftChild) {
            CMemoryArea* uncle = grandParent->PRightChild;
            if (uncle && uncle->Colour == RB_RED) {
                area->PParentArea->Colour = RB_BLACK;
                uncle->Colour = RB_BLACK;
                area = area->PParentArea->PParentArea;
                area->Colour = RB_RED;
            } else {
                if (area == area->PParentArea->PRightChild) {
                    area = area->PParentArea;
                    RotateLeft(area);
                }
                CMemoryArea* parent = area->PParentArea;
                parent->Colour = RB_BLACK;
                CMemoryArea* top = parent->PParentArea;
                top->Colour = RB_RED;
                RotateRight(top);
            }
        } else {
            CMemoryArea* uncle = grandParent->PLeftChild;
            if (uncle && uncle->Colour == RB_RED) {
                area->PParentArea->Colour = RB_BLACK;
                uncle->Colour = RB_BLACK;
                area = area->PParentArea->PParentArea;
                area->Colour = RB_RED;
            } else {
                if (area == area->PParentArea->PLeftChild) {
                    area = area->PParentArea;
                    RotateRight(area);
                }
                CMemoryArea* parent = area->PParentArea;
                parent->Colour = RB_BLACK;
                CMemoryArea* top = parent->PParentArea;
                top->Colour = RB_RED;
                RotateLeft(top);
            }
        }
    }
    PTreeRoot->Colour = RB_BLACK;
}

void CMemoryAllocatorVariableSize::RemoveFromTreeFixup(CMemoryArea* area, const CDeletedNodeChildInfo* info)
{
    while ((area != 0 && area != PTreeRoot && area->Colour == RB_BLACK) ||
           (info != 0 && info->Valid && info->PParent != 0 && info->Colour == RB_BLACK)) {
        CMemoryArea* parent = area ? area->PParentArea : info->PParent;
        if ((area != 0 && area == parent->PLeftChild) || (info != 0 && info->LeftChild)) {
            CMemoryArea* sibling = parent->PRightChild;
            if (sibling->Colour == RB_RED) {
                sibling->Colour = RB_BLACK;
                parent->Colour = RB_RED;
                RotateLeft(parent);
                sibling = parent->PRightChild;
                if (sibling == 0) {
                    area = PTreeRoot;
                    info = 0;
                    continue;
                }
            }
            CMemoryArea* nephew = sibling->PLeftChild;
            if (IsNodeBlack(nephew) && IsNodeBlack(sibling->PRightChild)) {
                sibling->Colour = RB_RED;
                area = parent;
            } else {
                if (IsNodeBlack(sibling->PRightChild)) {
                    if (nephew)
                        nephew->Colour = RB_BLACK;
                    sibling->Colour = RB_RED;
                    RotateRight(sibling);
                    sibling = parent->PRightChild;
                }
                sibling->Colour = parent->Colour;
                parent->Colour = RB_BLACK;
                if (sibling->PRightChild)
                    sibling->PRightChild->Colour = RB_BLACK;
                RotateLeft(parent);
                area = PTreeRoot;
            }
        } else {
            CMemoryArea* sibling = parent->PLeftChild;
            if (sibling->Colour == RB_RED) {
                sibling->Colour = RB_BLACK;
                parent->Colour = RB_RED;
                RotateRight(parent);
                sibling = parent->PLeftChild;
                if (sibling == 0) {
                    area = PTreeRoot;
                    info = 0;
                    continue;
                }
            }
            CMemoryArea* nephew = sibling->PRightChild;
            if (IsNodeBlack(nephew) && IsNodeBlack(sibling->PLeftChild)) {
                sibling->Colour = RB_RED;
                area = parent;
            } else {
                if (IsNodeBlack(sibling->PLeftChild)) {
                    if (nephew)
                        nephew->Colour = RB_BLACK;
                    sibling->Colour = RB_RED;
                    RotateLeft(sibling);
                    sibling = parent->PLeftChild;
                }
                sibling->Colour = parent->Colour;
                parent->Colour = RB_BLACK;
                if (sibling->PLeftChild)
                    sibling->PLeftChild->Colour = RB_BLACK;
                RotateRight(parent);
                area = PTreeRoot;
            }
        }
        info = 0;
    }
    if (area)
        area->Colour = RB_BLACK;
}

void CMemoryAllocatorVariableSize::InsertIntoTree(CMemoryArea* root, CMemoryArea* area)
{
    CMemoryArea* parent = 0;
    bool left = false;
    CMemoryArea* node = root;
    while (node) {
        parent = node;
        if (area->DataSize == node->DataSize) {
            if (area < node) {
                node = node->PLeftChild;
                left = true;
            } else {
                node = node->PRightChild;
                left = false;
            }
        } else if (area->DataSize < node->DataSize) {
            node = node->PLeftChild;
            left = true;
        } else {
            node = node->PRightChild;
            left = false;
        }
    }
    area->PParentArea = parent;
    if (!parent)
        PTreeRoot = area;
    else if (left)
        parent->PLeftChild = area;
    else
        parent->PRightChild = area;
    area->Colour = RB_RED;
    InsertFixup(area);
}

void CMemoryAllocatorVariableSize::RemoveFromTree(CMemoryArea* area_to_remove)
{
    CMemoryArea* replace_with = 0;
    if (!area_to_remove->PLeftChild || !area_to_remove->PRightChild) {
        replace_with = area_to_remove;
    } else {
        replace_with = area_to_remove->PRightChild;
        while (replace_with->PLeftChild)
            replace_with = replace_with->PLeftChild;
    }

    CDeletedNodeChildInfo child_info;
    child_info.Valid = true;
    child_info.PParent = replace_with->PParentArea;
    if (child_info.PParent == area_to_remove)
        child_info.PParent = replace_with;
    if (child_info.PParent) {
        if (child_info.PParent->PLeftChild == replace_with)
            child_info.LeftChild = true;
        else
            child_info.LeftChild = false;
    }

    CMemoryArea* child = 0;
    if (replace_with->PLeftChild) {
        child = replace_with->PLeftChild;
        child_info.LeftChild = true;
        child_info.Colour = child->Colour;
    } else {
        child = replace_with->PRightChild;
        if (!child) {
            child_info.Colour = replace_with->Colour;
        } else {
            child_info.LeftChild = false;
            child_info.Colour = child->Colour;
        }
    }
    if (child) {
        child_info.Valid = false;
        child->PParentArea = replace_with->PParentArea;
    }
    if (replace_with->PParentArea) {
        if (replace_with == replace_with->PParentArea->PLeftChild)
            replace_with->PParentArea->PLeftChild = child;
        else
            replace_with->PParentArea->PRightChild = child;
    } else {
        PTreeRoot = child;
        if (child)
            child->Colour = 1;
    }
    unsigned char replace_with_colour = replace_with->Colour;
    if (replace_with != area_to_remove) {
        replace_with->Colour = area_to_remove->Colour;
        replace_with->PParentArea = area_to_remove->PParentArea;
        replace_with->PLeftChild = area_to_remove->PLeftChild;
        replace_with->PRightChild = area_to_remove->PRightChild;
        if (replace_with->PParentArea) {
            if (area_to_remove == replace_with->PParentArea->PLeftChild)
                replace_with->PParentArea->PLeftChild = replace_with;
            else
                replace_with->PParentArea->PRightChild = replace_with;
        }
        if (replace_with->PLeftChild)
            replace_with->PLeftChild->PParentArea = replace_with;
        if (replace_with->PRightChild)
            replace_with->PRightChild->PParentArea = replace_with;
        if (PTreeRoot == area_to_remove) {
            PTreeRoot = replace_with;
            replace_with->Colour = 1;
        }
    }
    if (replace_with_colour == 1)
        RemoveFromTreeFixup(child, &child_info);
    area_to_remove->PParentArea = 0;
    area_to_remove->PLeftChild = 0;
    area_to_remove->PRightChild = 0;
}
