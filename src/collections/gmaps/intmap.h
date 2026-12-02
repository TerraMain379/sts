#pragma once

#define MAP_NAME IntMap
#define MAP_TYPE int
#define MAP_NULLV 0
#undef MAP_FREEFUN
#define MAP_TYPEDEFS 1
#include "gmap.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_TYPEDEFS

#include "prints.h"
dec_prints(IntMap);
