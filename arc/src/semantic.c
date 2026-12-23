#include "tabsymb.h"
#include <stdio.h>
#include <string.h>

void semantic(ast *p) {
  switch(p->type) {
    case AST_DECLA:
      semantic(p->filsg);
      semantic(p->filsd);
      break;
    case AST_INIT:
      printf("Gère la déclaration de la variable %s", p->id);
      break;
    p->filsg = CreerNoeudL_INIT(p2);
  }
  return p;
}
