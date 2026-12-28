#ifndef AST_H
#define AST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define  TXT_RED    "\x1b[31m"
#define  TXT_GREEN  "\x1b[32m"
#define  TXT_BLUE   "\x1b[34m"
#define  BKG_GREEN  "\x1b[48;2;30;60;30m" //48: bkg 2:rgb 40;60;40: RGB
#define  BKG_GRAY  "\x1b[48;2;60;60;60m" //48: bkg 2:rgb 40;60;40: RGB
#define  TXT_BOLD   "\x1b[1m"
#define  TXT_NULL   "\x1b[0m"

enum {
  AST_NB = 256,
  AST_ID,
  AST_LIRE,
  AST_OP,
  AST_UNAIRE,
  AST_AFFECT,
  AST_ECRIRE,
  AST_SI,
  AST_TQ,
  AST_DECL,
  AST_LISTE,
  AST_PROG
};

typedef struct ast{
  // Le type du noeud et son nom sous forme de chaine de caractère
  int  type;
  char type_str[32];
  // Le champ <valeur> pour les feuilleNB
  int valeur;
  int op;
  char id[64];
  int codelen;
  int line; // ligne erreur semantique

  struct ast *filsg;
  struct ast *filsd;
} ast;

// Ajouter les fonctions ici:
ast * InitNoeud();
ast * CreerFeuilleNB(int nb);

ast * CreerFeuilleID(const char *id, int line);
ast * CreerFeuilleLire(int line);
ast * CreerNoeudOp(int op, ast *g, ast *d, int line);
ast * CreerNoeudUnaire(ast *e, int line);
ast * CreerNoeudAffect(const char *id, ast *exp, int line);
ast * CreerNoeudEcrire(ast *exp, int line);
ast * CreerNoeudSi(ast *cond, ast *alors, ast *sinon, int line);
ast * CreerNoeudTantQue(ast *cond, ast *corps, int line);
ast * CreerNoeudDecl(const char *id, int line);
ast * CreerNoeudListe(ast *elem, ast *suivant);
ast * CreerNoeudProg(const char *nom, ast *decls, ast *corps);

void FreeAst(ast * p);

void PrintAst(ast * p);
void ErrorAst(const char * errmsg);


#endif
