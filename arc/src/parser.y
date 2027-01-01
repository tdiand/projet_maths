%{
  #include <stdio.h>
  #include <ctype.h>
  #include <stdlib.h>
  #include <string.h>
  
  #include "ast.h"
  #include "tabsymb.h"
  #include "semantic.h"
  #include "codegen.h"

  extern int yylex(void);
  static void print_file_error(char *s, char *errmsg);

  void yyerror(const char *s);

  char srcname[64];
  char exename[64] = "a.out";
  FILE *exefile = NULL;
%}

%union {
  int nb;
  ast *ptr;
  char id[32];
}

%type <ptr> PROG L_DECLA DECLA L_INIT INIT L_INST INST AFFECT EXP EXP_BOOL

%define parse.error detailed
%locations

%token <nb> NB
%token <id> ID
%token VAR DEBUT FIN LIRE ECRIRE ALGO
%token SI ALORS SINON FSI
%token TQ FAIRE FTQ
%token EGAL DIFF INFEG SUPEG INF SUP
%token ET OU NON VRAI FAUX

%right '=' 
%left OU
%left ET
%right NON
%left '+' '-'
%left '*' '/' '%'
%right UNAIRE
%start PROG

%%

PROG: ALGO ID '(' ')' L_DECLA DEBUT L_INST FIN {
        printf("--- ALGO : %s ---\n", $2);
        printf("--- ARBRE DECLARATIONS ---\n");
        PrintAst($5);
        printf("--- ARBRE CODE ---\n");
        PrintAst($7);

        semantic($5);
        semantic($7);
        init_codegen();
        codegen($5);
        codegen($7);
        fprintf(exefile, "STOP\n");

        FreeAst($5);
        FreeAst($7);
      }
;

L_DECLA: DECLA L_DECLA { $$ = CreerNoeudDECLA($1, $2); }
       | %empty        { $$ = NULL; }
;

DECLA: VAR L_INIT ';'  { $$ = $2; }
;

L_INIT: INIT ',' L_INIT { $$ = CreerNoeudL_INIT($1, $3); }
      | INIT            { $$ = CreerNoeudL_INIT($1, NULL); }
;

INIT: ID '=' EXP { $$ = CreerNoeudINIT('=', $1, $3); }
    | ID         { $$ = CreerNoeudINIT(0, $1, NULL); }
;

L_INST: INST L_INST { $$ = CreerNoeudL_INST($1, $2); }
      | %empty      { $$ = NULL; }
;

INST: EXP ';'               					{ $$ = $1; }
    | AFFECT                		 			{ $$ = $1; }
    | ECRIRE '(' EXP ')' ';'					{ $$ = CreerNoeudECRIRE($3); }
    | TQ EXP_BOOL FAIRE L_INST FTQ	 			{ $$ = CreerNoeudTQ($2, $4); }
    | TQ EXP FAIRE L_INST FTQ        			{ $$ = CreerNoeudTQ($2, $4); }
	| SI EXP_BOOL ALORS L_INST FSI              { $$ = CreerNoeudSI($2, $4, NULL); }
    | SI EXP_BOOL ALORS L_INST SINON L_INST FSI { $$ = CreerNoeudSI($2, $4, $6); }
    | SI EXP ALORS L_INST FSI                   { $$ = CreerNoeudSI($2, $4, NULL); }
    | SI EXP ALORS L_INST SINON L_INST FSI      { $$ = CreerNoeudSI($2, $4, $6); }
;

AFFECT: ID '=' EXP ';'    { $$ = CreerNoeudAFFECT('=', $1, $3); }
      | ID '=' AFFECT     { $$ = CreerNoeudAFFECT('=', $1, $3); }
;

EXP: EXP '+' EXP  			{ $$ = CreerNoeudOP('+', $1, $3); }
   | EXP '-' EXP 			{ $$ = CreerNoeudOP('-', $1, $3); }
   | EXP '*' EXP  			{ $$ = CreerNoeudOP('*', $1, $3); }
   | EXP '/' EXP  			{ $$ = CreerNoeudOP('/', $1, $3); }
   | EXP '%' EXP  			{ $$ = CreerNoeudOP('%', $1, $3); }
   | '-' EXP %prec UNAIRE 	{ $$ = CreerNoeudOP('-', $2, NULL); }
   | '(' EXP ')'  			{ $$ = $2; }
   | NB           			{ $$ = CreerFeuilleNB($1); }
   | ID           			{ $$ = CreerFeuilleID($1); }
   | LIRE '(' ')' 			{ $$ = CreerFeuilleLIRE(); }
   | VRAI                   { $$ = CreerFeuilleNB(1); }
   | FAUX                   { $$ = CreerFeuilleNB(0); }
;

EXP_BOOL: EXP EGAL EXP    		{ $$ = CreerNoeudOP_BOOL(EGAL,  $1, $3); }
        | EXP DIFF EXP    		{ $$ = CreerNoeudOP_BOOL(DIFF,  $1, $3); }
        | EXP INF EXP     		{ $$ = CreerNoeudOP_BOOL(INF,   $1, $3); }
        | EXP INFEG EXP   		{ $$ = CreerNoeudOP_BOOL(INFEG, $1, $3); }
        | EXP SUP EXP     		{ $$ = CreerNoeudOP_BOOL(SUP,   $1, $3); }
        | EXP SUPEG EXP   		{ $$ = CreerNoeudOP_BOOL(SUPEG, $1, $3); }
		| EXP_BOOL ET EXP_BOOL 	{ $$ = CreerNoeudOP_BOOL(ET,    $1, $3); }
        | EXP_BOOL OU EXP_BOOL 	{ $$ = CreerNoeudOP_BOOL(OU,    $1, $3); }
        | NON EXP_BOOL         	{ $$ = CreerNoeudOP_BOOL(NON,   $2, NULL); }
        | VRAI                 	{ $$ = CreerFeuilleNB(1); }
        | FAUX                 	{ $$ = CreerFeuilleNB(0); }
        | '(' EXP_BOOL ')' 		{ $$ = $2; }
;

%%
int main( int argc, char * argv[] ) {
  extern FILE *yyin;
  
  if (argc > 1){
    strcpy(srcname, argv[1]);
    if ( (yyin = fopen(srcname,"r"))==NULL ){
      char errmsg[256];
      sprintf(errmsg,"fichier \x1b[1m\x1b[33m' %s '\x1b[0m introuvable",srcname);
      print_file_error(argv[0],errmsg);
      exit(1);
    }
  }  else {
    print_file_error(argv[0],"aucun fichier en entree");
    exit(1);
  }
  if (argc == 3){
    strcpy(exename, argv[2]);
  }
  exefile = fopen(exename,"w");
  yyparse();
  fclose(yyin);
  fclose(exefile); //ajout
}



static void print_file_error(char * prog, char *errmsg){
  fprintf(stderr,
	  "\x1b[1m%s:\x1b[0m \x1b[31m\x1b[1merreur fatale:\x1b[0m %s\nechec de la compilation\n",
	  prog, errmsg);
}

void yyerror(const char * s)
{
  fprintf(stderr, "\x1b[1m%s:%d:%d:\x1b[0m %s\n", srcname, yylloc.first_line, yylloc.first_column, s);
  exit(1);
}
