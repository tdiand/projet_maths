#include "tabsymb.h"
#include <stdio.h>
#include <string.h>
#include "semantic.h"

void semantic(ast *p) {
  if (p == NULL) return;

  switch (p->type) {
    case AST_NB:
      p->codelen = 2; // LOAD #val ; STORE sommet
      break;

    case AST_ID:
      adresse_var(p->id); 
      p->codelen = 2;
      break;

    case AST_OP:
      if (p->filsd == NULL) {
        semantic(p->filsg);
        p->codelen = p->filsg->codelen + 3; // LOAD #0, SUB, STORE
      }    
      else {
        semantic(p->filsg);
        semantic(p->filsd);
        p->codelen = p->filsg->codelen + p->filsd->codelen + 3;
      }
      break;

    case AST_OP_BOOL:
      semantic(p->filsg);
      semantic(p->filsd);
      p->codelen = p->filsg->codelen + p->filsd->codelen + 7;
      break;

    case AST_AFFECT:
      adresse_var(p->filsd->id); // vérifie la variable cible
      semantic(p->filsg);
      p->codelen = p->filsg->codelen + 1; // STORE addr
      break;

    case AST_TQ:
      semantic(p->filsg);
      semantic(p->filsd);
      p->codelen = p->filsg->codelen + p->filsd->codelen + 2; // JUMZ ; JUMP
      break;

    case AST_L_INST:
      semantic(p->filsg);
      semantic(p->filsd);
      p->codelen = (p->filsg ? p->filsg->codelen : 0) + (p->filsd ? p->filsd->codelen : 0);
      break;

    case AST_LIRE:
      p->codelen = 2; // READ ; STORE sommet
      break;

    case AST_ECRIRE:
      semantic(p->filsg);
      p->codelen = p->filsg->codelen + 1; // code(EXP) ; WRITE
      break;

    case AST_DECLA:
    case AST_L_INIT:
      semantic(p->filsg);
      semantic(p->filsd);
      break;

    case AST_INIT:
      if (p->filsg != NULL) {      // VAR x = EXP;
        semantic(p->filsg);        // vérifie EXP avant d'enregistrer x
        ajouter_var(p->filsd->id);
        p->codelen = p->filsg->codelen + 1;
      }
      else {                     // VAR x;
        ajouter_var(p->filsd->id);
        p->codelen = 0;
      }
      break;

    default:
      fprintf(stderr, "erreur (semantic): noeud %s non géré\n", p->type_str);
      exit(1);
  }
}

