#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure pour les classes
typedef struct Classe {
    char nom[20];
    int att;
    int def;
    int HPmax;
    int rest;
} Classe;

// Structure pour les accessoires
typedef struct Accessoire {
    char nom[30];
    int attBonus;
    int defBonus;
    int HPBonus;
    int restBonus;
    int stressReduction;
    struct Accessoire *suivant; // Pour les listes chaînées
} Accessoire;

// Structure pour les personnages
typedef struct Personnage {
    char nom[30];
    Classe classe;
    int HP;
    int HPmax;
    int stress;
    int nbCombats;
    struct Accessoire *accessoire1;
    struct Accessoire *accessoire2;
    struct Personnage *suivant; // Pour les listes chaînées
} Personnage;

// Structure enrichie pour les ennemis
typedef struct Ennemi {
    char nom[30];
    int niveau;
    int att; // Attaque physique
    int def; // Défense
    int HP; // Points de vie
    int stressAtt; // Niveau de stress infligé
    int type; // 0 = Physique, 1 = Magique
} Ennemi;

// Listes chaînées pour les personnages et accessoires
typedef struct ListePersonnages {
    Personnage *tete;
} ListePersonnages;

typedef struct ListeAccessoires {
    Accessoire *tete;
} ListeAccessoires;

// Initialisation des classes
Classe init_classe(char *nom, int att, int def, int HPmax, int rest) {
    Classe classe;
    strcpy(classe.nom, nom);
    classe.att = att;
    classe.def = def;
    classe.HPmax = HPmax;
    classe.rest = rest;
    return classe;
}

void init_classes(Classe *classes) {
    classes[0] = init_classe("Furie", 13, 0, 20, 0);
    classes[1] = init_classe("Vestale", 3, 0, 20, 10);
    classes[2] = init_classe("Chasseur de primes", 7, 3, 25, 3);
    classes[3] = init_classe("Maitre chien", 10, 6, 17, 5);
}

// Création d'un personnage
Personnage *creer_personnage(char *nom, Classe classe) {
    Personnage *perso = malloc(sizeof(Personnage));
    if (perso == NULL) {
        fprintf(stderr, "Erreur d'allocation de mémoire pour le personnage.\n");
        exit(EXIT_FAILURE);
    }
    strcpy(perso->nom, nom);
    perso->classe = classe;
    perso->HP = classe.HPmax;
    perso->HPmax = classe.HPmax;
    perso->stress = 0;
    perso->nbCombats = 0;
    perso->accessoire1 = NULL;
    perso->accessoire2 = NULL;
    perso->suivant = NULL;
    return perso;
}

// Ajout d'un personnage à la liste
void ajouter_personnage(ListePersonnages *liste, Personnage *perso) {
    perso->suivant = liste->tete;
    liste->tete = perso;
}

// Initialisation des personnages par niveau
void init_personnages_niveaux(char personnages[][30], Classe *classes, int niveau, ListePersonnages *liste) {
    switch (niveau) {
        case 2:
            ajouter_personnage(liste, creer_personnage("Ariana", classes[1])); // Vestale
            break;
        case 4:
            ajouter_personnage(liste, creer_personnage("Garm", classes[3])); // Maître chien
            break;
        case 6:
            ajouter_personnage(liste, creer_personnage("Bjorn", classes[2])); // Chasseur de primes
            break;
        case 8:
            ajouter_personnage(liste, creer_personnage("Kara", classes[0])); // Furie
            break;
        default:
            break;
    }
}

int personnage_existe(ListePersonnages *liste, char *nom) {
    Personnage *courant = liste->tete;
    while (courant) {
        if (strcmp(courant->nom, nom) == 0) {
            return 1; // Personnage trouvé
        }
        courant = courant->suivant;
    }
    return 0; // Personnage non trouvé
}


