#ifndef AUTOMATE
#define AUTOMATE

#define MAJORANT 15

// en vrai cette structure est un peu inutile, on peut juste faire un tuple (malloc(konstante))
typedef struct tache {
    int duree;
    int dependances[MAJORANT]; //dans aucun monde y a un truc avec plus de MAJORANT de dependances
    // je fill dependances de -1 pour les voisins non utilisé
    int numero; // en vrai si je met dans un tableau ca sert a r, je peux juste prendre l'indice
}tache_h;

typedef struct graphe {
    int A[MAJORANT][MAJORANT]; //big matrix boy
}graphe_h;

#endif