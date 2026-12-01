/*
 * fonctions.c  --  C'EST CE FICHIER QUE VOUS DEVEZ COMPLÉTER
 *
 * Projet "Le Donjon des Pointeurs" - ING1 Soutien Langage C
 *
 * Chaque fonction contient pour l'instant une "fausse" implémentation
 * (un bouchon) qui permet au projet de compiler. Remplacez chaque bloc
 * TODO par votre code, puis lancez les tests (programme "tests").
 *
 * Règles :
 *   - pas de tableau, pas de structure (on ne les a pas encore vus !) ;
 *   - ne modifiez ni jeu.h, ni main.c, ni tests.c ;
 *   - réutilisez vos propres fonctions dès que c'est possible.
 *
 * Le sujet détaillé (avec exemples et indices) est dans README.md.
 */

#include <stdio.h>
#include <stdlib.h>
#include "jeu.h"


/* =====================================================================
 * PARTIE 1 - Variables, casts, opérateur ternaire
 * ===================================================================== */

/*
 * Renvoie le plus grand des deux entiers a et b.
 * Contrainte : une seule ligne, avec l'opérateur ternaire  ? :
 */
int maximum(int a, int b)
{
    /* TODO */
    return 0;
}

/*
 * Renvoie valeur ramenée dans l'intervalle [min, max] :
 *   - min si valeur < min,
 *   - max si valeur > max,
 *   - valeur sinon.
 * Ex : borner(42, 0, 10) -> 10      borner(-3, 0, 10) -> 0
 */
int borner(int valeur, int min, int max)
{
    /* TODO */
    return 0;
}

/*
 * Renvoie le pourcentage que représente valeur par rapport à total.
 * Ex : pourcentage(1, 3) -> 33.333...     pourcentage(50, 200) -> 25.0
 * Si total <= 0, renvoie 0.0.
 * ATTENTION à la division entière : pensez au cast !
 */
double pourcentage(int valeur, int total)
{
    /* TODO */
    return 0.0;
}

/*
 * Simule un dé à "faces" faces : renvoie un entier aléatoire entre 1 et faces.
 * Si faces < 1, renvoie 0.
 * Indice : rand() % n  donne un entier entre 0 et n-1.
 */
int lancer_de(int faces)
{
    /* TODO */
    return 1;
}


/* =====================================================================
 * PARTIE 2 - Boucles
 * ===================================================================== */

/*
 * Affiche n fois le caractère c, puis un retour à la ligne.
 * Ex : afficher_ligne('=', 5)  affiche  =====
 */
void afficher_ligne(char c, int n)
{
    /* TODO */
}

/*
 * Calcule combien de cases de la barre de vie doivent être pleines :
 *     (pv / pv_max) * largeur   tronqué à l'entier inférieur.
 * - si pv_max <= 0, renvoie 0 ;
 * - pv est d'abord ramené entre 0 et pv_max (utilisez borner !).
 * Ex : nb_cases_pleines(50, 100, 20) -> 10    nb_cases_pleines(1, 3, 20) -> 6
 */
int nb_cases_pleines(int pv, int pv_max, int largeur)
{
    /* TODO */
    return 0;
}

/*
 * Affiche une barre de vie de LARGEUR_BARRE cases, suivie des PV :
 *     [##########----------] 50/100
 * '#' pour une case pleine, '-' pour une case vide, puis un retour à la ligne.
 * Utilisez nb_cases_pleines.
 */
void afficher_barre_vie(int pv, int pv_max)
{
    /* TODO */
    printf("%d/%d\n", pv, pv_max);
}

/*
 * Renvoie l'XP nécessaire pour passer du niveau "niveau" au suivant.
 *   - niveau 1 : 100
 *   - chaque niveau suivant demande 1.5 fois plus que le précédent,
 *     tronqué à l'entier (cast en int) À CHAQUE ÉTAPE.
 *   -> 100, 150, 225, 337, 505, ...
 * Si niveau < 1, renvoie 0.
 */
int xp_pour_niveau(int niveau)
{
    /* TODO */
    return 1000;
}

/*
 * Demande un entier au clavier tant qu'il n'est pas compris entre min et max.
 * Affiche  "Votre choix (min-max) : "  avant chaque saisie.
 * Pensez au cas où l'utilisateur tape des lettres (voir README).
 */
int saisir_entier(int min, int max)
{
    /* TODO */
    return min;
}


/* =====================================================================
 * PARTIE 3 - Conditions et switch
 * ===================================================================== */

/*
 * À partir d'un tirage entre 1 et 100, renvoie l'événement de la salle :
 *     1 à 50   -> EVT_COMBAT
 *    51 à 70   -> EVT_COFFRE
 *    71 à 85   -> EVT_FONTAINE
 *    86 à 100  -> EVT_MARCHAND
 *    autre     -> 0
 */
int type_evenement(int tirage)
{
    /* TODO */
    return 0;
}

