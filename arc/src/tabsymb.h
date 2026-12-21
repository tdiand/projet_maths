#ifndef TABLE_SYMBOLE_H
#define TABLE_SYMBOLE_H

struct identificateur {
    char id[32];
    int val;
};

typedef struct identificateur table_symbole[16];

extern table_symbole tabsymb;

int recherche_var(char *id);
void ajouter_modifier_var(char *id, int val);

#endif
