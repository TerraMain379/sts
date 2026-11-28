#pragma once

#include "metaparser.h"

void Elements_parseRegexLink(Sts_MetaParser_Context* ctx, Sts_MetaNamespaceDeclaration* namespaceDec);
void Elements_parseSetMainZone(Sts_MetaParser_Context* ctx, Sts_MetaNamespaceDeclaration* namespaceDec);
void Elements_parseZone(Sts_MetaParser_Context* ctx, Sts_MetaNamespaceDeclaration* namespaceDec);
void Elements_parseToken(Sts_MetaParser_Context* ctx, Sts_MetaNamespaceDeclaration* namespaceDec);
void Elements_parseGroup(Sts_MetaParser_Context* ctx, Sts_MetaNamespaceDeclaration* namespaceDec);
