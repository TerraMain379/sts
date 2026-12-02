#pragma once

#define MAP_NAME ViewStringMap
#define MAP_TYPE ViewString
#define MAP_NULLV (ViewString){0}
#undef MAP_FREEFUN
#define MAP_TYPEDEFS 1
#include "gmap.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_FREEFUN
#undef MAP_TYPEDEFS

#include "prints.h"
dec_prints(ViewStringMap);