// Fonction pour afficher les personnages
void afficher_personnages(ListePersonnages *personnages) {
    printf("\n=== Liste des Personnages ===\n");
    Personnage *p = personnages->tete;
    int index = 1; // Numérotation des personnages
    while (p) { 
        printf("%d. Nom : %s (Classe : %s) - Att : %d, Def : %d, HP : %d/%d, Rest : %d, Stress : %d, Combats : %d\n", 
               index, p->nom, p->classe.nom, p->classe.att, p->classe.def, p->HP, p->HPmax, p->classe.rest, p->stress, p->nbCombats);
        index++;
        p = p->suivant;
    }
    printf("=============================\n");
}

// Fonction pour afficher les accessoires
void afficher_accessoires(ListeAccessoires *liste) {
    printf("\n=== Liste des Accessoires ===\n");
    Accessoire *courant = liste->tete;
    while (courant) {
        printf("Nom : %s - AttBonus : %d, DefBonus : %d, HPBonus : %d, RestBonus : %d, StressReduction : %d\n",
               courant->nom, courant->attBonus, courant->defBonus, courant->HPBonus, courant->restBonus, courant->stressReduction);
        courant = courant->suivant;
    }
    printf("=============================\n");
}

// Initialisation des accessoires
Accessoire *creer_accessoire(char *nom, int attBonus, int defBonus, int HPBonus, int restBonus, int stressReduction) {
    Accessoire *acc = malloc(sizeof(Accessoire));
    if (acc == NULL) {
        fprintf(stderr, "Erreur d'allocation de mémoire pour l'accessoire.\n");
        exit(EXIT_FAILURE);
    }
    strcpy(acc->nom, nom);
    acc->attBonus = attBonus;
    acc->defBonus = defBonus;
    acc->HPBonus = HPBonus;
    acc->restBonus = restBonus;
    acc->stressReduction = stressReduction;
    acc->suivant = NULL;
    return acc;
}

// Ajout d'un accessoire à la liste
void ajouter_accessoire(ListeAccessoires *liste, Accessoire *acc) {
    acc->suivant = liste->tete;
    liste->tete = acc;
}

// Fonction pour dés-équiper les accessoires d’un personnage
void des_equiper_accessoires(Personnage *perso, ListeAccessoires *accessoires) {
    if (!perso || !accessoires) return;

    // Dés-équipe l'accessoire 1
    if (perso->accessoire1) {
        // Ajoute l'accessoire à la liste des accessoires disponibles
        perso->accessoire1->suivant = accessoires->tete;
        accessoires->tete = perso->accessoire1;
        printf("Accessoire '%s' dés-équipé de %s.\n", perso->accessoire1->nom, perso->nom);
        perso->accessoire1 = NULL; // Retire l'accessoire du personnage
    }

    // Dés-équipe l'accessoire 2
    if (perso->accessoire2) {
        // Ajoute l'accessoire à la liste des accessoires disponibles
        perso->accessoire2->suivant = accessoires->tete;
        accessoires->tete = perso->accessoire2;
        printf("Accessoire '%s' dés-équipé de %s.\n", perso->accessoire2->nom, perso->nom);
        perso->accessoire2 = NULL; // Retire l'accessoire du personnage
    }
}

// Fonction pour déplacer un personnage d’une liste à une autre
void deplacer_personnage(ListePersonnages *source, ListePersonnages *destination, char *nom) {
    if (!source || !destination) return;

    // Trouver le personnage dans la liste source
    Personnage *prev = NULL, *current = source->tete;
    while (current && strcmp(current->nom, nom) != 0) {
        prev = current;
        current = current->suivant;
    }

    if (!current) {
        printf("Personnage '%s' introuvable dans la liste source.\n", nom);
        return;
    }

    // Retirer le personnage de la liste source
    if (prev) {
        prev->suivant = current->suivant;
    } else {
        source->tete = current->suivant;
    }

    // Ajouter le personnage à la liste destination
    current->suivant = destination->tete;
    destination->tete = current;

    printf("Personnage '%s' déplacé vers la nouvelle liste.\n", nom);
}

