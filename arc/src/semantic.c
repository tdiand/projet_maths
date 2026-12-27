#include "tabsymb.h"
#include <stdio.h>
#include <string.h>
#include "semantic.h"

void semantic_code(ast *p) {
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
      semantic_code(p->filsg);
      semantic_code(p->filsd);
      p->codelen = p->filsg->codelen + p->filsd->codelen + 3; // LOAD ; OP ; STORE
      break;

    case AST_AFFECT:
      adresse_var(p->filsd->id); // vérifie la variable cible
      semantic_code(p->filsg);
      p->codelen = p->filsg->codelen + 1; // STORE addr
      break;

    case AST_TQ:
      semantic_code(p->filsg);
      semantic_code(p->filsd);
      p->codelen = p->filsg->codelen + p->filsd->codelen + 2; // JUMZ ; JUMP
      break;

    default:
      fprintf(stderr, "erreur semantique: noeud %s inattendu dans le code\n", p->type_str);
      exit(1);
  }
}

void semantic_decla(ast *p) {
  if (p == NULL) return;

  switch (p->type) {
    case AST_DECLA:
    case AST_L_INIT:
      semantic_decla(p->filsg);
      semantic_decla(p->filsd);
      break;

    case AST_INIT: // var x = EXP;
      // vérifie EXP avant d'enregistrer x ('var x = x; pas possible)
      semantic_code(p->filsg);
      ajouter_var(p->filsd->id);
      p->codelen = p->filsg->codelen + 1; // code(EXP) + STORE addr
      break;

    case AST_ID: // var x;
      ajouter_var(p->id);
      p->codelen = 0;
      break;

    default:
      fprintf(stderr, "erreur semantique: noeud %s inattendu dans les declarations\n", p->type_str);
      exit(1);
  }
}
