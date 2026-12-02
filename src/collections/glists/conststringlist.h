#pragma once

#define LIST_NAME ConstStringList
#define LIST_TYPE ConstString
#define LIST_NULLV (ConstString){0}
#define LIST_FREEFUN ConstString_free
#define LIST_TYPEDEFS 1
#include "glist.h"
#undef LIST_NAME
#undef LIST_TYPE
#undef LIST_NULLV
#undef LIST_FREEFUN
#undef LIST_TYPEDEFS

#include "prints.h"
dec_prints(ConstStringList);

bool ConstStringList_contains(ConstStringList* list, const ViewString vs);
