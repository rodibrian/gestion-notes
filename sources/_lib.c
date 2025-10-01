#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "_lib.h"

const char* PATH = "fichier.save";

const int nNote = 8;

char* char_replace(char* str,char c_str,char n_str) {
    int iCount,n = (int)strlen(str);
    for (iCount=0;iCount<n;iCount++)
        if (str[iCount] == c_str) str[iCount] = n_str;
    return str;
}

void menuPrincipal() {
    system("CLS");

    printf("\n PROGRAMME DE GESTION D'ETUDIANT\n -------------------------------\n\n");
    printf(" 1) Ajouter un etudiant\n\n");
    printf(" 2) Modifier les notes d'un etudiant\n\n");
    printf(" 3) Consulter les informations\n\n");
    printf(" 4) Voir les resultats\n\n");
    printf(" 5) Quitter\n\n");

    printf("\n >> Votre choix : ");

    char* choix = malloc(sizeof(char));
    gets(choix);

    int iChoix = atoi(choix);

    system("CLS");

    switch (iChoix) {
        case 1 : ajouterUnEtudiant();
        break;
        case 2 : modifierNoteEtudiant();
        break;
        case 3 : consulterInformationEtudiant();
        break;
        case 4: voirResultat();
        break;
        case 5: exit(0);
        break;
        default: menuPrincipal();
    }

    printf("\n\n >> ");
    system("PAUSE");

    menuPrincipal();
}

void ajouterUnEtudiant() {
    printf(" Ajouter un etudiant \n -------------------\n\n");
    printf(" Etudiant numero %s\n",setNum(nEtudiants()+1));

    char *nom= malloc(taille * sizeof(char)),
            *prenom = malloc(taille * sizeof(char));

    float* note = malloc(nNote* sizeof(float));


    printf(" Entrer nom : "); gets(nom);
    printf(" Entrer prenoms : "); gets(prenom);

    printf(" Entrer ses notes ");
    printf("\n\n #Semestre 01: \n\n");
    printf("  =>Unite d'enseignement 01: \n\n");
    printf("    -note 01: ");scanf("%f",&note[0]);
    printf("    -note 02: ");scanf("%f",&note[1]);
    printf("\n  =>Unite d'enseignement 02: \n\n");
    printf("    -note 03: ");scanf("%f",&note[2]);
    printf("    -note 04: ");scanf("%f",&note[3]);


    printf("\n\n #Semestre 02: \n\n");
    printf("  =>Unite d'enseignement 01: \n\n");
    printf("    -note 01: ");scanf("%f",&note[4]);
    printf("    -note 02: ");scanf("%f",&note[5]);
    printf("  =>Unite d'enseignement 02: \n\n");
    printf("    -note 03: ");scanf("%f",&note[6]);
    printf("    -note 04: ");scanf("%f",&note[7]);


    int numero = nEtudiants()+1;

    strcat(nom, " ");
    strcat(nom,prenom);

    et nouveau;

    strcpy(nouveau.numero,setNum(numero));
    strcpy(nouveau.nomEtPrenoms,nom);

    int iCount;
    for (iCount=0;iCount<nNote;iCount++) nouveau.note[iCount] = note[iCount];


    sauver(nouveau);

}

void consulterInformationEtudiant() {
    printf(" INFORMATION DES ETUDIANTS\n -------------------------\n\n");
    if (nEtudiants()==0)
        printf(" -Il y a aucun etudiant dans la liste!!\n\n");

    else { // S'il y a des étudiants
        printf(" -Il y a %d etudiants dans la liste\n\n",nEtudiants());

        print_all();

    }
}

void print_all() {
    char *num = malloc(taille*sizeof(char)),
            *nom = malloc(taille*sizeof(char)),
            *tmp = malloc(taille*sizeof(char));

    sortie = fopen(PATH,"r");

    while(fgets(tmp,"",sortie) != NULL) {
            //printf("%s\n",tmp);

            sscanf(tmp,"%s %s",num,nom);

            num = char_replace(num,'-',' ');
            nom = char_replace(nom,'.',' ');
            printf("\n%s  %s",num,nom);
            //printf("%.ld\n",ftell(sortie));


    }

    fclose(sortie);
}

