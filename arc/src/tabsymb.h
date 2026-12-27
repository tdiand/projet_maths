#ifndef TABLE_SYMBOLE_H
#define TABLE_SYMBOLE_H

struct identificateur {
    char id[32];
    int adr;
};

typedef struct identificateur table_symbole[16];

extern table_symbole tabsymb;

int ajouter_var(const char *id);
int adresse_var(const char *id);
int nombre_variables(void);

#endif
