#include "automate.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <stdlib.h>



ehcat* read (char* nomDuTXT){
    //verif 2s si le nom est good or nah
    int compteur = 0;    
    int tiempo;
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
    char buffer[100]; 
    
    int lines = 2;//oui c normal
    compteur = 0; //recyclage de variable, 100% bio, meme pas sur que ca soit un int mais vas y
    int last_ch = '\n';
    while ((compteur = fgetc(pointeurFichier)) != EOF) {
        if (compteur == '\n') lines++;
        last_ch = compteur;
    }
    if (last_ch != '\n') lines++;
    rewind(pointeurFichier); //reset the pointer


    compteur = 1; //recyclage de variable, 200% bio 
    ehcat* res = malloc(sizeof(ehcat));
    tache_h** tableau = malloc(sizeof(tache_h*) * lines); // j'ai mis 100 sur les deux, mais je pense que majore bien


    char* temp; //wallah c'est un temp qui est temp
                //*je ne suis pas croyant 
    for(int i = 0; i < lines; i++){
        tableau[i] = malloc(sizeof(tache_h));
        tableau[i]->dependances = malloc(sizeof(int) * lines); 
        for(int j = 0; j < lines; j++){
            tableau[i]->dependances[j]=-1;
        }
    }
    for(int i = 0; i<lines;i++)tableau[0]->dependances[i]=-1;
    

    tableau[0]->numero = 0; //c'est le alpha
    tableau[0]->duree = 0;

    while (fgets(buffer, 100, pointeurFichier)) {
        // printf("%s\n", buffer);
        temp = strtok(buffer, " "); //en gros je split buffer et je prend un morceau a chaque fois 
                                            //et temp devient null des qu'il y a plus rien
        tableau[compteur]->numero = atoi(temp);; //atoi c'est pour "Interprets an integer value in a byte string [...]" (source Zeal)
        // debut = atoi(temp);
        temp = strtok(NULL, " ");//la je prend le prochain mais jsp pk le NULL, idk g trouve ca sur Stack Overflow


        tiempo = atoi(temp);
        assert(tiempo >= 0); //Negative value check here
        tableau[compteur]->duree = tiempo;
        temp = strtok(NULL, " ");


        for(int i = 0;i<lines;i++){
            if (temp != NULL){
                tableau[compteur]->dependances[atoi(temp)] = atoi(temp);
                temp = strtok(NULL, " ");
            }
        }
        compteur++;
    }


    //pour savoir omega depend de qui faut trouver les sommets que personne en depend
    
    tableau[compteur]->numero = compteur; //c'est le omega
    tableau[compteur]->duree = 0;
    int* tmp = calloc(lines, sizeof(int)); //oui un deuxieme temp 
    for (int i = 0; i < lines; i++){
       for (int j = 0; j < lines; j++){
            if(tableau[i]->dependances[j] != -1)tmp[j] = 1;
       }
    }    

    for (int i = 1; i < compteur;i++)if(tmp[i] == 0) tableau[compteur]->dependances[i] = i;
    //je skip le 0 car omega ne depend pas d'alpha
    compteur++;

    tableau[compteur] = NULL;
    fclose(pointeurFichier);
    res->t = tableau;
    res->taille = lines;
    return res;
}


void affiche_tab (ehcat* e) {
    tache_h** t = e->t;
    printf("debut affiche\n");
    for(int i = 0; i < e->taille ; i++){
        if (t[i] == NULL) break;
        printf("tache n°%d avec une duree : %d et a pour dependeces : ",t[i]->numero,t[i]->duree);
        for(int j = 0; j < e->taille; j++){  
            printf("%d ",t[i]->dependances[j]);
        }
        printf("\n");
    }
    printf("fin affichage\n");
}


void __affiche_graph (graphe_h* g){
    //ptn incroyable decouvert (par l'ia) le -3 entre le %d c'est pour laisser 3 width dans tout les cas 
    // meme si le nombre fais moins de 3 de width
    printf("Création du graphe d’ordonnancement\n");
    printf("%d sommet\n",g->taille);
    printf("%d arc(s)\n",g->nb_arc);
    //ne lisez pas ca c'est du print
    for(int i = 0; i < g->taille;i++)for(int j = 0; j < g->taille; j++)if(g->A[i][j] != -1)printf("%d -> %d = %d\n",i,j,g->A[i][j]);
    printf("\nMatrices des valeurs\n");



    printf("   ");
    for (int i = 0; i<g->taille;i++)printf("%-3d", i);
    printf("\n");


    for (int i = 0; i < g->taille; i++) {
        printf("%-3d", i); 
        for (int j = 0; j < g->taille; j++) {
            if (g->A[i][j] == -1) printf("*  ");
            else printf("%-3d", g->A[i][j]);
        }
        printf("\n");
    }

} 


graphe_h* graphifitication(ehcat* e) {
    tache_h** t = e->t;
    int compteur = 0;
    graphe_h* res = malloc(sizeof(graphe_h));
    res->taille = e->taille;
    res->nb_arc = 0;
    res->A = malloc(sizeof(int*) * e->taille); 
    for (int i = 0; i < e->taille; i++) {
        res->A[i] = malloc(sizeof(int) * e->taille);
        for (int j = 0; j < e->taille; j++) {
            res->A[i][j] = -1;
        }
    }

    while (t[compteur] != NULL) {
        int a_des_dependances = 0;
        int u = t[compteur]->numero;

        for (int i = 0; i < e->taille; i++) {
            if (t[compteur]->dependances[i] != -1) {
                res->A[i][u] = t[i]->duree;
                a_des_dependances = 1;
                res->nb_arc++;
            }
        }

        if (!a_des_dependances && u != 0) {
            res->A[0][u] = 0;
        }

        compteur++;
    }
    return res;
}

