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
    char* temp; //wallah c'est un temp qui est temp

    tableau[0] = malloc(sizeof(tache_h));
    tableau[0]->numero = 0; //c'est le alpha
    tableau[0]->duree = 0;
    // for (int i = 0; i < MAJORANT; i++) tableau[0]->dependances[i]=-1;
    // for(int i = 0;i < MAJORANT;i++)tableau[i] = malloc(sizeof(tache_h));
    for(int i = 0; i < MAJORANT; i++){
        tableau[0]->dependances[i]=-1;
        tableau[i] = malloc(sizeof(tache_h));
        for(int j = 0; j < MAJORANT; j++){
            tableau[i]->dependances[j]=-1;
        }
    }

    while (fgets(buffer, 100, pointeurFichier)) {
        // printf("%s\n", buffer);
        temp = strtok(buffer, " "); //en gros je split buffer et je prend un morceau a chaque fois 
                                            //et temp devient null des qu'il y a plus rien
        tableau[compteur]->numero = atoi(temp); //eh je le met car il me le donne sinon c'est le compteur
                                                    //atoi c'est pour "Interprets an integer value in a byte string [...]" (source Zeal)
        temp = strtok(NULL, " ");//la je prend le prochain mais jsp pk le NULL, idk g trouve ca sur Stack Overflow


        int temporaire = atoi(temp);
        assert(temporaire >= 0); //valeur négative ici
        tableau[compteur]->duree = temporaire;
        temp = strtok(NULL, " ");
        if(temp[1]=='\n')temp = NULL; //idk why but il n'est pas null 

        for(int i = 0;i<MAJORANT;i++){
            if (temp != NULL){
                tableau[compteur]->dependances[atoi(temp)] = atoi(temp);
                temp = strtok(NULL, " ");
            }
        }
        compteur++;
    }

    printf("compteur : %d",compteur);

    //pour savoir omega depend de qui faut trouver les sommets que personne en depend
    
    tableau[compteur]->numero = compteur; //c'est le omega
    tableau[compteur]->duree = 0;
    int* tmp = calloc(compteur,compteur * sizeof(int)); //oui un deuxieme temp 
    for (int i = 0; i < MAJORANT; i++){
       for (int j = 0; j < MAJORANT; j++){
            if(tableau[i]->dependances[j] != -1)tmp[j] = 1;
       }
    }    

    for (int i = 0; i < compteur;i++)if(tmp[i] == 0) tableau[compteur]->dependances[i] = i;
    compteur++;

    tableau[compteur] = NULL;
    fclose(pointeurFichier);
    return tableau;
}


void affiche_tab (tache_h** t) {
    printf("debut affiche\n");
    for(int i = 0; i < MAJORANT ; i++){
        if (t[i] == NULL) break;
        printf("tache n°%d avec une duree : %d et a pour dependeces : ",t[i]->numero,t[i]->duree);
        for(int j = 0; j < MAJORANT; j++){  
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


// void graphifitication (tache_h** t) { //ca c'est un nom qui nom
//     int compteur = 0; //a deux doight de le mettre en varaible globale et de le recylcer encore une fois
//     graphe_h* res = calloc(1,sizeof(graphe_h)); //IA TIPS : calloc va proc sur toutes les listes a l'intérieur de la struct
//     while (t[compteur] != NULL) {
//         for (int i = 0 ; i< MAJORANT;i++){
//             if (t[compteur]->dependances[i] == -1){
//                 res->A[0][t[compteur]->numero] = 0;  
//                 continue;  
//             }
//             res->A[t[compteur]->numero][t[compteur]->dependances[i]] = t[compteur]->duree; 
//         }
//         compteur++;
//     }


//     __affiche_graph(res);
//     // printf("%d",res->A[0][0]);
// }




graphe_h* graphifitication(tache_h** t) {
    int compteur = 0;
    graphe_h* res = malloc(sizeof(graphe_h));

    // Initialiser la matrice d'adjacence à -1 (aucun arc)
    for (int i = 0; i < MAJORANT; i++) {
        for (int j = 0; j < MAJORANT; j++) {
            res->A[i][j] = 0;
        }
    }

    while (t[compteur] != NULL) {
        int a_des_dependances = 0;
        int u = t[compteur]->numero;

        for (int i = 0; i < MAJORANT; i++) {
            if (t[compteur]->dependances[i] != -1) {
                // Arc de la dépendance (i) vers la tâche courante (u), pondéré par la durée de i
                res->A[i][u] = t[i]->duree;
                a_des_dependances = 1;
            }
        }

        // Si la tâche (hors alpha) n'a aucun prédécesseur, la relier à alpha (0) avec un poids de 0
        if (!a_des_dependances && u != 0) {
            res->A[0][u] = 0;
        }

        compteur++;
    }

    return res;
}

// void parcours_dfs (int* visited, graphe_h* g, int sommet){
//     //hinted par l'ia mais le reste c humain made
//     //et genre y a pas de file natif dans les biblio standard de C
//     if(visited[sommet])return; //cas deja colorie
//     //donc le sommet n'est pas de visited
//     visited[sommet] = 1;
//     for (int i = 0; i < MAJORANT; i++){
//         if (g->A[sommet][i] != -1){ //voisin du sommet
//             !visited[i] ? assert(0) : parcours_dfs(visited, g, i);
//         }
//     }
// }


// int cycle_detector (graphe_h* g){
//     // je check les valeurs negative dans le read
//     //ca va etre une bicoloration
//     int visited[MAJORANT];
//     for(int i = 0; i< MAJORANT;i++)visited[i] = 0;
//     //genre une visited c'est 1 et l'autre couleurs c'est 2
    
// }



// États des sommets :
// 0 : Blanc (non visité)
// 1 : Gris  (en cours d'exploration dans la pile d'appels)
// 2 : Noir  (exploration terminée, aucun cycle depuis ce sommet)

int parcours_dfs(int* visited, graphe_h* g, int sommet) {
  if (visited[sommet] == 1) {
    return 1;  // Cycle détecté (on retombe sur un ancêtre en cours de visite)
  }
  if (visited[sommet] == 2) {
    return 0;  // Sommet déjà entièrement vérifié, pas de cycle ici
  }

  visited[sommet] = 1;  // On marque le sommet comme "en cours"

  for (int i = 0; i < MAJORANT; i++) {
    if (g->A[sommet][i] != -1) {  // Voisin existant
      if (parcours_dfs(visited, g, i) == 1) {
        return 1;  // On propage la détection du cycle vers le haut
      }
    }
  }

  visited[sommet] = 2;  // Exploration terminée pour ce sommet
  return 0;
}

int cycle_detector(graphe_h* g) {
  int visited[MAJORANT];
  for (int i = 0; i < MAJORANT; i++)visited[i] = 0;


  parcours_dfs(visited,g,0);//le 0 c'estle alpha
  return 0;  // Aucun cycle dans le graphe
}









int main (){
    tache_h** tab;
    printf("debut\n");
    tab = read("table/table 1.txt");
    affiche_tab(tab);
    graphe_h* g = graphifitication(tab);
    printf("\nfin\n");
}
