#include "stringlist.h"

#define LIST_NAME StringList
#define LIST_TYPE String
#define LIST_NULLV (String){0}
#define LIST_FREEFUN String_free
#define LIST_TYPEDEFS 1
#include "glist.c.h"
#undef LIST_NAME
#undef LIST_TYPE
#undef LIST_NULLV
#undef LIST_FREEFUN
#undef LIST_TYPEDEFS

bool StringList_contains(StringList* list, const ViewString vs) {
  for (size_t i = 0; i < list->size; i++) {
    String s = list->array[i];
    if (ViewStrings_equals(String_to(s), vs)) return true;
  }
  return false;
}
