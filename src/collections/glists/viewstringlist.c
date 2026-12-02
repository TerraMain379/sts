#include "viewstringlist.h"

#define LIST_NAME ViewStringList
#define LIST_TYPE ViewString
#define LIST_NULLV (ViewString){0}
#undef PLIST_FREEFUN
#define LIST_TYPEDEFS 1
#include "glist.c.h"
#undef LIST_NAME
#undef LIST_TYPE
#undef LIST_NULLV
#undef LIST_FREEFUN
#undef LIST_TYPEDEFS

bool ViewStringList_contains(ViewStringList* list, const ViewString vs) {
  for (size_t i = 0; i < list->size; i++) {
    ViewString s = list->array[i];
    if (ViewStrings_equals(s, vs)) return true;
  }
  return false;
}