// Fonction pour supprimer les personnages morts
void supprimer_personnages_morts(ListePersonnages *personnages) {
    if (!personnages) return;

    Personnage *current = personnages->tete;
    Personnage *prev = NULL;

    while (current) {
        if (current->HP <= 0) { // Si le personnage est mort
            printf("Personnage '%s' est mort et a été retiré de la partie.\n", current->nom);

            // Retirer le personnage de la liste
            if (prev) {
                prev->suivant = current->suivant;
            } else {
                personnages->tete = current->suivant;
            }

            // Libérer la mémoire du personnage
            Personnage *temp = current;
            current = current->suivant;
            free(temp);
        } else {
            prev = current;
            current = current->suivant;
        }
    }
}

// Initialisation des ennemis
void init_ennemis(Ennemi *ennemis) {
    strcpy(ennemis[0].nom, "Brigand");
    ennemis[0].niveau = 1; ennemis[0].att = 5; ennemis[0].def = 3; ennemis[0].HP = 15; ennemis[0].stressAtt = 5; ennemis[0].type = 0;

    strcpy(ennemis[1].nom, "Squelette");
    ennemis[1].niveau = 2; ennemis[1].att = 7; ennemis[1].def = 4; ennemis[1].HP = 20; ennemis[1].stressAtt = 10; ennemis[1].type = 1;

    strcpy(ennemis[2].nom, "Goule");
    ennemis[2].niveau = 3; ennemis[2].att = 10; ennemis[2].def = 5; ennemis[2].HP = 25; ennemis[2].stressAtt = 15; ennemis[2].type = 0;

    strcpy(ennemis[3].nom, "Gargouille");
    ennemis[3].niveau = 4; ennemis[3].att = 12; ennemis[3].def = 6; ennemis[3].HP = 30; ennemis[3].stressAtt = 18; ennemis[3].type = 1;

    strcpy(ennemis[4].nom, "Chevalier maudit");
    ennemis[4].niveau = 5; ennemis[4].att = 15; ennemis[4].def = 8; ennemis[4].HP = 35; ennemis[4].stressAtt = 20; ennemis[4].type = 0;

    strcpy(ennemis[5].nom, "Spectre");
    ennemis[5].niveau = 6; ennemis[5].att = 18; ennemis[5].def = 9; ennemis[5].HP = 40; ennemis[5].stressAtt = 25; ennemis[5].type = 1;

    strcpy(ennemis[6].nom, "Vampire");
    ennemis[6].niveau = 7; ennemis[6].att = 20; ennemis[6].def = 10; ennemis[6].HP = 45; ennemis[6].stressAtt = 30; ennemis[6].type = 0;

    strcpy(ennemis[8].nom, "Archidémon");
    ennemis[8].niveau = 9; ennemis[8].att = 25; ennemis[8].def = 15; ennemis[8].HP = 55; ennemis[8].stressAtt = 40; ennemis[8].type = 0;

    strcpy(ennemis[9].nom, "Seigneur des ombres");
    ennemis[9].niveau = 10; ennemis[9].att = 30; ennemis[9].def = 18; ennemis[9].HP = 60; ennemis[9].stressAtt = 50; ennemis[9].type = 1;
}

// Deter personnages_restants
int personnages_restants(ListePersonnages *liste) {
    Personnage *p = liste->tete;
    while (p) {
        if (p->HP > 0) {
            return 1; // Au moins un personnage vivant
        }
        p = p->suivant;
    }
    return 0; // Tous les personnages sont morts
}

// Gestion des combats 
// Attaque
int calcul_dommages(int att, int def) {
    float roll = ((rand() % 41) + 80) / 100.0; // Génère un nombre entre 0.8 et 1.2
    int dommages = (att - def) * roll;
    return dommages > 0 ? dommages : 1;
}

void attaquer(Personnage *perso, Ennemi *ennemi) {
    int dommages = calcul_dommages(perso->classe.att, ennemi->def);
    ennemi->HP -= dommages;
    printf("%s attaque %s pour %d points de dégâts. HP restant de l'ennemi : %d\n", 
           perso->nom, ennemi->nom, dommages, ennemi->HP);
}

// Défense
void defendre(Personnage *perso) {
    printf("%s se met en position de défense pour le prochain tour.\n", perso->nom);
}

