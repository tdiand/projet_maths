#include "codegen.h"
#include "tabsymb.h"
#include "ast.h"
#include "parser.h"
#include <stdio.h>
#include <stdlib.h>

extern FILE *exefile;

static int num_ligne = 0;
static int sommet = 1;

void init_codegen(void) {
  num_ligne = 0;
  sommet = nombre_variables() + 1;
}

void codegen(ast *p) {
  if (p == NULL) return;

  switch (p->type) {
    case AST_NB:
      fprintf(exefile, "LOAD #%d\n", p->valeur);
      fprintf(exefile, "STORE %d\n", sommet++);
      num_ligne += 2;
      break;

    case AST_ID:
      fprintf(exefile, "LOAD %d\n", adresse_var(p->id));
      fprintf(exefile, "STORE %d\n", sommet++);
      num_ligne += 2;
      break;

    case AST_OP:
      if (p->filsd == NULL) {
        if (p->op == '-') {
          codegen(p->filsg);
          fprintf(exefile, "LOAD #0\n");
          fprintf(exefile, "SUB %d\n", sommet - 1);
          fprintf(exefile, "STORE %d\n", sommet - 1);
          num_ligne += 3;
        }
      }
      else {
        codegen(p->filsg);
        codegen(p->filsd);
        fprintf(exefile, "LOAD %d\n", sommet - 2);
        switch (p->op) {
          case '+': 
	    fprintf(exefile, "ADD %d\n", sommet - 1);
	    break;
          case '-':
	    fprintf(exefile, "SUB %d\n", sommet - 1); 
	    break;
          case '*': 
	    fprintf(exefile, "MUL %d\n", sommet - 1);
	    break;
          case '/':
	    fprintf(exefile, "DIV %d\n", sommet - 1);
	    break;
          case '%':
	    fprintf(exefile, "MOD %d\n", sommet - 1);
	    break;
          default:
            fprintf(stderr, "erreur (codegen): opérateur de comparaison %d non géré\n", p->op);
            exit(1);
        }
        fprintf(exefile, "STORE %d\n", sommet - 2);
        sommet--;
        num_ligne += 3;
      }
      break;

    case AST_OP_BOOL: {
      const char *inst;
      int saut, nonsaut;
      codegen(p->filsg);
      codegen(p->filsd);
      sommet--;
      switch (p->op) {
        case EGAL:  
	  inst = "JUMZ";
	  saut = 1;
	  nonsaut = 0;
	  break;
        case DIFF:
	  inst = "JUMZ";
	  saut = 0;
	  nonsaut = 1;
	  break;
        case INF:
	  inst = "JUML";
	  saut = 1;
	  nonsaut = 0;
	  break;
	case SUP:
	  inst = "JUMG";
	  saut = 1;
	  nonsaut = 0;
	  break;
	case INFEG:
	  inst = "JUMG";
	  saut = 0;
	  nonsaut = 1;
	  break;
	case SUPEG:
	  inst = "JUML";
	  saut = 0;
	  nonsaut = 1;
	  break;
        default:
          fprintf(stderr, "erreur (codegen): operateur de comparaison %d non géré\n", p->op);
          exit(1);
      }
      fprintf(exefile, "LOAD %d\n", sommet - 1);
      fprintf(exefile, "SUB %d\n", sommet);
      fprintf(exefile, "%s %d\n", inst, num_ligne + 5);
      fprintf(exefile, "LOAD #%d\n", nonsaut);
      fprintf(exefile, "JUMP %d\n", num_ligne + 6);
      fprintf(exefile, "LOAD #%d\n", saut);
      fprintf(exefile, "STORE %d\n", sommet - 1);
      num_ligne += 7;
      break;
    }

    case AST_AFFECT: {
      int addr = adresse_var(p->filsd->id);
      codegen(p->filsg);
      if (p->filsg->type != AST_AFFECT) {
        sommet--;
      }
      fprintf(exefile, "STORE %d\n", addr);
      num_ligne++;
      break;
    }

    case AST_TQ: {
      int debut = num_ligne;
      int len_corps = (p->filsd != NULL) ? p->filsd->codelen : 0;
      codegen(p->filsg);
      sommet--;
      fprintf(exefile, "JUMZ %d\n", num_ligne + len_corps + 2);
      num_ligne++;
      codegen(p->filsd);
      fprintf(exefile, "JUMP %d\n", debut);
      num_ligne++;
      break;
    }

    case AST_L_INST:
      codegen(p->filsg);
      if (p->filsg != NULL &&
          (p->filsg->type == AST_NB || p->filsg->type == AST_ID ||
           p->filsg->type == AST_OP || p->filsg->type == AST_LIRE)) {
        sommet--;
      }
      codegen(p->filsd);
      break;

    case AST_LIRE:
      fprintf(exefile, "READ\n");
      fprintf(exefile, "STORE %d\n", sommet++);
      num_ligne += 2;
      break;

    case AST_ECRIRE:
      codegen(p->filsg);
      sommet--;
      fprintf(exefile, "WRITE\n");
      num_ligne++;
      break;

    case AST_DECLA:
    case AST_L_INIT:
      codegen(p->filsg);
      codegen(p->filsd);
      break;

    case AST_INIT:
      if (p->filsg != NULL) { // seulement si la déclaration a un "= EXP"
        int addr = adresse_var(p->filsd->id);
        codegen(p->filsg);
        sommet--;
        fprintf(exefile, "STORE %d\n", addr);
        num_ligne++;
      }
      break;

    default:
      fprintf(stderr, "erreur (codegen): noeud %s non géré\n", p->type_str);
      exit(1);
  }
}
