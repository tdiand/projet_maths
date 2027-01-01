#include "ast.h"
#include "parser.h"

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
    p->filssinon = NULL;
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

ast *CreerNoeudOP_BOOL(int op, ast *p1, ast *p2) {
  ast *p = InitNoeud();
  p->type = AST_OP_BOOL;
  strcpy(p->type_str, "OP_BOOL");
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

ast *CreerNoeudL_INST(ast *p1, ast *p2) {
  ast *p = InitNoeud();
  p->type = AST_L_INST;
  strcpy(p->type_str, "L_INST");
  p->filsg = p1; // instruction courante (INST)
  p->filsd = p2; // suite des instructions (L_INST) ou NULL
  return p;
}

ast *CreerFeuilleLIRE(void) {
  ast *p = InitNoeud();
  p->type = AST_LIRE;
  strcpy(p->type_str, "LIRE");
  return p;
}

ast *CreerNoeudECRIRE(ast *p1) {
  ast *p = InitNoeud();
  p->type = AST_ECRIRE;
  strcpy(p->type_str, "ECRIRE");
  p->filsg = p1;
  return p;
}

ast *CreerNoeudTQ(ast *cond, ast *corps) {
  ast *p = InitNoeud();
  p->type = AST_TQ;
  strcpy(p->type_str, "TQ");
  p->filsg = cond;
  p->filsd = corps;
  return p;
}

ast *CreerNoeudSI(ast *cond, ast *alors, ast *sinon) {
  ast *p = InitNoeud();
  p->type = AST_SI;
  strcpy(p->type_str, "SI");
  p->filsg = cond;
  p->filsd = alors;
  p->filssinon = sinon;
  return p;
}

void FreeAst(ast * p){
  if (p == NULL) return;
  FreeAst(p->filsg);
  FreeAst(p->filsd);
  FreeAst(p->filssinon);
  free(p);
}

int indentation = -1;

static void PrintNB(ast *p, char *indent){
  printf("%s" TXT_BOLD BKG_GREEN  TXT_BLUE "Noeud:  " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent,  p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD           "Adresse:" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD           "Valeur: " TXT_NULL BKG_GRAY  "%20d" TXT_NULL "\n", indent, p->valeur);
}

static void PrintOP(ast *p, char *indent) {
  printf("%s" TXT_BOLD BKG_GREEN TXT_BLUE "Noeud:    " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent, p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD          "Adresse:  " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  if (p->filsd == NULL) {
    printf("%s" BKG_GRAY TXT_BOLD        "Opérateur:" TXT_NULL BKG_GRAY  "%20s" TXT_NULL "\n", indent, "- (unaire)");
    printf("%s" BKG_GRAY TXT_BOLD        "Fils g:   " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
  }
  else {
    printf("%s" BKG_GRAY TXT_BOLD        "Opérateur:" TXT_NULL BKG_GRAY  "%20c" TXT_NULL "\n", indent, p->op);
    printf("%s" BKG_GRAY TXT_BOLD        "Fils g:   " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
    printf("%s" BKG_GRAY TXT_BOLD        "Fils d:   " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsd);
  }
}

static const char *op_bool(int op) {
  switch (op) {
    case EGAL:  return "==";
    case DIFF:  return "!=";
    case INF:   return "<";
    case SUP:   return ">";
    case INFEG: return "<=";
    case SUPEG: return ">=";
    case ET:    return "ET";
    case OU:    return "OU";
    case NON:   return "NON";
    default:    return "opérateur non reconnu";
  }
}

static void PrintOP_BOOL(ast *p, char *indent) {
  printf("%s" TXT_BOLD BKG_GREEN TXT_BLUE "Noeud:    " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent, p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD          "Adresse:  " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD          "Opérateur:" TXT_NULL BKG_GRAY  "%20s" TXT_NULL "\n", indent, op_bool(p->op));
  printf("%s" BKG_GRAY TXT_BOLD          "Fils g:   " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils d:   " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsd);
}

static void PrintID(ast *p, char *indent){
  printf("%s" TXT_BOLD BKG_GREEN  TXT_BLUE "Noeud:  " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent,  p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD           "Adresse:" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD            "Id:     " TXT_NULL BKG_GRAY  "%20s" TXT_NULL "\n", indent, p->id);
}

static void PrintAFFECT(ast *p, char *indent) {
  printf("%s" TXT_BOLD BKG_GREEN TXT_BLUE "Noeud:      " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent, p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD          "Adresse:    " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD          "Opérateur:  " TXT_NULL BKG_GRAY  "%20c" TXT_NULL "\n", indent, p->op);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils g(EXP):" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils d(ID): " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsd);
}

static void PrintINIT(ast *p, char *indent) {
  printf("%s" TXT_BOLD BKG_GREEN TXT_BLUE "Noeud:      " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent, p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD          "Adresse:    " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD          "Opérateur:  " TXT_NULL BKG_GRAY  "%20c" TXT_NULL "\n", indent, p->op ? p->op : ' ');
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

static void PrintL_INST(ast *p, char *indent) {
  printf("%s" TXT_BOLD BKG_GREEN TXT_BLUE "Noeud:  " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent, p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD          "Adresse:" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils g: " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils d: " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsd);
}

static void PrintLIRE(ast *p, char *indent) {
  printf("%s" TXT_BOLD BKG_GREEN TXT_BLUE "Noeud:  " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent, p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD          "Adresse:" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
}

static void PrintECRIRE(ast *p, char *indent) {
  printf("%s" TXT_BOLD BKG_GREEN TXT_BLUE "Noeud:  " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent, p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD          "Adresse:" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils g: " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
}

static void PrintTQ(ast *p, char *indent) {
  printf("%s" TXT_BOLD BKG_GREEN TXT_BLUE "Noeud:        " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent, p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD          "Adresse:      " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils g(cond): " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils d(corps):" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsd);
}

static void PrintSI(ast *p, char *indent) {
  printf("%s" TXT_BOLD BKG_GREEN TXT_BLUE "Noeud:        " TXT_NULL BKG_GREEN "%20s" TXT_NULL "\n", indent, p->type_str);
  printf("%s" BKG_GRAY TXT_BOLD          "Adresse:      " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils g(cond): " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsg);
  printf("%s" BKG_GRAY TXT_BOLD          "Fils d(alors):" TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filsd);
  if (p->filssinon != NULL) {
    printf("%s" BKG_GRAY TXT_BOLD        "Fils sinon:   " TXT_NULL BKG_GRAY  "%20p" TXT_NULL "\n", indent, p->filssinon);
  }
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
    case AST_OP_BOOL:
      PrintOP_BOOL(p, indent);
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
    case AST_L_INST:
      PrintL_INST(p, indent);
      PrintAst(p->filsg);
      PrintAst(p->filsd);
      break;
    case AST_LIRE:
      PrintLIRE(p, indent);
      break;
    case AST_ECRIRE:
      PrintECRIRE(p, indent);
      PrintAst(p->filsg);
      break;
    case AST_TQ:
      PrintTQ(p, indent);
      PrintAst(p->filsg);
      PrintAst(p->filsd);
      break;
    case AST_SI:
      PrintSI(p, indent);
      PrintAst(p->filsg);
      PrintAst(p->filsd);
      PrintAst(p->filssinon);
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


