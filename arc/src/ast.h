#ifndef AST_H
#define AST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define  TXT_RED    "\x1b[31m"
#define  TXT_GREEN  "\x1b[32m"
#define  TXT_BLUE   "\x1b[34m"
#define  BKG_GREEN  "\x1b[48;2;30;60;30m" //48: bkg 2:rgb 40;60;40: RGB
#define  BKG_GRAY   "\x1b[48;2;60;60;60m" //48: bkg 2:rgb 40;60;40: RGB
#define  TXT_BOLD   "\x1b[1m"
#define  TXT_NULL   "\x1b[0m"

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
  AST_SI,
  AST_OP_BOOL
};

typedef struct ast {
  // Le type du noeud et son nom sous forme de chaine de caractère
  int type;
  char type_str[32];
  // Le champ <valeur> pour les feuilleNB
  int valeur;
  int op;
  char id[32];
  int codelen;
  struct ast *filsg;
  struct ast *filsd;
  struct ast *filssinon;
} ast;

ast *InitNoeud();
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
ast * CreerNoeudSI(ast *cond, ast *alors, ast *sinon);

void FreeAst(ast *p);

void PrintAst(ast *p);
void ErrorAst(const char *errmsg);

#endif
