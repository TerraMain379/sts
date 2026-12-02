#include "utils.h"

#include <stdlib.h>
#include <string.h>

inline void Utils_memmove(void* dest, const void* src, size_t len) {
  memmove(dest, src, len);
}
inline void Utils_memcpy(void* dest, const void* src, size_t len) {
  memcpy(dest, src, len);
}
inline void Utils_memset(void* ptr, int value, size_t length) {
  memset(ptr, value, length);
}
void_errno Utils_strcpy(char* dest, size_t destSize, const char* src, const size_t srcSize) {
  if (dest == null || src == null) {
    errno = 1; return;
  }
  if (destSize == 0 || srcSize == 0) {
    if (destSize > 0) dest[0] = '\0';
    errno = 0; return;
  }
  size_t size = destSize - 1 < srcSize
    ? destSize - 1
    : srcSize;

  char* res = memccpy(dest, src, '\0', size);

  if (res == null) {
    dest[size] = '\0';
  }
  errno = 0; return;
}
int Utils_atoi(const char* string) {
  return atoi(string);
}
type_errno(long) Utils_strtol(const char* string, int basis, char** retEndPtr) {
  errno = 0;
  return strtol(string, retEndPtr, basis);
}
size_t Utils_getLen(const char* str) {
  if (!str) return 0;
  return strlen(str);
}
