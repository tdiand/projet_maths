#include "tabsymb.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

table_symbole tabsymb = {0};
static int nb_vars = 0;

int nombre_variables(void) {
  return nb_vars;
}

int adresse_var(const char *id) {
  size_t taille = sizeof(tabsymb) / sizeof(tabsymb[0]);
  for (size_t i = 0; i < taille; i++) {
    if (tabsymb[i].id[0] != '\0' && strcmp(id, tabsymb[i].id) == 0)
      return tabsymb[i].adr;
  }
  fprintf(stderr, "erreur semantique: variable '%s' non declaree\n", id);
  exit(1);
}

int ajouter_var(const char *id) {
  size_t taille = sizeof(tabsymb) / sizeof(tabsymb[0]);
  for (size_t i = 0; i < taille; i++) {
    if (tabsymb[i].id[0] != '\0' && strcmp(id, tabsymb[i].id) == 0) {
      fprintf(stderr, "erreur semantique: variable '%s' deja declaree\n", id);
      exit(1);
    }
  }
  for (size_t i = 0; i < taille; i++) {
    if (tabsymb[i].id[0] == '\0') {
      strcpy(tabsymb[i].id, id);
      tabsymb[i].adr = i+1; // 0 pour accumulateur
      nb_vars++;
      return tabsymb[i].adr;
    }
  }
  fprintf(stderr, "erreur (tabsymb): table des symboles pleine\n");
  exit(1);
}