// Restauration
void restaurer(Personnage *soigneur, Personnage *cible) {
    int points = soigneur->classe.rest;
    cible->HP += points;
    if (cible->HP > cible->HPmax) cible->HP = cible->HPmax;
    printf("%s restaure %d points de vie à %s. HP actuel : %d\n", 
           soigneur->nom, points, cible->nom, cible->HP);
}

// Tour du personnage
void tour_personnage(Personnage *perso, Ennemi *ennemi, ListePersonnages *liste) {
    printf("\nTour de %s (HP : %d/%d, Stress : %d)\n", perso->nom, perso->HP, perso->HPmax, perso->stress);
    printf("Actions disponibles :\n");
    printf("1. Attaquer\n");
    printf("2. Restaurer des points de vie\n");
    printf("3. Défendre\n");

    int choix;
    printf("Choisissez une action : ");
    scanf("%d", &choix);

    switch (choix) {
        case 1: // Attaquer
            attaquer(perso, ennemi);
            break;

        case 2: { // Restaurer
            printf("Choisissez une cible pour la restauration (entrez le nom) :\n");
            Personnage *cible = liste->tete;
            while (cible) {
                printf("- %s (HP : %d/%d)\n", cible->nom, cible->HP, cible->HPmax);
                cible = cible->suivant;
            }

            char nom_cible[30];
            scanf("%s", nom_cible);

            cible = liste->tete;
            while (cible && strcmp(cible->nom, nom_cible) != 0) {
                cible = cible->suivant;
            }

            if (cible) {
                restaurer(perso, cible);
            } else {
                printf("Cible invalide ! Aucun soin effectué.\n");
            }
            break;
        }

        case 3: // Défendre
            defendre(perso);
            break;

        default:
            printf("Action invalide. Aucun effet.\n");
    }
}

// Actions de l'ennemi  
Personnage *choisir_cible(ListePersonnages *liste) {
    int total = 0;
    Personnage *p = liste->tete;

    // Compter les personnages vivants
    while (p) {
        if (p->HP > 0) total++;
        p = p->suivant;
    }

    if (total == 0) return NULL; // Aucun personnage vivant

    int choix = rand() % total; // Choix aléatoire
    p = liste->tete;
    while (p) {
        if (p->HP > 0) {
            if (choix == 0) return p;
            choix--;
        }
        p = p->suivant;
    }
    return NULL;
}

void action_ennemi(Ennemi *ennemi, ListePersonnages *combattants) {
    Personnage *cible = choisir_cible(combattants);
    if (!cible) {
        printf("Tous les personnages sont morts. L'ennemi n'a plus de cible.\n");
        return;
    }

    int choix = rand() % 2; // 0 : attaque physique, 1 : attaque de stress
    if (choix == 0) {
        int dommages = calcul_dommages(ennemi->att, cible->classe.def);
        cible->HP -= dommages;
        printf("%s attaque %s pour %d points de dégâts. HP restant : %d\n", 
               ennemi->nom, cible->nom, dommages, cible->HP);
    } else {
        int stress = calcul_dommages(ennemi->stressAtt, 0); // Pas de défense pour le stress
        cible->stress += stress;
        printf("%s attaque %s pour %d points de stress. Stress actuel : %d\n", 
               ennemi->nom, cible->nom, stress, cible->stress);
    }
}

// Tour de l'ennemi
void tour_ennemi(Ennemi *ennemi, ListePersonnages *liste) {
    printf("\nTour de l'ennemi : %s (HP : %d)\n", ennemi->nom, ennemi->HP);
    action_ennemi(ennemi, liste);
}

// Combat
void combat(ListePersonnages *personnages, Ennemi *ennemi) {
    while (ennemi->HP > 0 && personnages_restants(personnages)) {
        // Tour des personnages
        Personnage *perso = personnages->tete;
        while (perso) {
            if (perso->HP > 0) {
                tour_personnage(perso, ennemi, personnages);
            }
            if (ennemi->HP <= 0) {
                printf("L'ennemi %s a été vaincu !\n", ennemi->nom);
                return;
            }
            perso = perso->suivant;
        }

        // Tour de l'ennemi
        if (ennemi->HP > 0) {
            tour_ennemi(ennemi, personnages);
        }
    }
}

