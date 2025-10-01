#include <stdio.h>
#include <stdlib.h>

typedef struct NoeudSimple {
    int valeur;
    struct NoeudSimple *suivant;
} NoeudSimple;

typedef NoeudSimple *ListeSimple;

typedef struct NoeudDouble {
    int valeur;
    struct NoeudDouble *precedent;
    struct NoeudDouble *suivant;
} NoeudDouble;

typedef NoeudDouble *ListeDouble;

NoeudSimple *creer_noeud_simple(int val) {
    NoeudSimple *nouveau_noeud = (NoeudSimple *)malloc(sizeof(NoeudSimple));
    if (nouveau_noeud != NULL) {
        nouveau_noeud->valeur = val;
        nouveau_noeud->suivant = NULL;
    }
    return nouveau_noeud;
}

NoeudDouble *creer_noeud_double(int val) {
    NoeudDouble *nouveau_noeud = (NoeudDouble *)malloc(sizeof(NoeudDouble));
    if (nouveau_noeud != NULL) {
        nouveau_noeud->valeur = val;
        nouveau_noeud->precedent = NULL;
        nouveau_noeud->suivant = NULL;
    }
    return nouveau_noeud;
}


void afficher_lsc(ListeSimple tete) {
    NoeudSimple *courant = tete;
    if (courant == NULL) {
        printf("La liste est vide.\n");
        return;
    }
    printf("Liste : ");
    while (courant != NULL) {
        printf("%d -> ", courant->valeur);
        courant = courant->suivant;
    }
    printf("NULL\n");
}

void afficher_ldc(ListeDouble tete) {
    NoeudDouble *courant = tete;
    if (courant == NULL) {
        printf("La liste est vide.\n");
        return;
    }
    printf("Liste : NULL <- ");
    while (courant != NULL) {
        printf("%d ", courant->valeur);
        if (courant->suivant != NULL) {
            printf("<-> ");
        }
        courant = courant->suivant;
    }
    printf("-> NULL\n");
}

void afficher_lsc_circulaire(ListeSimple tete) {
    if (tete == NULL) {
        printf("La liste circulaire est vide.\n");
        return;
    }
    NoeudSimple *courant = tete;
    printf("Liste Circulaire : ");
    do {
        printf("%d -> ", courant->valeur);
        courant = courant->suivant;
    } while (courant != tete);
    printf("(Retour à %d)\n", tete->valeur);
}

void afficher_ldc_circulaire(ListeDouble tete) {
    if (tete == NULL) {
        printf("La liste circulaire double est vide.\n");
        return;
    }
    NoeudDouble *courant = tete;
    printf("Liste Double Circulaire : (Précédent de %d est %d) <-> ", tete->valeur, tete->precedent->valeur);
    do {
        printf("%d ", courant->valeur);
        courant = courant->suivant;
        if (courant != tete) {
             printf("<-> ");
        }
    } while (courant != tete);
    printf("<-> (Retour à %d)\n", tete->valeur);
}


ListeSimple supprimer_toutes_occurrences(ListeSimple tete, int val_a_supprimer) {
    if (tete == NULL) return NULL;

    while (tete != NULL && tete->valeur == val_a_supprimer) {
        NoeudSimple *temp = tete;
        tete = tete->suivant;
        free(temp);
    }

    
    if (tete == NULL) return NULL;

    NoeudSimple *courant = tete;
    NoeudSimple *precedent = NULL;

    while (courant != NULL) {
        if (courant->valeur == val_a_supprimer) {
            // Suppression du nœud courant
            precedent->suivant = courant->suivant;
            free(courant);
            
            courant = precedent->suivant; 
        } else {
            // Avancer les pointeurs
            precedent = courant;
            courant = courant->suivant;
        }
    }
    return tete;
}

