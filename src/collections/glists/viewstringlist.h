#pragma once

#define LIST_NAME ViewStringList
#define LIST_TYPE ViewString
#define LIST_NULLV (ViewString){0}
#undef PLIST_FREEFUN
#define LIST_TYPEDEFS 1
#include "glist.h"
#undef LIST_NAME
#undef LIST_TYPE
#undef LIST_NULLV
#undef LIST_FREEFUN
#undef LIST_TYPEDEFS

#include "prints.h"
dec_prints(ViewStringList);

bool ViewStringList_contains(ViewStringList* list, const ViewString vs);
