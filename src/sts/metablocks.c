#include "metablocks.h"

#define MAP_NAME Sts_MetaRegexLinks
#define MAP_TYPE Sts_MetaRegex
#define MAP_NULLV (Sts_MetaRegex) {0}
#define MAP_FREEFUN Sts_MetaRegex_free
#include "gmap.c.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_FREEFUN

#define MAP_NAME Sts_MetaEvents
#define MAP_TYPE Sts_MetaEvent
#define MAP_NULLV (Sts_MetaEvent) {0}
#define MAP_FREEFUN Sts_MetaEvent_free
#include "gmap.c.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_FREEFUN

#define MAP_NAME Sts_MetaElementVariables
#define MAP_TYPE Sts_MetaElementVariable
#define MAP_NULLV (Sts_MetaElementVariable) {0}
#define MAP_FREEFUN Sts_MetaElementVariable_free
#include "gmap.c.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_FREEFUN

#define MAP_NAME Sts_MetaElementStaticParams
#define MAP_TYPE Sts_MetaElementStaticParam
#define MAP_NULLV (Sts_MetaElementStaticParam) {0}
#define MAP_FREEFUN Sts_MetaElementStaticParam_free
#include "gmap.c.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_FREEFUN

#define PMAP_NAME Sts_OwnedMetaTokens
#define PMAP_TYPE Sts_MetaToken
#define PMAP_FREEFUN Sts_MetaToken_free
#define PMAP_BASE_MAP Map
#include "pmap.c.h"
#undef PMAP_NAME
#undef PMAP_TYPE
#undef PMAP_FREEFUN
#undef PMAP_BASE_MAP

#define PMAP_NAME Sts_MetaTokens
#define PMAP_TYPE weak Sts_MetaToken
#undef PMAP_FREEFUN
#define PMAP_BASE_MAP Map
#include "pmap.c.h"
#undef PMAP_NAME
#undef PMAP_TYPE
#undef PMAP_BASE_MAP

#define PMAP_NAME Sts_OwnedMetaZonesMap
#define PMAP_TYPE Sts_MetaZone
#define PMAP_FREEFUN Sts_MetaZone_free
#define PMAP_BASE_MAP Map
#include "pmap.c.h"
#undef PMAP_NAME
#undef PMAP_TYPE
#undef PMAP_FREEFUN
#undef PMAP_BASE_MAP

#define PLIST_NAME Sts_MetaZones
#define PLIST_TYPE WEAK(Sts_MetaZone)
#undef PLIST_FREEFUN
#define PLIST_BASE_LIST List
#include "plist.c.h"
#undef PLIST_NAME
#undef PLIST_TYPE
#undef PLIST_BASE_LIST

#define LIST_NAME Sts_MetaDeclarationValueList
#define LIST_TYPE Sts_MetaDeclarationValue
#define LIST_NULLV (Sts_MetaDeclarationValue) {0}
#define LIST_FREEFUN Sts_MetaDeclarationValue_free
#include "glist.c.h"
#undef LIST_NAME
#undef LIST_TYPE
#undef LIST_NULLV
#undef LIST_FREEFUN

#define PLIST_NAME Sts_MetaDeclarationValueWeakList
#define PLIST_TYPE weak Sts_MetaDeclarationValue
#undef PLIST_FREEFUN
#define PLIST_BASE_LIST List
#include "plist.c.h"
#undef PLIST_NAME
#undef PLIST_TYPE
#undef PLIST_BASE_LIST

#define LIST_NAME Sts_MetaLineSuperRegexDeclarationElements
#define LIST_TYPE Sts_MetaLineSuperRegexDeclarationElement
#define LIST_NULLV (Sts_MetaLineSuperRegexDeclarationElement) {0}
#define LIST_FREEFUN Sts_MetaLineSuperRegexDeclarationElement_free
#include "glist.c.h"
#undef LIST_NAME
#undef LIST_TYPE
#undef LIST_NULLV
#undef LIST_FREEFUN

