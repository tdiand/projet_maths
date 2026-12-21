#include "tabsymb.h"
#include <stdio.h>
#include <string.h>

table_symbole tabsymb = {0};

int recherche_var(char *s) {
  size_t taille = sizeof(tabsymb) / sizeof(tabsymb[0]);
  for (size_t i = 0; i < taille; i++) {
    if (tabsymb[i].id[0] != '\0' && strcmp(s, tabsymb[i].id) == 0)
      return tabsymb[i].val;
  }
  fprintf(stderr, "Erreur : variable '%s' non déclarée\n", s);
  return 0;
}

void ajouter_modifier_var(char *id, int val) {
  size_t taille = sizeof(tabsymb) / sizeof(tabsymb[0]);
  for (size_t i = 0; i < taille; i++) {
    if (tabsymb[i].id[0] != '\0' && strcmp(id, tabsymb[i].id) == 0) {
      tabsymb[i].val = val;
      return;
    }
  }
  for (size_t i = 0; i < taille; i++) {
    if (tabsymb[i].id[0] == '\0') {
      strcpy(tabsymb[i].id, id);
      tabsymb[i].val = val;
      return;
    }
  }
  fprintf(stderr, "Erreur : plus d'espace dans la table des symboles\n");
}