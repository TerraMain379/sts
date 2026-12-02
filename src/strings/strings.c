#include "strings.h"

#include "allocator.h"

ViewString ViewString_new(const char* buffer, size_t size) {
  return (ViewString) {
    .buffer = buffer,
    .size = size
  };
}
ViewString ViewString_of(const char* buffer) {
  return (ViewString) {
    .buffer = buffer,
    .size = Utils_getLen(buffer)
  };
}

ConstString ConstString_new(const owner char* buffer, size_t size, bool bufferOnHeap) {
  return (ConstString) {
    .buffer = buffer,
    .size = size,
    .bufferOnHeap = bufferOnHeap
  };
}
ConstString ConstString_of(const owner char* buffer) {
  return (ConstString) {
    .buffer = buffer,
    .size = Utils_getLen(buffer),
    .bufferOnHeap = true
  };
}
ConstString ConstString_ofStack(const owner char* buffer) {
  return (ConstString) {
    .buffer = buffer,
    .size = Utils_getLen(buffer),
    .bufferOnHeap = false
  };
}
type_errno(ConstString) ConstString_by(const char* buffer) {
  size_t size = Utils_getLen(buffer);
  if (size == 0) {
    errno = 1; return (ConstString) {
      .buffer = null,
      .size = 0,
      .bufferOnHeap = false,
    };
  }
  owner char* newBuffer = A_xloc(sizeof(char)*(size+1));
  Utils_strcpy(newBuffer, size+1, buffer, size+1);
  errno = 0; return (ConstString) {
    .buffer = newBuffer,
    .size = size,
    .bufferOnHeap = true
  };
}
ConstString ConstString_copy(const ViewString vstring) {
  size_t size = vstring.size;
  owner char* newBuffer = A_xloc(sizeof(char)*(size+1));
  Utils_strcpy(newBuffer, size+1, vstring.buffer, size+1);
  errno = 0; return (ConstString) {
    .buffer = newBuffer,
    .size = size,
    .bufferOnHeap = true
  };
}
ConstString ConstString_copyPtr(const ViewString* vstring) {
  size_t size = vstring->size;
  owner char* newBuffer = A_xloc(sizeof(char)*(size+1));
  Utils_strcpy(newBuffer, size+1, vstring->buffer, size+1);
  return (ConstString) {
    .buffer = newBuffer,
    .size = size,
    .bufferOnHeap = true
  };
}
ConstString ConstString_copyConstString(const ConstString cstring) {
  return ConstString_copy(ConstString_to(cstring));
}
ConstString ConstString_copyConstStringPtr(const ConstString* cstring) {
  return ConstString_copyPtr((const ViewString*) cstring);
}

String String_new(owner char* buffer, size_t size, bool bufferOnHeap) {
  return (String) {
    .buffer = buffer,
    .size = size,
    .bufferOnHeap = bufferOnHeap
  };
}
String String_of(owner char* buffer) {
  return (String) {
    .buffer = buffer,
    .size = Utils_getLen(buffer),
    .bufferOnHeap = true
  };
}
String String_ofStack(owner char* buffer) {
  return (String) {
    .buffer = buffer,
    .size = Utils_getLen(buffer),
    .bufferOnHeap = false
  };
}
type_errno(String) String_by(const char* buffer) {
  size_t size = Utils_getLen(buffer);
  if (size == 0) {
    errno = 1; return (String) {
      .buffer = 0,
      .size = -1,
      .bufferOnHeap = false,
    };
  }
  owner char* newBuffer = A_xloc(sizeof(char)*(size+1));
  Utils_strcpy(newBuffer, size+1, buffer, size+1);
  errno = 0; return (String) {
    .buffer = newBuffer,
    .size = size,
    .bufferOnHeap = true
  };
}
String String_copy(const ViewString string) {
  size_t size = string.size;
  owner char* newBuffer = A_xloc(sizeof(char)*(size+1));
  Utils_strcpy(newBuffer, size+1, string.buffer, size+1);
  errno = 0; return (String) {
    .buffer = newBuffer,
    .size = size,
    .bufferOnHeap = true
  };
}
String String_copyPtr(const ViewString* string) {
  size_t size = string->size;
  owner char* newBuffer = A_xloc(sizeof(char)*(size+1));
  Utils_strcpy(newBuffer, size+1, string->buffer, size+1);
  errno = 0; return (String) {
    .buffer = newBuffer,
    .size = size,
    .bufferOnHeap = true
  };
}
String String_copyString(const String string) {
  return String_copy(String_to(string));
}
String String_copyStringPtr(const String* string) {
  return String_copyPtr((const ViewString*) string);
}


ViewString ConstString_to(const ConstString cstring) {
  return (ViewString) {
    .buffer = cstring.buffer,
    .size = cstring.size,
  };
}
ViewString String_to(const String string) {
  return (ViewString) {
    .buffer = string.buffer,
    .size = string.size,
  };
}
ConstString String_toConst(const String string) {
  return (ConstString) {
    .buffer = string.buffer,
    .size = string.size,
    .bufferOnHeap = string.bufferOnHeap,
  };
}

void ViewString_free(ViewString* vstring) { }
void ViewString_delete(ViewString* vstring) {
  vstring->buffer = null;
  vstring->size = 0;
}
void ConstString_free(ConstString* cstring) {
  if (cstring->bufferOnHeap) A_free(cstring->buffer);
}
void ConstString_delete(ConstString* cstring) {
  if (cstring->bufferOnHeap) A_free(cstring->buffer);
  cstring->buffer = null;
  cstring->size = 0;
  cstring->bufferOnHeap = false;
}
void String_free(String* string) {
  if (string->bufferOnHeap) A_free(string->buffer);
}
void String_delete(String* string) {
  if (string->bufferOnHeap) A_free(string->buffer);
  string->buffer = null;
  string->bufferOnHeap = false;
  string->size = 0;
}

bool ViewStrings_equals(const ViewString vstring1, const ViewString vstring2) {
  if (vstring1.size != vstring2.size) return false;
  const weak char* buffer1 = vstring1.buffer;
  const weak char* buffer2 = vstring2.buffer;
  for (size_t i = 0; i < vstring1.size; i++) {
    if (buffer1[i] != buffer2[i]) {
      return false;
    }
  }
  return true;
}
bool ConstStrings_equals(const ConstString cstring1, const ConstString cstring2) {
  return ViewStrings_equals(
    ConstString_to(cstring1),
    ConstString_to(cstring2)
  );
}
bool Strings_equals(const String string1, const String string2) {
  return ViewStrings_equals(
    String_to(string1),
    String_to(string2)
  );
}
