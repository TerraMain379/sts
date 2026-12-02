#pragma once

#define LIST_NAME IntList
#define LIST_TYPE int
#define LIST_NULLV 0
#undef LIST_FREEFUN
#define LIST_TYPEDEFS 1
#include "glist.h"
#undef LIST_NAME
#undef LIST_TYPE
#undef LIST_NULLV
#undef LIST_TYPEDEFS

#include "prints.h"
dec_prints(IntList);
