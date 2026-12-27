%{
  #include <string.h>
  #include "ast.h"
  #include "parser.h"
 

  extern void yyerror(char *);

  char errmsg[256]="";
  const char charerr[] = "\x1b[1m\x1b[31m[erreur lexicale]\x1b[0m caractère \x1b[41m%c\x1b[0m inattendu";
  
  /* MACRO défini 
   * Action executee avant chaque action semantique (meme vide)  
   * et rempli la variable Bison `yylloc` avec la position du token
   */
#define YY_USER_ACTION                                             \
  yylloc.first_line = yylloc.last_line;                            \
  yylloc.first_column = yylloc.last_column;                        \
  if (yylloc.last_line == yylineno)                                \
    yylloc.last_column += yyleng;                                  \
  else {                                                           \
    yylloc.last_line = yylineno;                                   \
    yylloc.last_column = 1;                                           \
  }


  

%}
  
%option nounput
%option noinput
%option yylineno

NOMBRE          [0-9]+
ID                [a-zA-Z][a-zA-Z0-9]*
COMM #.*
OP [+-*/%<>=] | "<=" | ">=" | "=="|"!="
CO [
CF ]
PO (
PF )


%%
";" { return ';'; }
CO            { return '['; }
CF             { return ']'; }
PO            { return '('; }
PF             { return ')'; }
"VAR"        { return VAR; }
{ID}            { strcpy(yylval.id, yytext); return ID;}
{NOMBRE}        { yylval.nb = atoi(yytext); return NB; }
{OP} {return yytext[0];}
{COMM} {}
[ \t]           { /* ignore les blancs */ }

"SI" {return SI;}
"ALORS"  {return ALORS;}
"SINON"  {return SINON;}
"FSI"  {return FSI;}
"TQ"  {return TQ;}
"FAIRE"  {return FAIRE;}
"FTQ"  {return FTQ;}
"LIRE"  {return LIRE;}
"ECRIRE"  {return ECRIRE;}
"DEBUT"  {return DEBUT;}
"FIN"  {return FIN;}
.               {           
                  sprintf(errmsg,charerr, yytext[0]);
                  yyerror(errmsg);
                  return 1;
                }

%%