// Ajouter un combattant unique
void ajouter_combattant_unique(ListePersonnages *combattants, Personnage *perso) {
    Personnage *courant = combattants->tete;
    while (courant) {
        if (strcmp(courant->nom, perso->nom) == 0) {
            printf("Le personnage %s est déjà sélectionné.\n", perso->nom);
            return;
        }
        courant = courant->suivant;
    }
    Personnage *nouveau = malloc(sizeof(Personnage));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur d'allocation de mémoire pour le combattant.\n");
        exit(EXIT_FAILURE);
    }
    *nouveau = *perso;  // Copier les données du personnage
    nouveau->suivant = combattants->tete;
    combattants->tete = nouveau;
    printf("Le personnage %s a été ajouté aux combattants.\n", perso->nom);
}

// Dés-équiper tous les accessoires des personnages d’une liste (après un combat)
void des_equiper_tous_accessoires(ListePersonnages *personnages, ListeAccessoires *accessoires) {
    if (!personnages || !accessoires) return;

    Personnage *current = personnages->tete;
    while (current) {
        des_equiper_accessoires(current, accessoires);
        current = current->suivant;
    }
}

// Sélectionner des combattants
void selectionner_combattants(ListePersonnages *disponibles, ListePersonnages *combattants, int nombre) {
    printf("Sélectionnez %d personnages pour le combat :\n", nombre);
    afficher_personnages(disponibles);

    for (int i = 0; i < nombre; i++) {
        char nom[30];
        printf("Entrez le nom du personnage %d : ", i + 1);
        scanf("%s", nom);

        Personnage *courant = disponibles->tete;
        while (courant) {
            if (strcmp(courant->nom, nom) == 0) {
                ajouter_combattant_unique(combattants, courant);
                break;
            }
            courant = courant->suivant;
        }
        if (!courant) {
            printf("Personnage introuvable. Réessayez.\n");
            i--;  // Répéter l'entrée
        }
    }
}

// Sélectionner des accessoires
void selectionner_accessoires(ListeAccessoires *disponibles, ListePersonnages *combattants) {
    printf("\n=== Sélection des Accessoires ===\n");
    Personnage *courant = combattants->tete;

    while (courant) {
        printf("\nAccessoires disponibles pour %s :\n", courant->nom);
        afficher_accessoires(disponibles);

        for (int i = 1; i <= 2; i++) {  // Deux accessoires par personnage
            printf("Sélectionnez l'accessoire %d pour %s : ", i, courant->nom);
            char nom[30];
            scanf("%s", nom);

            Accessoire *acc = disponibles->tete;
            while (acc) {
                if (strcmp(acc->nom, nom) == 0) {
                    if (i == 1) courant->accessoire1 = acc;
                    if (i == 2) courant->accessoire2 = acc;
                    printf("%s a été équipé à %s.\n", acc->nom, courant->nom);
                    break;
                }
                acc = acc->suivant;
            }
            if (!acc) {
                printf("Accessoire introuvable. Réessayez.\n");
                i--;  // Répéter l'entrée
            }
        }
        courant = courant->suivant;
    }
}

// Effet des accessoires en combat
void appliquer_bonus_accessoires(Personnage *perso) {
    if (perso->accessoire1 != NULL) {
        perso->classe.att += perso->accessoire1->attBonus;
        perso->classe.def += perso->accessoire1->defBonus;
        perso->HPmax += perso->accessoire1->HPBonus;
    }
    if (perso->accessoire2 != NULL) {
        perso->classe.att += perso->accessoire2->attBonus;
        perso->classe.def += perso->accessoire2->defBonus;
        perso->HPmax += perso->accessoire2->HPBonus;
    }
}

// Trouver accessoire
int trouver_accessoire(ListeAccessoires *liste, char *nom_accessoire, Accessoire **resultat) {
    Accessoire *courant = liste->tete;
    while (courant) {
        if (strcmp(courant->nom, nom_accessoire) == 0) {
            *resultat = courant; // Accessoire trouvé
            return 1;
        }
        courant = courant->suivant;
    }
    return 0; // Accessoire introuvable
}

