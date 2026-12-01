#include "automate.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <stdlib.h>



tache_h** read (char* nomDuTXT){
    //verif 2s si le nom est good or nah
    int compteur = 0;    
    while (nomDuTXT[compteur] != '\0' && nomDuTXT[compteur] != '.')
        compteur++;
    
    if (strcmp((char*)&nomDuTXT[compteur], ".txt\0")) { //strcmp renvoie 0 si y a 0 difference entre eux
        printf("t sur c'est un txt\n"); //en vrai je pense vraiment que le txt check n'est pas obligatoire, mais eh
        assert(0);// :)
    }

    FILE* pointeurFichier = fopen(nomDuTXT, "r");

    if(!pointeurFichier){//NULL check
        printf("ta mal ecrit, c juste table 1.txt\n");
        assert(0);// :)
    }
    compteur = 1; //recyclage de variable, 100% bio 
    char buffer[100]; 
    tache_h** tableau = malloc(sizeof(tache_h*) * 100); // j'ai mis 100 sur les deux, mais je pense que majore bien
                                                            //anyways je ne le remplie dyamiquement
    char* temp; //wallah c'est un temp qui est temp

    tableau[0] = malloc(sizeof(tache_h));
    tableau[0]->numero = 0; //c'est le alpha
    tableau[0]->duree = 0;
    for (int i = 0; i < MAJORANT; i++) tableau[0]->dependances[i]=-1;
    
    while (fgets(buffer, 100, pointeurFichier)) {
        // printf("%s\n", buffer);
        temp = strtok(buffer, " "); //en gros je split buffer et je prend un morceau a chaque fois 
                                            //et temp devient null des qu'il y a plus rien
        tableau[compteur] = malloc(sizeof(tache_h));
        tableau[compteur]->numero = atoi(temp); //eh je le met car il me le donne sinon c'est le compteur
                                                    //atoi c'est pour "Interprets an integer value in a byte string [...]" (source Zeal)
        temp = strtok(NULL, " ");//la je prend le prochain mais jsp pk le NULL, idk g trouve ca sur Stack Overflow

        tableau[compteur]->duree = atoi(temp);
        temp = strtok(NULL, " ");
        if(temp[1]=='\n')temp = NULL; //idk why but il n'est pas null 

        for(int i = 0;i<MAJORANT;i++){
            tableau[compteur]->dependances[i] = -1;
            if (temp != NULL){
                tableau[compteur]->dependances[i] = atoi(temp);
                temp = strtok(NULL, " ");
            }
        }
        compteur++;
    }

    printf("compteur : %d",compteur);

    tableau[compteur] = malloc(sizeof(tache_h)); // c'est le omega
    //pour savoir omega depend de qui faut trouver les sommets que personne en depend
    
    tableau[compteur]->numero = compteur; //c'est le omega
    tableau[compteur]->duree = 0;
    // int* tmp = calloc(compteur,compteur * sizeof(int)); //oui un deuxieme temp 
    // for (int i = 0; i < compteur; i++){
    //     int j = 0;
    //     while(tableau[i]->dependances[j] != -1){
    //         tmp[tableau[i]->dependances[j]] = 1;
    //         j++;
    //     }
    // }    

    // for (int i,j = 0; i < compteur;i++){
    //     if(tmp[i] == 0) {
    //         tableau[compteur]->dependances[j] = i;
    //         j++;
    //     }  
    // }
    // compteur++;

    tableau[compteur] = NULL;
    fclose(pointeurFichier);
    return tableau;
}


void affiche_tab (tache_h** t) {
    printf("debut affiche\n");
    for(int i = 0; i < MAJORANT ; i++){
        if (t[i] == NULL) break;
        printf("tache n°%d avec une duree : %d et a pour dependeces : ",t[i]->numero,t[i]->duree);//oui je triche pour le num mais la meme
        for(int j = 0; j < 10; j++){  
            printf("%d ",t[i]->dependances[j]);
        }
        printf("\n");
    }
    printf("fin affichage\n");
}


void __affiche_graph (graphe_h* g){
    for (int i = 0; i < MAJORANT; i++){
        for (int j = 0; j < MAJORANT;j++){
            printf("%d ",g->A[i][j]);
        }
        printf("\n");
    }
} 


void graphifitication (tache_h** t) { //ca c'est un nom qui nom
    int compteur = 0; //a deux doight de le mettre en varaible globale et de le recylcer encore une fois
    graphe_h* res = calloc(1,sizeof(graphe_h)); //IA TIPS : calloc va proc sur toutes les listes a l'intérieur de la struct
    while (t[compteur] != NULL) {
        for (int i = 0 ; i< MAJORANT;i++){
            if (t[compteur]->dependances[i] == -1){
                res->A[0][t[compteur]->numero] = 0;  
                continue;  
            }
            res->A[t[compteur]->numero][t[compteur]->dependances[i]] = t[compteur]->duree; 
        }
        compteur++;
    }


    __affiche_graph(res);
    // printf("%d",res->A[0][0]);
}



int main (){
    tache_h** tab;
    printf("debut\n");
    tab = read("table/table 1.txt");
    affiche_tab(tab);
    graphifitication(tab);
    printf("\nfin\n");
}
