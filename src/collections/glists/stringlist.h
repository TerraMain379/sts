#pragma once

#define LIST_NAME StringList
#define LIST_TYPE String
#define LIST_NULLV (String){0}
#define LIST_FREEFUN String_free
#define LIST_TYPEDEFS 1
#include "glist.h"
#undef LIST_NAME
#undef LIST_TYPE
#undef LIST_NULLV
#undef LIST_FREEFUN
#undef LIST_TYPEDEFS

#include "prints.h"
dec_prints(StringList);

bool StringList_contains(StringList* list, const ViewString vs);