void executer_exercice_1() {
    ListeSimple liste_ex1 = NULL;
    int valeur, val_a_supprimer;
    int n, i;

    printf("\n--- Exercice 1 : Supprimer toutes les occurrences (LSC) ---\n");
    printf("Combien d'éléments voulez-vous ajouter à la liste ? ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Entrez l'élément %d : ", i + 1);
        scanf("%d", &valeur);
        // Ajout simple en tête pour la construction rapide
        NoeudSimple *nouveau = creer_noeud_simple(valeur);
        if (nouveau) {
            nouveau->suivant = liste_ex1;
            liste_ex1 = nouveau;
        }
    }
    printf("Liste initiale : ");
    afficher_lsc(liste_ex1);

    if (liste_ex1 != NULL) {
        printf("Entrez l'élément à supprimer (toutes les occurrences) : ");
        scanf("%d", &val_a_supprimer);
        liste_ex1 = supprimer_toutes_occurrences(liste_ex1, val_a_supprimer);
        printf("Liste après suppression : ");
        afficher_lsc(liste_ex1);
    }
    // Libération de la mémoire restante
    while (liste_ex1 != NULL) {
        NoeudSimple *temp = liste_ex1;
        liste_ex1 = liste_ex1->suivant;
        free(temp);
    }
}

// --- Exercice 2 : Insertion d'un élément dans une LSC triée ---

ListeSimple insertion_lsc_triee(ListeSimple tete, int val) {
    NoeudSimple *nouveau_noeud = creer_noeud_simple(val);
    if (nouveau_noeud == NULL) return tete; // Échec allocation

    // 1. Insertion en tête ou liste vide
    if (tete == NULL || tete->valeur >= val) {
        nouveau_noeud->suivant = tete;
        return nouveau_noeud; // Nouvelle tête
    }

    // 2. Recherche de la position
    NoeudSimple *courant = tete;
    // On avance tant qu'il y a un suivant ET que le SUIVANT est plus petit que la valeur (pour insérer APRÈS)
    while (courant->suivant != NULL && courant->suivant->valeur < val) {
        courant = courant->suivant;
    }

    // 3. Insertion
    nouveau_noeud->suivant = courant->suivant;
    courant->suivant = nouveau_noeud;

    return tete; // La tête n'a pas changé
}

void executer_exercice_2() {
    ListeSimple liste_ex2 = NULL;
    int valeur, choix = 1;

    printf("\n--- Exercice 2 : Insertion dans une LSC Triée ---\n");

    while (choix == 1) {
        printf("Entrez l'élément à insérer : ");
        scanf("%d", &valeur);
        liste_ex2 = insertion_lsc_triee(liste_ex2, valeur);
        printf("Liste actuelle (triée) : ");
        afficher_lsc(liste_ex2);
        printf("Voulez-vous insérer un autre élément ? (1 pour Oui, 0 pour Non) : ");
        scanf("%d", &choix);
    }

    // Libération de la mémoire
    while (liste_ex2 != NULL) {
        NoeudSimple *temp = liste_ex2;
        liste_ex2 = liste_ex2->suivant;
        free(temp);
    }
}

// --- Exercice 3 : Insertion d'un élément dans une LDC triée ---

ListeDouble insertion_ldc_triee(ListeDouble tete, int val) {
    NoeudDouble *nouveau_noeud = creer_noeud_double(val);
    if (nouveau_noeud == NULL) return tete; // Échec allocation

    // 1. Insertion en tête ou liste vide
    if (tete == NULL || tete->valeur >= val) {
        nouveau_noeud->suivant = tete;
        if (tete != NULL) {
            tete->precedent = nouveau_noeud;
        }
        return nouveau_noeud; // Nouvelle tête
    }

    // 2. Recherche de la position
    NoeudDouble *courant = tete;
    // On avance tant qu'il y a un suivant ET que le SUIVANT est plus petit que la valeur
    while (courant->suivant != NULL && courant->suivant->valeur < val) {
        courant = courant->suivant;
    }

    // 3. Insertion entre 'courant' et 'courant->suivant'
    nouveau_noeud->suivant = courant->suivant;
    nouveau_noeud->precedent = courant;
    
    if (courant->suivant != NULL) {
        courant->suivant->precedent = nouveau_noeud;
    }
    courant->suivant = nouveau_noeud;

    return tete; // La tête n'a pas changé
}

