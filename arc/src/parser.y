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

%union{
  int nb;
 };

%define parse.error detailed
%locations

%token <nb> NB <id> ID
%token ALGO PO PF DEBUT FIN ECRIRE
%start PROG
%left '+' '-'
%left '*' '/' '%'

%%

PROG: ALGO ID PO PF
| DEBUT
| CORPS
| FIN

CORPS: ListeInst

ListeInst: Affect
| Condition
| Boucle
| ECRIRE ( Exp );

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
%{
