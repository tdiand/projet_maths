%{
  #include <stdio.h>
  #include <ctype.h>
  #include <string.h>
  #include "ast.h"

  extern int yylex();
  static void print_file_error(char * s, char *errmsg);

  void yyerror(const char * s);

  char srcname[64];
  char exename[64] = "a.out";
  FILE * exefile;
%}

%type <ptr> PROG INST AFFECT EXP L_DECLA DECLA L_INIT INIT// type de ces non-terminaux

%union{ // $$ peut être:
  int nb;
  ast *ptr;
  char id[32];
 };

%define parse.error detailed
%locations

%token <nb> NB
%token <id> ID
%token VAR

%right '='
%left '+' '-'
%left '*' '/' '%'
%start PROG

%%

PROG: L_DECLA INST {
        printf("--- ARBRE DECLARATIONS ---\n");
        PrintAst($1);
        printf("--- ARBRE CODE ---\n");
        PrintAst($2);
        /* generer_code($1, $2); */
        FreeAst($1);
        FreeAst($2);
      }


L_DECLA: DECLA L_DECLA { $$ = CreerNoeudDECLA($1, $2); }
       | %empty        { $$ = NULL; }


DECLA: VAR L_INIT ';'  { $$ = $2; }


L_INIT: INIT ',' L_INIT { $$ = CreerNoeudL_INIT($1, $3); }
      | INIT            { $$ = CreerNoeudL_INIT($1, NULL); }


INIT: ID '=' EXP { $$ = CreerNoeudINIT('=', $1, $3); }
    | ID         { $$ = CreerFeuilleID($1); }


INST: EXP ';' { $$ = $1; }
    | AFFECT  { $$ = $1; }


AFFECT: ID '=' EXP ';'    { $$ = CreerNoeudAFFECT('=', $1, $3); }
      | ID '=' AFFECT     { $$ = CreerNoeudAFFECT('=', $1, $3); }


EXP: EXP '+' EXP { $$ = CreerNoeudOP('+', $1, $3); }
   | EXP '-' EXP { $$ = CreerNoeudOP('-', $1, $3); }
   | EXP '*' EXP { $$ = CreerNoeudOP('*', $1, $3); }
   | EXP '/' EXP { $$ = CreerNoeudOP('/', $1, $3); }
   | EXP '%' EXP { $$ = CreerNoeudOP('%', $1, $3); }
   | '(' EXP ')' { $$ = $2; }
   | NB          { $$ = CreerFeuilleNB($1); }
   | ID          { $$ = CreerFeuilleID($1); }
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