// Obtenir un accessoire après un combat
void obtenir_accessoire_apres_combat(ListeAccessoires *liste) {
    Accessoire *nouvel_accessoire = creer_accessoire("Anneau_mystique", 2, 1, 5, 0, 3);
    ajouter_accessoire(liste, nouvel_accessoire);
    printf("Vous avez gagné un nouvel accessoire : %s !\n", nouvel_accessoire->nom);
}

// Sauvegarde partie
void sauvegarder_partie(ListePersonnages *personnages, int niveau, int argent) {
    FILE *fichier = fopen("sauvegarde.txt", "w");
    if (!fichier) {
        printf("Erreur : Impossible de sauvegarder.\n");
        return;
    }

    fprintf(fichier, "Niveau : %d\nArgent : %d\n", niveau, argent);
    Personnage *p = personnages->tete;
    while (p) {
        fprintf(fichier, "%s %s %d %d %d\n", p->nom, p->classe.nom, p->HP, p->HPmax, p->stress);
        p = p->suivant;
    }

    fclose(fichier);
    printf("Partie sauvegardée avec succès !\n");
}

// Charger partie 
void charger_partie(ListePersonnages *personnages, Classe *classes, int *niveau, int *argent) {
    FILE *fichier = fopen("sauvegarde.txt", "r");
    if (!fichier) {
        printf("Erreur : Aucun fichier de sauvegarde trouvé.\n");
        return;
    }

    if (fscanf(fichier, "Niveau : %d\nArgent : %d\n", niveau, argent) != 2) {
        printf("Erreur : Fichier de sauvegarde corrompu.\n");
        fclose(fichier);
        return;
    }

    char nom[30], classe_nom[20];
    int HP, HPmax, stress;

    while (fscanf(fichier, "%s %s %d %d %d\n", nom, classe_nom, &HP, &HPmax, &stress) == 5) {
        for (int i = 0; i < 4; i++) {
            if (strcmp(classes[i].nom, classe_nom) == 0) {
                Personnage *p = creer_personnage(nom, classes[i]);
                p->HP = HP;
                p->HPmax = HPmax;
                p->stress = stress;
                ajouter_personnage(personnages, p);
                break;
            }
        }
    }

    fclose(fichier);
    printf("Partie chargée avec succès !\n");
}

// Réduire le stress
void taverne(Personnage *perso) {
    int temps;
    printf("Combien de temps souhaitez-vous passer à la taverne ? (1-3) : ");
    scanf("%d", &temps);

    int reduction = temps * (rand() % 20 + 10); // Réduit entre 10 et 30 par heure
    perso->stress -= reduction;
    if (perso->stress < 0) perso->stress = 0;

    printf("En passant %d heure(s) à la taverne, %s a réduit son stress de %d points. Stress actuel : %d\n", 
           temps, perso->nom, reduction, perso->stress);
}

// Menu principal
int menu_principal() {
    printf("\n========== Menu Principal ==========\n");
    printf("1. Afficher les personnages\n");
    printf("2. Lancer un combat\n");
    printf("3. Sauvegarder la partie\n");
    printf("4. Charger une partie\n");
    printf("5. Acheter des accessoires\n");
    printf("6. Quitter\n");
    printf("7. Envoyer un personnage au sanitarium\n");
    printf("8. Envoyer un personnage à la taverne\n");
    printf("9. Soigner les personnages au sanitarium\n");
    printf("10. Réduire le stress des personnages à la taverne\n");

    printf("====================================\n");
    printf("Votre choix : ");

    int choix;
    if (scanf("%d", &choix) != 1) {
        while (getchar() != '\n'); // Nettoyer le buffer
        return -1; // Retourne une valeur par défaut si l'entrée est invalide
    }
    return choix;
}

// Libérer la mémoire des personnages
void liberer_personnages(ListePersonnages *liste) {
    Personnage *courant = liste->tete;
    while (courant) {
        Personnage *temp = courant;
        courant = courant->suivant;
        free(temp);
    }
    liste->tete = NULL;
}