/*
 * Transforme la touche tapée par le joueur en action, avec un switch :
 *    'a' ou 'A' -> 'a'  (attaquer)
 *    'd' ou 'D' -> 'd'  (défendre)
 *    'p' ou 'P' -> 'p'  (potion)
 *    'f' ou 'F' -> 'f'  (fuir)
 *    autre      -> '?'
 */
char normaliser_action(char c)
{
    /* TODO */
    return '?';
}

/*
 * Affiche le nom du monstre (SANS retour à la ligne), avec un switch :
 *    MONSTRE_RAT -> "Rat geant"     MONSTRE_GOBELIN -> "Gobelin"
 *    MONSTRE_SQUELETTE -> "Squelette"   MONSTRE_ORC -> "Orc"
 *    MONSTRE_DRAGON -> "DRAGON"     autre -> "Monstre inconnu"
 */
void afficher_monstre(int type)
{
    /* TODO */
    printf("monstre");
}


/* =====================================================================
 * PARTIE 4 - Pointeurs : passage par valeur / passage par adresse
 * ===================================================================== */

/*
 * Échange les valeurs des deux variables pointées par a et b.
 */
void echanger(int *a, int *b)
{
    /* TODO */
}

/*
 * Renvoie 1 si pv > 0, 0 sinon.
 */
int est_vivant(int pv)
{
    /* TODO */
    return 1;
}

/*
 * Calcule les dégâts d'une attaque :
 *     degats = attaque - defense / 2        (division entière)
 *     si critique est vrai : degats = degats * 1.5   (tronqué en int)
 *     les dégâts valent au minimum 1.
 */
int calculer_degats(int attaque, int defense, int critique)
{
    /* TODO */
    return 1;
}

/*
 * Retire "degats" points de vie à la variable pointée par pv.
 * Les PV ne descendent jamais sous 0. Des dégâts négatifs sont ignorés.
 */
void subir_degats(int *pv, int degats)
{
    /* TODO */
}

/*
 * Ajoute "soin" points de vie à la variable pointée par pv,
 * sans dépasser pv_max. Un soin négatif est ignoré.
 */
void soigner(int *pv, int pv_max, int soin)
{
    /* TODO */
}

/*
 * Si le joueur a au moins une potion : en retire une, soigne de SOIN_POTION
 * (utilisez soigner !) et renvoie 1.  Sinon ne change rien et renvoie 0.
 */
int boire_potion(int *pv, int pv_max, int *potions)
{
    /* TODO */
    return 0;
}

/*
 * Si le joueur a assez d'or (*or_joueur >= prix) : retire le prix,
 * augmente *quantite de 1 et renvoie 1.  Sinon ne change rien et renvoie 0.
 */
int acheter(int *or_joueur, int prix, int *quantite)
{
    /* TODO */
    return 0;
}

/*
 * Remplit *pv, *attaque et *defense avec les caractéristiques d'un monstre.
 *
 *   type               PV   ATT  DEF   (valeurs de base)
 *   MONSTRE_RAT        20    6    1
 *   MONSTRE_GOBELIN    30    8    2
 *   MONSTRE_SQUELETTE  40   10    4
 *   MONSTRE_ORC        60   12    6
 *   MONSTRE_DRAGON    100   15    6
 *
 * Chaque valeur de base est ensuite multipliée selon l'étage :
 *     valeur = base * (19 + etage) / 20       (calcul en entiers)
 * Un étage < 1 est traité comme l'étage 1.
 * Renvoie 1 si le type est connu, 0 sinon (et dans ce cas on ne modifie RIEN).
 */
int stats_monstre(int type, int etage, int *pv, int *attaque, int *defense)
{
    /* TODO */
    return 0;
}

/*
 * Ajoute "gain" points d'XP. Tant que l'XP atteint xp_pour_niveau(niveau) :
 *     - on retire ce coût de l'XP,
 *     - le niveau augmente de 1,
 *     - pv_max +10, attaque +2, defense +1.
 * Renvoie le nombre de niveaux gagnés. Un gain <= 0 ne change rien.
 */
int gagner_xp(int *xp, int *niveau, int gain,
              int *pv_max, int *attaque, int *defense)
{
    /* TODO */
    return 0;
}


/* =====================================================================
 * PARTIE 5 - Assemblage : le combat
 * ===================================================================== */

/*
 * Fait se dérouler un combat tour par tour contre un monstre.
 * Renvoie COMBAT_VICTOIRE, COMBAT_DEFAITE ou COMBAT_FUITE.
 * L'algorithme détaillé est dans le README (Partie 5).
 */
int combat(int type_monstre, int etage,
           int *pv, int pv_max, int attaque, int defense, int *potions)
{
    /* TODO */
    printf("  (combat() n'est pas encore codee : victoire automatique)\n");
    return COMBAT_VICTOIRE;
}
