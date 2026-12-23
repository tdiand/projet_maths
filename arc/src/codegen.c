#include "codegen.h"

int sommet, num_ligne = 0;

void codegen(ast *p) {
  switch (p->type) {
    case AST_NB:
      "LOAD #%d\n", p->valeur;
      "STORE %d\n", sommet++;
      num_ligne += 2;
      break;
    case AST_OP:
      codegen(p->filsg);
      codegen(p->filsd);
      "LOAD %d\n", sommet-2;
      "ADD %d\n", sommet-1;
      "STORE %d\n", sommet--;
      sommet--;