// Libérer la mémoire des accessoires
void liberer_accessoires(ListeAccessoires *liste) {
    Accessoire *courant = liste->tete;
    while (courant) {
        Accessoire *temp = courant;
        courant = courant->suivant;
        free(temp);
    }
    liste->tete = NULL;
}

// Retirer les accessoires des combattants
void retirer_accessoires_combattants(ListePersonnages *combattants) {
    Personnage *courant = combattants->tete;
    while (courant) {
        des_equiper_accessoires(courant, NULL); // Appel à la fonction de déséquipement
        courant = courant->suivant;
    }
}

// Ajouter un personnage par niveau
void ajouter_personnage_niveau(ListePersonnages *personnages, int niveau, Classe *classes) {
    if (niveau == 2 && !personnage_existe(personnages, "Ariana")) {
        ajouter_personnage(personnages, creer_personnage("Ariana", classes[1])); // Vestale
        printf("Un nouveau personnage rejoint votre équipe : Ariana (Vestale) !\n");
    } else if (niveau == 4 && !personnage_existe(personnages, "Garm")) {
        ajouter_personnage(personnages, creer_personnage("Garm", classes[3])); // Maître chien
        printf("Un nouveau personnage rejoint votre équipe : Garm (Maître chien) !\n");
    
    } else if (niveau == 6  && !personnage_existe(personnages, "Bjorn")) {
        ajouter_personnage(personnages, creer_personnage("Bjorn", classes[2])); // Chasseur de primes
        printf("Un nouveau personnage rejoint votre équipe : Bjorn (Chasseur de primes) !\n");
    } else if (niveau == 8  && !personnage_existe(personnages, "Kara")) {
        ajouter_personnage(personnages, creer_personnage("Kara", classes[0])); // Furie
        printf("Un nouveau personnage rejoint votre équipe : Kara (Furie) !\n");
    }
}

// Roulotte pour acheter des accessoires
void roulotte(ListeAccessoires *liste, int *argent) {
    // Liste d'accessoires disponibles
    Accessoire *accessoire1 = creer_accessoire("Talisman antique", 3, 2, 10, 0, 5);
    Accessoire *accessoire2 = creer_accessoire("Anneau de force", 5, 1, 0, 0, 2);
    Accessoire *accessoire3 = creer_accessoire("Cape d'invisibilité", 0, 5, 5, 0, 3);

    // Ajouter les accessoires à la liste
    ajouter_accessoire(liste, accessoire1);
    ajouter_accessoire(liste, accessoire2);
    ajouter_accessoire(liste, accessoire3);

    // Afficher les accessoires disponibles
    printf("Bienvenue à la roulotte ! Vous avez %d pièces.\n", *argent);
    printf("Accessoires disponibles :\n");
    Accessoire *courant = liste->tete;
    int index = 1; // Pour numéroter les accessoires
    while (courant) {
        printf("%d. %s (Prix : %d pièces)\n", index, courant->nom, 50); // Exemple de prix fixe
        courant = courant->suivant;
        index++;
    }

    // Logique d'achat
    printf("Choisissez un accessoire à acheter (entrez le numéro) : ");
    int choix;
    scanf("%d", &choix);

    // Vérifier si le choix est valide
    if (choix < 1 || choix > index - 1) {
        printf("Choix invalide. Aucune action effectuée.\n");
        return;
    }

    // Réinitialiser courant pour accéder à l'accessoire choisi
    courant = liste->tete;
    for (int i = 1; i < choix; i++) {
        courant = courant->suivant; // Avancer jusqu'à l'accessoire choisi
    }

    // Vérifier si le joueur a assez d'argent
    int prix = 50; // Exemple de prix fixe
    if (*argent >= prix) {
        *argent -= prix; // Déduire le prix de l'argent du joueur
        printf("Vous avez acheté %s ! Il vous reste %d pièces.\n", courant->nom, *argent);
        // Ajouter l'accessoire à l'inventaire du joueur (à implémenter selon votre logique)
    } else {
        printf("Vous n'avez pas assez de pièces pour acheter cet accessoire.\n");
    }
}