void executer_exercice_3() {
    ListeDouble liste_ex3 = NULL;
    int valeur, choix = 1;

    printf("\n--- Exercice 3 : Insertion dans une LDC Triée ---\n");

    while (choix == 1) {
        printf("Entrez l'élément à insérer : ");
        scanf("%d", &valeur);
        liste_ex3 = insertion_ldc_triee(liste_ex3, valeur);
        printf("Liste actuelle (triée) : ");
        afficher_ldc(liste_ex3);
        printf("Voulez-vous insérer un autre élément ? (1 pour Oui, 0 pour Non) : ");
        scanf("%d", &choix);
    }

    // Libération de la mémoire
    while (liste_ex3 != NULL) {
        NoeudDouble *temp = liste_ex3;
        liste_ex3 = liste_ex3->suivant;
        free(temp);
    }
}

// --- Exercice 4 : Insertion en tête et en queue dans une LSC Circulaire ---

// Attention : Dans une LSC Circulaire, on garde souvent un pointeur sur la QUEUE
// car l'insertion en TÊTE est facile (queue->suivant = nouveau_noeud; nouveau_noeud->suivant = tête;)
// et l'insertion en QUEUE est facile (nouveau_noeud->suivant = tête; queue->suivant = nouveau_noeud; nouvelle_queue = nouveau_noeud;)
// Pour simplifier et correspondre à la structure de l'exercice 2, nous allons garder un pointeur sur la TÊTE.

ListeSimple insertion_lsc_circulaire_tete(ListeSimple tete, int val) {
    NoeudSimple *nouveau = creer_noeud_simple(val);
    if (nouveau == NULL) return tete;

    if (tete == NULL) {
        nouveau->suivant = nouveau; // Pointe sur lui-même
        return nouveau;
    }

    // Trouver le dernier élément (la queue)
    NoeudSimple *queue = tete;
    while (queue->suivant != tete) {
        queue = queue->suivant;
    }

    // Insertion
    nouveau->suivant = tete; // Le nouveau pointe sur l'ancienne tête
    queue->suivant = nouveau; // La queue pointe sur le nouveau (nouvelle tête)

    return nouveau; // Le nouveau nœud est la nouvelle tête
}

ListeSimple insertion_lsc_circulaire_queue(ListeSimple tete, int val) {
    NoeudSimple *nouveau = creer_noeud_simple(val);
    if (nouveau == NULL) return tete;

    if (tete == NULL) {
        nouveau->suivant = nouveau; // Pointe sur lui-même
        return nouveau;
    }

    // Trouver le dernier élément (la queue)
    NoeudSimple *queue = tete;
    while (queue->suivant != tete) {
        queue = queue->suivant;
    }

    // Insertion
    nouveau->suivant = tete; // Le nouveau pointe sur la tête
    queue->suivant = nouveau; // L'ancienne queue pointe sur le nouveau (nouvelle queue)

    return tete; // La tête ne change pas
}