void modifierNoteEtudiant() {
     printf(" MODIFICATION DES NOTES ETUDIANTS\n --------------------------------\n\n");

     if (nEtudiants() == 0)
        printf(" -Aucun etudiant de la liste a modifier\n");
     else {
         printf(" Entrer le numero de l'etudiant : ");
         char* num = malloc(taille*sizeof(char));
         gets(num);

         et e_search;
         e_search = getEtudiant(num,e_search);

         if ((int)atoi(e_search.numero) > 0 && (int)atoi(e_search.numero) <= nEtudiants()) {
            int iChoix,indice = 0;
            strcpy(e_search.numero,setNum(atoi(e_search.numero)));
            printf(" -Etudiant numero %s trouve\n\n",e_search.numero);
            printf("  > Nom Complet : %s\n",e_search.nomEtPrenoms);
            printf("  > Ses notes sont :\n");

            printf("  -Semestre 1 : \n   UE1: %.2f, %.2f\n   UE2: %.2f, %.2f\n\n",e_search.note[0],e_search.note[1],e_search.note[2],e_search.note[3]);
            printf("  -Semestre 2 : \n   UE1: %.2f, %.2f\n   UE2: %.2f, %.2f\n\n",e_search.note[4],e_search.note[5],e_search.note[6],e_search.note[7]);

            printf(" -Entrer le semestre a modifier: (1 ou 2)\n  -> "); scanf("%d",&iChoix);
            if (iChoix == 1) indice+= 0;
            else if (iChoix == 2) indice+= 4;

            printf(" -Entrer l'unite d'enseignement: (1 ou 2)\n  -> "); scanf("%d",&iChoix);
            if (iChoix == 1) indice+= 0;
            else if (iChoix == 2) indice+= 2;

            printf(" Entrer le note a modifier: (1 ou 2)\n  -> ");scanf("%d",&iChoix);
            if (iChoix == 1) indice+= 0;
            else if (iChoix == 2) indice+= 1;

            printf(" Valeur du note : %.2f\n  >> Entrer nouveau note: ",e_search.note[indice]);
            scanf("%f",&e_search.note[indice]);

            char* str = malloc(taille*sizeof(char)),
                *nom_hach = malloc(taille*sizeof(char));

            nom_hach = char_replace(e_search.nomEtPrenoms,' ','.');

            sprintf(str,"-%s- %s %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f\n",e_search.numero,nom_hach,e_search.note[0],e_search.note[1],e_search.note[2],e_search.note[3],e_search.note[4],e_search.note[5],e_search.note[6],e_search.note[7]);

            remplacer(e_search.numero,str);

            printf("\n  >> Note modifier avec succes!\n");

         }
         else printf(" -Aucun etudiant trouve pour ce numero!");

     }
}

void sauver(et nouveau) {
    sortie = fopen(PATH,"a");

    char* hachName = malloc(taille*sizeof(char));
    hachName = char_replace(nouveau.nomEtPrenoms,' ','.');

    fprintf(sortie,"-%s- %s",nouveau.numero,hachName);

    int iCount;
    for (iCount=0;iCount<nNote;iCount++) fprintf(sortie," %.2f",nouveau.note[iCount]);
    fprintf(sortie,"\n");

    fclose(sortie);
}


int nEtudiants() {
    sortie = fopen(PATH,"r");
    char* tmp = malloc(taille*sizeof(char));
    int compteur=0;

    if (sortie != NULL) while (fgets(tmp,"",sortie)) compteur++;
    return compteur;
}

void remplacer(char* num,char* str) {
    sortie = fopen(PATH,"rw");

    FILE* temp = fopen("tmp.save","a+");

    char* line = malloc(taille*sizeof(char));

    while (fgets(line,"",sortie)) {
        char* tmp_num = malloc(sizeof(char));
        sscanf(line,"%s",tmp_num);

        tmp_num = char_replace(tmp_num,'-',' ');

        if (atoi(tmp_num) != atoi(num)) {
            fprintf(temp,"%s",line);
        }
        else fprintf(temp,"%s",str);
    }

    fclose(sortie);
    fclose(temp);

    copyDeFichier("tmp.save",PATH);

    remove("tmp.save");
}

