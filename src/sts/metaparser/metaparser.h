#pragma once

#include <setjmp.h>

#include "metablocks.h"
#include "utils.h"
#include "iter.h"
#include "viewstringlist.h"
#include "stringlist.h"

typedef struct Sts_MetaParser_Arguments {
  struct {
    String filename;
  } metadata;
  // TODO: write params for parser
} Sts_MetaParser_ParseArgs;

void Sts_MetaParser_ParseArgs_init(Sts_MetaParser_ParseArgs* args);
void Sts_MetaParser_ParseArgs_free(Sts_MetaParser_ParseArgs* args);


typedef struct Sts_MetaParser_ResolveArgs {

} Sts_MetaParser_ResolveArgs;

void Sts_MetaParser_ResolveArgs_init(Sts_MetaParser_ResolveArgs* args);
void Sts_MetaParser_ResolveArgs_free(Sts_MetaParser_ResolveArgs* args);

void_errno Sts_MetaParser_parse(MUT_BORROW(Sts_MetaDeclarationFile*) decFile, Iter iter, Sts_MetaParser_ParseArgs args);
type_errno(Sts_MetaFile*) Sts_MetaParser_resolve(OWNER(Sts_MetaDeclarationFile) decFile, Sts_MetaParser_ResolveArgs args);


#define PNAME Sts_MetaNamespaceDeclarationList
#define PTYPE MUT_WEAK(Sts_MetaNamespaceDeclaration)
#undef PFREEFUN
#define BASE_LIST List
#include "plist.h"
#undef PNAME
#undef PTYPE
#undef BASE_LIST


typedef struct Sts_MetaParser_Context {
  MUT_BORROW(Sts_MetaDeclarationFile*) decFile;
  Iter iter;
  String filename;
  jmp_buf errjmp;
  ViewStringList linkNamesBuffer;
  Sts_MetaNamespaceDeclarationList namespacesBuffer;
} Sts_MetaParser_Context;
size_t Sts_MetaParser_Context_pushLinkNames(Sts_MetaParser_Context* context, BORROW(StringList) pushLinks);
void Sts_MetaParser_Context_popLinkNames(Sts_MetaParser_Context* context, size_t linkNamesNumber);

void Sts_MetaParser_Context_pushNamespace(Sts_MetaParser_Context* context, MUT_WEAK(Sts_MetaNamespaceDeclaration*) namespace);
void Sts_MetaParser_Context_popNamespace(Sts_MetaParser_Context* context);
MUT_WEAK(Sts_MetaNamespaceDeclaration*) Sts_MetaParser_Context_getCurrNamespace(Sts_MetaParser_Context* context);


bool Sts_MetaDeclarationValue_checkForLink(Sts_MetaDeclarationValue* decValue, Sts_MetaParser_Context* context);
Sts_MetaDeclarationValue Sts_MetaDeclarationValue_byName1(String name, Sts_MetaParser_Context* context);
