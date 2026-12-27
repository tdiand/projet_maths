#include "ast.h"

static void PrintNB(ast *p, char * indent);

ast * InitNoeud(){
  ast * p;
  if (( p = malloc(sizeof(ast))) == NULL) {	
    ErrorAst("echec allocation mémoire");
  } else {				
    p->type = 0;
    p->type_str[0] = '\0';
    p->valeur = 0;					
    p->op = 0;
    p->codelen = 0;
    p->filsg = NULL;
    p->filsd = NULL;
  }
  return p;
}

ast * CreerFeuilleNB(int nb){
  ast * p = InitNoeud();
  p->type = AST_NB;
  strcpy(p->type_str,"NB");
  p->valeur = nb;
  return p;
}

ast *CreerNoeudOP(int op, ast *p1, ast *p2){
  ast *p = InitNoeud();
  p->type = AST_OP;
  strcpy(p->type_str, "OP");
  p->op = op;
  p->filsg = p1;
  p->filsd = p2;
  return p;
}

ast *CreerFeuilleID(char *id) {
  ast *p = InitNoeud();
  p->type = AST_ID;
  strcpy(p->type_str, "id");
  strcpy(p->id, id);
  return p;
}

ast *CreerNoeudAFFECT(int op, char *id, ast *p2){
  ast *p = InitNoeud();
  p->type = AST_AFFECT;
  strcpy(p->type_str, "AFFECT");
  p->op = op; 
  p->filsd = CreerFeuilleID(id);
  p->filsg = p2;
  return p;
}

ast *CreerNoeudINIT(int op, char *id, ast *p2) {
  ast *p = InitNoeud();
  p->type = AST_INIT;
  strcpy(p->type_str, "INIT");
  p->op = op;
  p->filsd = CreerFeuilleID(id);
  p->filsg = p2;
  return p;
}

ast *CreerNoeudL_INIT(ast *p1, ast *p2) {
  ast *p = InitNoeud();
  p->type = AST_L_INIT;
  strcpy(p->type_str, "L_INIT");
  p->filsg = p1; // pointe vers un noeud INIT
  p->filsd = p2; // pointe vers la suite (L_INIT) ou NULL
  return p;
}

ast *CreerNoeudDECLA(ast *p1, ast *p2) {
  ast *p = InitNoeud();
  p->type = AST_DECLA;
  strcpy(p->type_str, "DECLA");
  p->filsg = p1; // pointe vers une déclaration (L_INIT)
  p->filsd = p2; // pointe vers la suite (L_DECLA) ou NULL
  return p;
}

void FreeAst(ast * p){
  if (p == NULL) return;
  FreeAst(p->filsg);
  FreeAst(p->filsd);
  free(p);
}

int indentation = -1;

static void PrintNB(ast *p, char *indent){
  printf("%s" TXT_BOLD BKG_GREEN  TXT_BLUE "Noeud:  " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent,  p->type_str);  printf("%s" BKG_GRAY TXT_BOLD           "Adresse:" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD            "Valeur: " TXT_NULL BKG_GRAY  "%20d" TXT_NULL "\n", indent, p->valeur);
}

static void PrintOP(ast *p, char *indent){
  printf("%s" TXT_BOLD BKG_GREEN  TXT_BLUE "Noeud:  " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent,  p->type_str);  printf("%s" BKG_GRAY TXT_BOLD           "Adresse:" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n" ,indent, p);
  printf("%s" BKG_GRAY TXT_BOLD            "Opérateur:" TXT_NULL BKG_GRAY "%20c" TXT_NULL "\n", indent, p->op);
  printf("%s" BKG_GRAY TXT_BOLD            "Fils g: " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
  printf("%s" BKG_GRAY TXT_BOLD            "Fils d: " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsd);
}

static void PrintID(ast *p, char *indent){
  printf("%s" TXT_BOLD BKG_GREEN  TXT_BLUE "Noeud:  " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent,  p->type_str);  printf("%s" BKG_GRAY TXT_BOLD           "Adresse:" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD            "Id:     " TXT_NULL BKG_GRAY  "%20s" TXT_NULL "\n", indent, p->id);
}

static void PrintAFFECT(ast *p, char *indent){
  printf("%s" TXT_BOLD BKG_GREEN  TXT_BLUE "Noeud:  " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent,  p->type_str);  printf("%s" BKG_GRAY TXT_BOLD           "Adresse:  " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n" ,indent, p);
  printf("%s" BKG_GRAY TXT_BOLD            "Opérateur:" TXT_NULL BKG_GRAY "%20c" TXT_NULL "\n", indent, p->op);
  printf("%s" BKG_GRAY TXT_BOLD            "Fils g (ID):" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
  printf("%s" BKG_GRAY TXT_BOLD            "Fils d: " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsd);
}

static void PrintINIT(ast *p, char *indent) {
  printf("%s" TXT_BOLD BKG_GREEN TXT_BLUE "Noeud:      " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent, p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD          "Adresse:    " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD          "Opérateur:  " TXT_NULL BKG_GRAY  "%20c" TXT_NULL "\n", indent, p->op);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils g(EXP):" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils d(ID): " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsd);
}

static void PrintL_INIT(ast *p, char *indent) {
  printf("%s" TXT_BOLD BKG_GREEN TXT_BLUE "Noeud:  " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent, p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD          "Adresse:" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils g: " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils d: " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsd);
}

static void PrintDECLA(ast *p, char *indent) {
  printf("%s" TXT_BOLD BKG_GREEN TXT_BLUE "Noeud:  " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent, p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD          "Adresse:" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils g: " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils d: " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsd);
}

void PrintAst(ast *p) {
  if (p == NULL) return;

  indentation++;
  char indent[32];
  int i;
  for (i = 0; i < indentation && i < 31; i++)
    indent[i] = '\t';
  indent[i] = '\0';

  switch (p->type) {
    case AST_NB:
      PrintNB(p, indent);
      break;
    case AST_OP:
      PrintOP(p, indent);
      PrintAst(p->filsg);
      PrintAst(p->filsd);
      break;
    case AST_ID:
      PrintID(p, indent);
      break;
    case AST_AFFECT:
      PrintAFFECT(p, indent);
      PrintAst(p->filsd);
      PrintAst(p->filsg);
      break;
    case AST_INIT:
      PrintINIT(p, indent);
      PrintAst(p->filsd);
      PrintAst(p->filsg);
      break;
    case AST_L_INIT:
      PrintL_INIT(p, indent);
      PrintAst(p->filsg);
      PrintAst(p->filsd);
      break;
    case AST_DECLA:
      PrintDECLA(p, indent);
      PrintAst(p->filsg);
      PrintAst(p->filsd);
      break;
    default:
      fprintf(stderr, "[Erreur] type <%d>: %s non reconnu\n", p->type, p->type_str);
      break;
  }
  indentation--;
}

void ErrorAst(const char * errmsg){
  fprintf(stderr,"[AST error] %s\n",errmsg);
  exit(1);
}