void executer_exercice_4() {
    ListeSimple liste_ex4 = NULL;
    int valeur, choix;

    printf("\n--- Exercice 4 : Insertion Tête et Queue dans une LSC Circulaire ---\n");

    do {
        printf("\nQue voulez-vous faire ?\n");
        printf("1. Insérer en tête\n");
        printf("2. Insérer en queue\n");
        printf("3. Afficher la liste\n");
        printf("0. Retour au menu principal\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                printf("Entrez l'élément à insérer en TÊTE : ");
                scanf("%d", &valeur);
                liste_ex4 = insertion_lsc_circulaire_tete(liste_ex4, valeur);
                break;
            case 2:
                printf("Entrez l'élément à insérer en QUEUE : ");
                scanf("%d", &valeur);
                liste_ex4 = insertion_lsc_circulaire_queue(liste_ex4, valeur);
                break;
            case 3:
                afficher_lsc_circulaire(liste_ex4);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);

    // Libération de la mémoire
    if (liste_ex4 != NULL) {
        NoeudSimple *courant = liste_ex4->suivant;
        NoeudSimple *temp;
        while (courant != liste_ex4) {
            temp = courant;
            courant = courant->suivant;
            free(temp);
        }
        free(liste_ex4); // Libérer la tête
    }
}

// --- Exercice 5 : Insertion en tête et en queue dans une LDC Circulaire ---

// Dans une LDC Circulaire, la tête et la queue sont liées : tete->precedent est la queue, et queue->suivant est la tête.
// Nous allons garder un pointeur sur la TÊTE.

ListeDouble insertion_ldc_circulaire_tete(ListeDouble tete, int val) {
    NoeudDouble *nouveau = creer_noeud_double(val);
    if (nouveau == NULL) return tete;

    if (tete == NULL) {
        nouveau->suivant = nouveau;
        nouveau->precedent = nouveau;
        return nouveau;
    }

    NoeudDouble *queue = tete->precedent; // La queue est le prédécesseur de la tête

    // Nouveaux liens pour le nouveau nœud
    nouveau->suivant = tete;
    nouveau->precedent = queue;

    // Mise à jour des liens existants
    tete->precedent = nouveau;
    queue->suivant = nouveau;

    return nouveau; // Le nouveau nœud est la nouvelle tête
}

ListeDouble insertion_ldc_circulaire_queue(ListeDouble tete, int val) {
    NoeudDouble *nouveau = creer_noeud_double(val);
    if (nouveau == NULL) return tete;

    if (tete == NULL) {
        nouveau->suivant = nouveau;
        nouveau->precedent = nouveau;
        return nouveau;
    }

    NoeudDouble *queue = tete->precedent; // La queue est le prédécesseur de la tête

    // Nouveaux liens pour le nouveau nœud
    nouveau->suivant = tete;
    nouveau->precedent = queue;

    // Mise à jour des liens existants
    tete->precedent = nouveau;
    queue->suivant = nouveau;

    return tete; // La tête ne change pas
}

void executer_exercice_5() {
    ListeDouble liste_ex5 = NULL;
    int valeur, choix;

    printf("\n--- Exercice 5 : Insertion Tête et Queue dans une LDC Circulaire ---\n");

    do {
        printf("\nQue voulez-vous faire ?\n");
        printf("1. Insérer en tête\n");
        printf("2. Insérer en queue\n");
        printf("3. Afficher la liste\n");
        printf("0. Retour au menu principal\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                printf("Entrez l'élément à insérer en TÊTE : ");
                scanf("%d", &valeur);
                liste_ex5 = insertion_ldc_circulaire_tete(liste_ex5, valeur);
                break;
            case 2:
                printf("Entrez l'élément à insérer en QUEUE : ");
                scanf("%d", &valeur);
                liste_ex5 = insertion_ldc_circulaire_queue(liste_ex5, valeur);
                break;
            case 3:
                afficher_ldc_circulaire(liste_ex5);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);

    // Libération de la mémoire
    if (liste_ex5 != NULL) {
        NoeudDouble *courant = liste_ex5->suivant;
        NoeudDouble *temp;
        while (courant != liste_ex5) {
            temp = courant;
            courant = courant->suivant;
            free(temp);
        }
        free(liste_ex5); // Libérer la tête
    }
}

// --- Fonction Principale (Menu) ---

int main() {
    int choix_menu;

    do {
        printf("\n======================================================\n");
        printf("            MENU DES EXERCICES DE LISTES CHAÎNÉES\n");
        printf("======================================================\n");
        printf("1. Lire un élément et supprimer toutes les occurrences dans la Liste simplement chainee\n");
        printf("2. Insertion d'un élément dans une Liste Simplement Chaînée triée\n");
        printf("3. Insertion d'un élément dans une Liste Doublement Chaînée triée\n");
        printf("4. Insertion en tête et en queue dans une Liste Simplement Chaînée Circulaire\n");
        printf("5. Insertion en tête et en queue dans une Liste Doublement Chaînée Circulaire\n");
        printf("0. Quitter\n");
        printf("------------------------------------------------------\n");
        printf("Votre choix : ");
        scanf("%d", &choix_menu);

        switch (choix_menu) {
            case 1:
                executer_exercice_1();
                break;
            case 2:
                executer_exercice_2();
                break;
            case 3:
                executer_exercice_3();
                break;
            case 4:
                executer_exercice_4();
                break;
            case 5:
                executer_exercice_5();
                break;
            case 0:
                printf("Programme terminé. Au revoir !\n");
                break;
            default:
                printf("Choix invalide. Veuillez réessayer.\n");
        }
    } while (choix_menu != 0);

    return 0;
}
