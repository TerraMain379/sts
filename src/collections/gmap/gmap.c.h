#include "allocator.h"
#include "utils.h"
#include "strings.h"

// #define NAME ...
// #define TYPE ...
// #define NULLV ...
// #define FREEFUN ...
// #define TYPEDEFS ...
// #include "gmap.c.h"
// #undef NAME
// #undef TYPE
// #undef NULLV
// #undef FREEFUN
// #undef TYPEDEFS


// logic for generate names for structs
#define ELEMENT CONCAT(NAME, element)
#define MAP_FUNCTION(fun) _FUNCTION(NAME, fun)


int MAP_FUNCTION(getHash)(BORROW(char*) key) {
  unsigned int hash = 0;
  while (*key) {
    hash = hash * 31 + (unsigned char) *key;
    key++;
  }
  return (int)hash;
}

void MAP_FUNCTION(init)(struct NAME* map) {
  map->size = 0;
  map->first = null;
  map->last = null;
}
MUT_WEAK(struct ELEMENT*) MAP_FUNCTION(getElementByHash)(BORROW(struct NAME*) map, int hash) {
  if (map->size == 0) return null;
  struct ELEMENT* element = map->first;
  do {
    if (element->hash == hash) return element;
    element = element->next;
  } while (element);
  return null;
}

MUT_WEAK(struct ELEMENT*) MAP_FUNCTION(getElement)(BORROW(struct NAME*) map, BORROW(ViewString) key) {
  int hash = MAP_FUNCTION(getHash)(key.buffer);
  struct ELEMENT* element = MAP_FUNCTION(getElementByHash)(map, hash);
  if (!element) return null;
  struct ELEMENT* next = element->next;
  if (next && next->hash == hash) {
    do {
      if (ViewStrings_equals(key, ViewString_by(element->key))) {
        return element;
      }
      element = element->next;
    } while (element && element->hash == hash);
  }
  else {
    if (ViewStrings_equals(key, ViewString_by(element->key))) {
      return element;
    }
  }
  return null;
}

type_errno(TYPE*) MAP_FUNCTION(get)(BORROW(struct NAME*) map, BORROW(ViewString) key) {
  struct ELEMENT* element = MAP_FUNCTION(getElement)(map, key);
  if (element) {
    errno = 0; return & element->value;
  }
  errno = 1; return null;
}
bool MAP_FUNCTION(contains)(BORROW(struct NAME*) map, BORROW(ViewString) key) {
  struct ELEMENT* element = MAP_FUNCTION(getElement)(map, key);
  return (bool) element;
}
type_errno(OWNER(TYPE)) MAP_FUNCTION(set)(struct NAME* map, BORROW(ViewString) key, OWNER(TYPE) value) {
  int hash = MAP_FUNCTION(getHash)(key.buffer);
  struct ELEMENT* hashElement = MAP_FUNCTION(getElementByHash)(map, hash);

  if (!hashElement) {
    struct ELEMENT* newElement = A_xloc(sizeof(struct ELEMENT));
    newElement->key = String_copy(key);
    newElement->hash = hash;
    newElement->value = value;
    newElement->next = null;
    struct ELEMENT* last = map->last;
    if (last) {
      last->next = newElement;
      map->last = newElement;
    }
    else {
      map->first = newElement;
      map->last = newElement;
    }
    map->size++;
    
    errno = 0; return NULLV;
  }

  struct ELEMENT* element = hashElement;
  do {
    if (ViewStrings_equals(key, ViewString_by(element->key))) {
      TYPE oldValue = element->value;
      element->value = value;
      errno = 1; return oldValue;
    }
    element = element->next;
  } while (element && element->hash == hash);

  struct ELEMENT* newElement = A_xloc(sizeof(struct ELEMENT));
  newElement->key = String_copy(key);
  newElement->hash = hash;
  newElement->value = value;

  newElement->next = hashElement->next;
  hashElement->next = newElement;
  map->size++;
  errno = 0; return NULLV;
}
type_errno(OWNER(TYPE)) MAP_FUNCTION(setByOwnKey)(struct NAME* map, OWNER(String) key, OWNER(TYPE) value) {
  int hash = MAP_FUNCTION(getHash)(key.buffer);
  struct ELEMENT* hashElement = MAP_FUNCTION(getElementByHash)(map, hash);

  if (!hashElement) {
    struct ELEMENT* newElement = A_xloc(sizeof(struct ELEMENT));
    newElement->key = key;
    newElement->hash = hash;
    newElement->value = value;
    newElement->next = null;
    struct ELEMENT* last = map->last;
    if (last) {
      last->next = newElement;
      map->last = newElement;
    }
    else {
      map->first = newElement;
      map->last = newElement;
    }
    map->size++;
    
    errno = 0; return NULLV;
  }

  struct ELEMENT* element = hashElement;
  do {
    if (Strings_equals(key, element->key)) {
      TYPE oldValue = element->value;
      element->value = value;
      errno = 1; return oldValue;
    }
    element = element->next;
  } while (element && element->hash == hash);

  struct ELEMENT* newElement = A_xloc(sizeof(struct ELEMENT));
  newElement->key = key;
  newElement->hash = hash;
  newElement->value = value;

  newElement->next = hashElement->next;
  hashElement->next = newElement;
  map->size++;
  errno = 0; return NULLV;
}
type_errno(OWNER(TYPE)) MAP_FUNCTION(remove)(struct NAME* map, BORROW(ViewString) key) {
  int hash = MAP_FUNCTION(getHash)(key.buffer);
  struct ELEMENT* element = map->first;
  struct ELEMENT* prev = null;
  while (element) {
    if (element->hash == hash) {
      do {
        if (ViewStrings_equals(key, ViewString_by(element->key))) {
          TYPE value = element->value;

          if (prev) prev->next = element->next;
          else if (map->first == element) map->first = element->next;
          if (map->last == element) map->last = prev;

          String_free(&element->key);
          A_free(element);

          map->size--;
          errno = 0; return value;
        }
        element = element->next;
      } while (element);
      errno = 2; return NULLV;
    }
    prev = element;
    element = element->next;
  }
  errno = 1; return NULLV;
}
void MAP_FUNCTION(freeElements)(struct NAME* map) {
  #ifdef FREEFUN
    struct ELEMENT* element = map->first;
    while (element) {
      FREEFUN(&element->value);
      element = element->next;
    }
  #endif
}
void MAP_FUNCTION(free)(struct NAME* map) {
  struct ELEMENT* element = map->first;
  while (element) {
    struct ELEMENT* next = element->next;
    String_free(&element->key);
    A_free(element);
    element = next;
  }
}
void MAP_FUNCTION(delete)(struct NAME* map) {
  MAP_FUNCTION(free)(map);
  map->size = 0;
  map->first = null;
  map->last = null;
}

#undef ELEMENT
#undef MAP_FUNCTION
