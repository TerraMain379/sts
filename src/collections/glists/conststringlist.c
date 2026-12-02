#include "conststringlist.h"

#define LIST_NAME ConstStringList
#define LIST_TYPE ConstString
#define LIST_NULLV (ConstString){0}
#define LIST_FREEFUN ConstString_free
#define LIST_TYPEDEFS 1
#include "glist.c.h"
#undef LIST_NAME
#undef LIST_TYPE
#undef LIST_NULLV
#undef LIST_FREEFUN
#undef LIST_TYPEDEFS

bool ConstStringList_contains(ConstStringList* list, const ViewString vs) {
  for (size_t i = 0; i < list->size; i++) {
    ConstString s = list->array[i];
    if (ViewStrings_equals(ConstString_to(s), vs)) return true;
  }
  return false;
}