int parcours_dfs(int* visited, graphe_h* g, int sommet) {
    //jvoulais faire une tri-coloration mais c un graphe orienté :(
    //mais bon y a meme pas de librairie de C par default avec une struct de file (FIFO)
    if (visited[sommet] == 1)return 1; 
    if (visited[sommet] == 2)return 0;


    visited[sommet] = 1;  //en train de se faire visiter 

    for (int i = 0; i < g->taille; i++) {
        if (g->A[sommet][i] != -1) {  
            if (parcours_dfs(visited, g, i) == 1) {
            return 1;  //recursive baby
            }
        }
    }

    visited[sommet] = 2;  //man he is dead
    return 0;
}

void cycle_detector(graphe_h* g) {
    int visited[g->taille];
    for (int i = 0; i < g->taille; i++)visited[i] = 0;
    printf("\n");
    parcours_dfs(visited,g,0) ? printf("y a pa de cycle\n") : printf("y a un cycle\n");
    //le 0 c'estle alpha
}




ehcat* fichier_selector (){
    int num;
    printf("Choisis un numero :\n");
    scanf("%d",&num);
    while (num < 0 || num > 14){
        printf("y a de table avec ce num chef");
        printf("Choisis un numero :\n");
        scanf("%d",&num);
    }
    ehcat* res = malloc(sizeof(ehcat));
    char nom[67];
    snprintf(nom, sizeof(nom), "table/table %d.txt", num);
    res = read(nom); 

    return res;

}


int* ranking (graphe_h* g){
    //alors la je ne sais pas ce qu'on me demande 
    //je suppose que c'est pour le detection de cycle mais j'ai pas envie d'utiliser la methode du cours 
    //et je ne suis pas oblige d'utiliser leurs methode (je crois ?)
    //donc la c full IA et je ne vais pas le relire
    int n = g->taille;
    
    // Allocation du tableau des rangs
    int* rangs = (int*)calloc(n, sizeof(int));
    if (!rangs) return NULL;

    int modifie = 1;
    int iterations = 0;
    int max_iterations = n * n; // Sécurité pour éviter une boucle infinie en présence de circuits

    // Propagation itérative : on met à jour les rangs tant qu'il y a des changements
    while (modifie && iterations < max_iterations) {
        modifie = 0;
        iterations++;

        // Parcourir tous les arcs (i -> j) du graphe via la matrice d'adjacence
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // S'il existe un arc entre i et j (en adaptant -1 selon votre sentinelle)
                if (g->A[i][j] != -1) {
                    // Le rang de j doit être au moins égal à (rang de i + 1)
                    if (rangs[j] < rangs[i] + 1) {
                        rangs[j] = rangs[i] + 1;
                        modifie = 1; // Un changement a été fait, on continue la boucle
                    }
                }
            }
        }
    }

    return rangs;
}




int** calendrierlisation (graphe_h* g, ehcat* e, int* marge){
    //fck j'ai envie de mettre le cal dans les args mais ca veut dire que je dois l'init dehors
    //full IA gen this shit, ye c du cours donc pas si interresant
    //still got skill issue, j'arrivais pas a faire le truc sans file
    //j'aillais juste remettre les sommets qui posais probleme dans la file
    //et while le truc
    int n = g->taille;
    int** res = malloc(sizeof(int*) * n);
    for (int i = 0; i < n; i++) {
        res[i] = malloc(2 * sizeof(int));
        res[i][0] = 0;  // Date au plus tôt
        res[i][1] = -1; // Date au plus tard (pas encore calculée)
    }

    int* rangs = ranking(g);

    // Trouver le rang maximal (celui de omega, soit n - 1)
    int max_rang = 0;
    for (int i = 0; i < n; i++) {
        if (rangs[i] > max_rang) {
            max_rang = rangs[i];
        }
    }

    // 1. Calcul du calendrier au plus tôt (rangs croissants)
    for (int r = 0; r <= max_rang; r++) {
        for (int u = 0; u < n; u++) {
            if (rangs[u] == r) {
                for (int v = 0; v < n; v++) {
                    if (g->A[u][v] != -1) {
                        if (res[u][0] + g->A[u][v] > res[v][0]) {
                            res[v][0] = res[u][0] + g->A[u][v];
                        }
                    }
                }
            }
        }
    }

    // Initialisation de la date au plus tard de fin de projet (omega = n - 1)
    int date_fin = res[n - 1][0];
    for (int i = 0; i < n; i++) {
        res[i][1] = date_fin;
    }

    // 2. Calcul du calendrier au plus tard (rangs décroissants)
    for (int r = max_rang; r >= 0; r--) {
        for (int u = 0; u < n; u++) {
            if (rangs[u] == r) {
                for (int v = 0; v < n; v++) {
                    if (g->A[u][v] != -1) {
                        if (res[v][1] - g->A[u][v] < res[u][1]) {
                            res[u][1] = res[v][1] - g->A[u][v];
                        }
                    }
                }
            }
        }
    }

    // 3. Calcul des marges
    for (int i = 0; i < n; i++) {
        marge[i] = res[i][1] - res[i][0];
    }

    free(rangs);
    return res;
}

int main (){
    printf("debut\n");
    ehcat* test = fichier_selector();
    // affiche_tab(test);
    graphe_h* g = graphifitication(test);
    __affiche_graph(g);
    cycle_detector(g);
    printf("\nfin\n");
}
