#ifndef AUTOMATE
#define AUTOMATE

// en vrai cette structure est un peu inutile, on peut juste faire un tuple (malloc(konstante))
typedef struct tache {
    int duree;
    int* dependances; //dans aucun monde y a un truc avec plus de MAJORANT de dependances
    // je fill dependances de -1 pour les voisins non utilisé
    int numero; // en vrai si je met dans un tableau ca sert a r, je peux juste prendre l'indice
}tache_h;

typedef struct ehcat {
    //tentative de remplacer le define majorant
    //le quoi ? :)
    tache_h** t;
    int taille;
}ehcat;

typedef struct graphe {
    int taille; //oui c pa opti je l'ai deja cette info mais flemme 
    //+ je la duplique une unique fois
    int nb_arc;
    int** A; //big matrix boy
}graphe_h;

#endif