#define PLIST_NAME Sts_MetaLineDeclarationList
#define PLIST_TYPE Sts_MetaLineDeclaration
#define PLIST_FREEFUN Sts_MetaLineDeclaration_free
#define PLIST_BASE_LIST List
#include "plist.c.h"
#undef PLIST_NAME
#undef PLIST_TYPE
#undef PLIST_FREEFUN
#undef PLIST_BASE_LIST

#define LIST_NAME Sts_MetaDeclarationExtendElementList
#define LIST_TYPE Sts_MetaDeclarationExtendElement
#define LIST_NULLV (Sts_MetaDeclarationExtendElement) {0}
#define LIST_FREEFUN Sts_MetaDeclarationExtendElement_free
#include "glist.c.h"
#undef LIST_NAME
#undef LIST_TYPE
#undef LIST_NULLV
#undef LIST_FREEFUN

#define LIST_NAME Sts_MetaDeclarations
#define LIST_TYPE Sts_MetaDeclaration
#define LIST_NULLV (Sts_MetaDeclaration) {0}
#define LIST_FREEFUN Sts_MetaDeclaration_free
#include "glist.c.h"
#undef LIST_NAME
#undef LIST_TYPE
#undef LIST_NULLV
#undef LIST_FREEFUN


void Sts_MetaRegex_init(Sts_MetaRegex* metaRegex, owner String regex) {
  metaRegex->regex = regex;
}
void Sts_MetaRegex_free(Sts_MetaRegex* metaRegex) {
  String_free(&metaRegex->regex);
}

void Sts_MetaEvent_init(Sts_MetaEvent* event, owner String code) {
  event->code = code;
}
void Sts_MetaEvent_free(Sts_MetaEvent* event) {
  String_free(&event->code);
}

void Sts_MetaElementVariable_init(Sts_MetaElementVariable* variable) {
  // todo
}
void Sts_MetaElementVariable_free(Sts_MetaElementVariable* variable) {
  Stss_Type_free(&variable->type);
  Stss_UntypeValue_free(variable->value);
}

void Sts_MetaElementStaticParam_init(Sts_MetaElementStaticParam* staticParam) {
  // todo
}
void Sts_MetaElementStaticParam_free(Sts_MetaElementStaticParam* staticParam) {
  Stss_Type_free(&staticParam->type);
  Stss_UntypeValue_free(staticParam->value);
}

void Sts_MetaElement_init(Sts_MetaElement* element, owner String name) {
  element->name = name;
  Sts_MetaElementStaticParams_init(&element->params, 1);
  Sts_MetaElementVariables_init(&element->variables, 1);
  Sts_MetaEvents_init(&element->events, 1);
}
void Sts_MetaElement_free(Sts_MetaElement* element) {
  String_free(&element->name);
  Sts_MetaElementStaticParams_freeElements(&element->params);
  Sts_MetaElementStaticParams_free(&element->params);
  Sts_MetaElementVariables_freeElements(&element->variables);
  Sts_MetaElementVariables_free(&element->variables);
  Sts_MetaEvents_freeElements(&element->events);
  Sts_MetaEvents_free(&element->events);
}

void Sts_MetaToken_init(Sts_MetaToken* token, owner String name) {
  Sts_MetaElement_init((Sts_MetaElement*) token, name);
}
void Sts_MetaToken_free(Sts_MetaToken* token) {
  Sts_MetaElement_free((Sts_MetaElement*) token);
}

void Sts_MetaZone_init(Sts_MetaZone* zone, owner String name) {
  Sts_MetaElement_init((Sts_MetaElement*) zone, name);
  Sts_MetaTokens_init(&zone->tokens, 16);
  Sts_MetaZones_init(&zone->expandZones, 1);
}
void Sts_MetaZone_free(Sts_MetaZone* zone) {
  Sts_MetaElement_free((Sts_MetaElement*) zone);
  Sts_MetaTokens_freeElements(&zone->tokens);
  Sts_MetaTokens_free(&zone->tokens);
  Sts_MetaZones_freeElements(&zone->expandZones);
  Sts_MetaZones_free(&zone->expandZones);
}

