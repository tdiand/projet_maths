#ifndef AST_H
#define AST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Macros de couleurs pour PrintAst (si elles sont déjà dans un autre .h de ton TP, garde ton #include à la place) */
#define TXT_NULL  "\x1b[0m"
#define TXT_BOLD  "\x1b[1m"
#define TXT_BLUE  "\x1b[34m"
#define BKG_GREEN "\x1b[42m"
#define BKG_GRAY  "\x1b[47m"

enum {
  AST_NB = 256,
  AST_OP,
  AST_ID,
  AST_AFFECT,
  AST_DECLA,
  AST_INIT,
  AST_L_INIT,
  AST_L_INST,
  AST_LIRE,
  AST_ECRIRE,
  AST_TQ,
  AST_OP_BOOL
};

typedef struct ast {
  int type;
  char type_str[32];
  int valeur;
  int op;
  char id[32];
  int codelen;
  struct ast *filsg;
  struct ast *filsd;
} ast;

ast *InitNoeud(void);
ast *CreerFeuilleNB(int nb);
ast *CreerNoeudOP(int op, ast *p1, ast *p2);
ast *CreerNoeudOP_BOOL(int op, ast *p1, ast *p2);
ast *CreerFeuilleID(char *id);
ast *CreerNoeudAFFECT(int op, char *id, ast *p2);
ast *CreerNoeudINIT(int op, char *id, ast *p2);
ast *CreerNoeudL_INIT(ast *p1, ast *p2);
ast *CreerNoeudDECLA(ast *p1, ast *p2);
ast *CreerNoeudL_INST(ast *p1, ast *p2);
ast *CreerFeuilleLIRE(void);
ast *CreerNoeudECRIRE(ast *p1);
ast *CreerNoeudTQ(ast *cond, ast *corps);

void FreeAst(ast *p);
void PrintAst(ast *p);
void ErrorAst(const char *errmsg);

#endif
