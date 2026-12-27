#include "codegen.h"

int num_ligne = 0;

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
    case AST_TQ:
      codegen(p->filsg);
      "JUMZ %d\n", num_ligne + p->filsg->codelen + p->filsd->codelen + 3;
      codegen(p->filsd);
      "JUMP %d\n", num_ligne;
      num_ligne +=;
  }
}