char* setNum(int n) {
    char* tmp = malloc(3* sizeof(char));
    strcpy(tmp,"");
    if (n<10) strcat(tmp,"0");
    if (n<100) strcat(tmp,"0");

    char* str_n = malloc(3* sizeof(char));
    strcpy(str_n,"");
    str_n = itoa(n,str_n,10);
    strcat(tmp,str_n);

    return tmp;
}


et getEtudiant(char* num,et e) {
    char *numero = malloc(taille*sizeof(char)),
        *nom = malloc(taille*sizeof(char)),
        *tmp = malloc(taille*sizeof(char));
    sortie = fopen(PATH,"r");

    strcpy(e.numero,"000");

    while(fgets(tmp,"",sortie) != NULL) {
        sscanf(tmp,"%s",numero);
        numero = char_replace(numero,'-',' ');

        if (atoi(num) == atoi(numero)) {
              //  printf("\n%s\n",tmp);

            sscanf(tmp,"%s %s %f %f %f %f %f %f %f %f",numero,nom,&e.note[0],&e.note[1],&e.note[2],&e.note[3],&e.note[4],&e.note[5],&e.note[6],&e.note[7]);
            nom = char_replace(nom,'.',' ');

            strcpy(e.numero,num);
            strcpy(e.nomEtPrenoms,nom);

        }
    }
    fclose(sortie);

    return e;
}


void infos_etudiant(char* num) {

    et e = getEtudiant(num,e);

    printf(" Information\n\n");

    printf(" -numero : %s\n",e.numero);
    printf(" -nomEtPrenoms: %s\n",e.nomEtPrenoms);

    int iCount;
    for (iCount=0;iCount<nNote;iCount++)
        printf("\t%.2f",e.note[iCount]);
}

void copyDeFichier(char* src,const char* dest) {
    FILE* srcFile = fopen(src,"r"), *destFile = fopen(dest,"w");
    char* line = malloc(taille*sizeof(char));

    while(fgets(line,"",srcFile) != NULL) {
        //printf("%s",line);
        fprintf(destFile,"%s",line);
    }

    fclose(destFile);
    fclose(srcFile);
}

int estAdmis(et e) {
    int moyenne = 20; // 10 * 2
    int iCount,admis = 1;

    // note eliminatoire 0
    for (iCount=0;iCount<nNote;iCount++)
        if (e.note[iCount] == 0) return 0;

    //par unite

    if (e.note[0] + e.note[1] < moyenne) return 0; // UE1
    if (e.note[2] + e.note[3] < moyenne) return 0; // UE2
    if (e.note[4] + e.note[5] < moyenne) return 0; // UE3
    if (e.note[6] + e.note[7] < moyenne) return 0; // UE4


    return admis;
}

void voirResultat() {
    printf(" RESULTAT DES ETUDIANTS\n ----------------------\n\n");

    int iCount,nAdmis=0,nRedoubles=0;
    et e;

    printf(" # Listes des personnes ADMIS\n\n");
    for (iCount=1;iCount<=nEtudiants();iCount++) {
        e = getEtudiant(setNum(iCount),e);
        if (estAdmis(e)) {
            printf("  -%s\n",e.nomEtPrenoms);
            nAdmis++;
        }
    }

    if (nAdmis == 0) printf("\n  (Aucun etudiant admis dans la liste!)\n\n");
    else printf("\n  (%d etudiants admis dans la liste!)\n\n",nAdmis);


    printf("\n\n # Listes des personnes REDOUBLEES\n\n");
    for (iCount=1;iCount<=nEtudiants();iCount++) {
        e = getEtudiant(setNum(iCount),e);
        if (!estAdmis(e)) {
            printf("  -%s\n",e.nomEtPrenoms);
            nRedoubles++;
        }
    }

    if (nRedoubles == 0) printf("\n  (Aucun etudiant redoublants dans la liste!)\n\n");
    else printf("\n  (%d etudiants redoublants dans la liste!)\n\n",nRedoubles);
}