void Sts_MetaFile_init(Sts_MetaFile* metaFile) {
  Sts_MetaDeclarationFile_init(&metaFile->declarationFile);
  Sts_MetaRegexLinks_init(&metaFile->regexes, 256);
  Sts_OwnedMetaZonesMap_init(&metaFile->zones, 256);
  Sts_OwnedMetaTokens_init(&metaFile->tokens, 256);
  metaFile->mainZone = null;
  metaFile->properties.name = (String) {0};
  metaFile->properties.sources = (Sources) {0};
}
void Sts_MetaFile_free(Sts_MetaFile* metaFile) {
  Sts_MetaDeclarationFile_free(&metaFile->declarationFile);
  Sts_MetaRegexLinks_freeElements(&metaFile->regexes);
  Sts_MetaRegexLinks_free(&metaFile->regexes);
  Sts_OwnedMetaZonesMap_freeElements(&metaFile->zones);
  Sts_OwnedMetaZonesMap_free(&metaFile->zones);
  Sts_OwnedMetaTokens_freeElements(&metaFile->tokens);
  Sts_OwnedMetaTokens_free(&metaFile->tokens);
  String_free(&metaFile->properties.name);
  Sources_free(&metaFile->properties.sources);
}


void_errno Sts_MetaFile_regZone(Sts_MetaFile* metaFile, owner Sts_MetaZone* zone) {
  if (Sts_OwnedMetaZonesMap_contains(&metaFile->zones, String_toConst(zone->name))) {
    errno = 1; return;
  }
  Sts_OwnedMetaZonesMap_set(&metaFile->zones, String_toConst(zone->name), zone);
  errno = 0; return;
}
Sts_MetaZone* Sts_MetaFile_getZone(Sts_MetaFile* metaFile, ViewString name) {
  return Sts_OwnedMetaZonesMap_get(&metaFile->zones, ConstString_new(name.buffer, name.size, false));
}
Sts_MetaZone* Sts_MetaFile_getOrCreateZone(Sts_MetaFile* metaFile, ViewString name) {
  ConstString key = ConstString_new(name.buffer, name.size, false);
  Sts_MetaZone* zoneP = Sts_OwnedMetaZonesMap_get(&metaFile->zones, key);
  if (errno != 0 || zoneP == null) {
    Sts_MetaZone* zone = A_loc(sizeof(Sts_MetaZone));
    Sts_MetaZone_init(zone, String_copy(name));
    Sts_OwnedMetaZonesMap_set(&metaFile->zones, key, zone);
    return zone;
  }
  return zoneP;
}
void_errno Sts_MetaFile_delZone(Sts_MetaFile* metaFile, ViewString name) {
  Sts_OwnedMetaZonesMap_remove(&metaFile->zones, ConstString_new(name.buffer, name.size, false));
}

void_errno Sts_MetaFile_regToken(Sts_MetaFile* metaFile, owner Sts_MetaToken* token) {
  if (Sts_OwnedMetaTokens_contains(&metaFile->tokens, String_toConst(token->name))) {
    errno = 1; return;
  }
  Sts_OwnedMetaTokens_set(&metaFile->tokens, String_toConst(token->name), token);
  errno = 0; return;
}
Sts_MetaToken* Sts_MetaFile_getToken(Sts_MetaFile* metaFile, ViewString name) {
  return Sts_OwnedMetaTokens_get(&metaFile->tokens, ConstString_new(name.buffer, name.size, false));
}
void_errno Sts_MetaFile_delToken(Sts_MetaFile* metaFile, ViewString name) {
  Sts_OwnedMetaTokens_remove(&metaFile->tokens, ConstString_new(name.buffer, name.size, false));
}
