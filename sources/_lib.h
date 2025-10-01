#ifndef _LIB_H_INCLUDED
#define _LIB_H_INCLUDED

#define taille 255

struct sem {
    int numSem;
    char nom[30];
};

struct unite {
    int numU;
    char nomU[30];
    int numS;
};

struct mat {
    int numMat;
    char nomMat[30];
    float note;
    int numU;
};

struct etudiant {
    char numero[taille];
    char nomEtPrenoms[taille];
    float note[8];
};

typedef struct etudiant et;
struct sem semestre[2];
struct unite uniteEns[2];
struct mat matiere[2];

FILE* sortie;

char* char_replace(char* str,char c_str,char n_str);

/// FONCTION DE BASE

void menuPrincipal();
void ajouterUnEtudiant();
void modifierNoteEtudiant();
void consulterInformationEtudiant();
void voirResultat();

void sauver(et nouveau);


/// OTHER

int nEtudiants();
char* setNum(int n);
et getEtudiant(char* num,et e);
void infos_etudiant(char* num);
void remplacer(char* num,char* str);

void print_all();

void copyDeFichier(char* src,const char* dest);

int estAdmis(et e);

#endif // _LIB_H_INCLUDED