// Fonction principale
int main() {
    srand(time(NULL)); // Initialiser la graine pour les nombres aléatoires

    // Initialisations principales
    Classe classes[4];
    init_classes(classes);

    ListePersonnages personnages_disponibles = {NULL};
    ListePersonnages combattants = {NULL};
    ListeAccessoires accessoires_disponibles = {NULL};
    Ennemi ennemis[10];
    init_ennemis(ennemis);

    // Ajout initial des personnages
    ajouter_personnage(&personnages_disponibles, creer_personnage("Boudicca", classes[0]));
    ajouter_personnage(&personnages_disponibles, creer_personnage("Junia", classes[1]));
    ajouter_personnage(&personnages_disponibles, creer_personnage("William", classes[3]));
    ajouter_personnage(&personnages_disponibles, creer_personnage("Tardif", classes[2]));

    // Ajout initial des accessoires
    ajouter_accessoire(&accessoires_disponibles, creer_accessoire("Pendentif_tranchant", 5, 1, 0, 0, 0));
    ajouter_accessoire(&accessoires_disponibles, creer_accessoire("Calice_de_jeunesse", 0, 3, 5, 0, 5));
    ajouter_accessoire(&accessoires_disponibles, creer_accessoire("Anneau_de_concentration", 2, 2, 0, 0, 3));
    ajouter_accessoire(&accessoires_disponibles, creer_accessoire("Manteau_solaire", 0, 5, 3, 0, 2));

    int niveau = 1;
    int argent = 100;

    while (niveau <= 10) {
        int choix = menu_principal();
        switch (choix) {
            case 1: // Afficher les personnages
                afficher_personnages(&personnages_disponibles);
                break;

            case 2: { // Lancer un combat
                printf("\n========== Combat Niveau %d ==========\n", niveau);
                Ennemi ennemi = ennemis[niveau - 1];
                printf("Vous affrontez %s (Niveau %d, HP : %d) !\n", ennemi.nom, ennemi.niveau, ennemi.HP);

                // Sélection des combattants
                int nb_combattants = 2; // Nombre de combattants pour ce combat
                selectionner_combattants(&personnages_disponibles, &combattants, nb_combattants);

                // Sélection des accessoires
                selectionner_accessoires(&accessoires_disponibles, &combattants);

                // Lancer le combat
                combat(&combattants, &ennemi);

                // Vérifier si tous les combattants sont morts
                if (!personnages_restants(&combattants)) {
                    printf("Tous vos combattants sont morts. Vous avez perdu ! Jeu terminé.\n");
                    liberer_personnages(&personnages_disponibles);
                    liberer_personnages(&combattants);
                    liberer_accessoires(&accessoires_disponibles);
                    return 0;
                }

                // Si l'ennemi est vaincu
                if (ennemi.HP <= 0) {
                    printf("Vous avez vaincu %s !\n", ennemi.nom);
                    obtenir_accessoire_apres_combat(&accessoires_disponibles);
                }

                // Retirer les effets des accessoires après le combat
                retirer_accessoires_combattants(&combattants);

                // Ajouter un personnage tous les 2 niveaux
                if (niveau % 2 == 0) {
                    ajouter_personnage_niveau(&personnages_disponibles, niveau, classes);
                }

                // Nettoyer les combattants après le combat
                liberer_personnages(&combattants);

                // Passer au niveau suivant
                niveau++;
                break; 
            }

            case 3: // Sauvegarder la partie
                sauvegarder_partie(&personnages_disponibles, niveau, argent);
                break;

            case 4: // Charger une partie
                charger_partie(&personnages_disponibles, classes, &niveau, &argent);
                break;

            case 5: // Acheter des accessoires
                roulotte(&accessoires_disponibles, &argent);
                break;

            case 6: // Quitter le jeu
                printf("Au revoir !\n");
                liberer_personnages(&personnages_disponibles);
                liberer_accessoires(&accessoires_disponibles);
                return 0;

            default: // Choix invalide
                printf("Choix invalide. Veuillez réessayer.\n");
        }
    }

    // Nettoyage final (au cas où la boucle se termine normalement)
    liberer_personnages(&personnages_disponibles);
    liberer_accessoires(&accessoires_disponibles);

    return 0;
}

