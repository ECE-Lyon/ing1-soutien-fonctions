/*
 * jeu.h  --  FICHIER FOURNI, NE PAS MODIFIER
 *
 * Prototypes de toutes les fonctions que vous devez coder dans fonctions.c
 * + quelques constantes utilisées par le jeu.
 */

#ifndef JEU_H
#define JEU_H

/* ---------- Constantes du jeu ---------- */

#define NB_ETAGES        10   /* le boss est au dernier étage            */
#define SOIN_POTION      30   /* PV rendus par une potion                */
#define PRIX_POTION      15   /* prix d'une potion chez le marchand      */
#define LARGEUR_BARRE    20   /* largeur de la barre de vie à l'écran    */

/* Types de monstres (utilisés dans stats_monstre et afficher_monstre) */
#define MONSTRE_RAT       1
#define MONSTRE_GOBELIN   2
#define MONSTRE_SQUELETTE 3
#define MONSTRE_ORC       4
#define MONSTRE_DRAGON    5   /* le boss final */

/* Types d'événements (renvoyés par type_evenement) */
#define EVT_COMBAT    1
#define EVT_COFFRE    2
#define EVT_FONTAINE  3
#define EVT_MARCHAND  4

/* Résultats d'un combat (renvoyés par combat) */
#define COMBAT_DEFAITE  0
#define COMBAT_VICTOIRE 1
#define COMBAT_FUITE    2


/* =====================================================================
 * PARTIE 1 - Variables, casts, opérateur ternaire
 * ===================================================================== */
int    maximum(int a, int b);
int    borner(int valeur, int min, int max);
double pourcentage(int valeur, int total);
int    lancer_de(int faces);

/* =====================================================================
 * PARTIE 2 - Boucles
 * ===================================================================== */
void afficher_ligne(char c, int n);
int  nb_cases_pleines(int pv, int pv_max, int largeur);
void afficher_barre_vie(int pv, int pv_max);
int  xp_pour_niveau(int niveau);
int  saisir_entier(int min, int max);

/* =====================================================================
 * PARTIE 3 - Conditions et switch
 * ===================================================================== */
int  type_evenement(int tirage);
char normaliser_action(char c);
void afficher_monstre(int type);

/* =====================================================================
 * PARTIE 4 - Pointeurs : passage par valeur / passage par adresse
 * ===================================================================== */
void echanger(int *a, int *b);
int  est_vivant(int pv);
int  calculer_degats(int attaque, int defense, int critique);
void subir_degats(int *pv, int degats);
void soigner(int *pv, int pv_max, int soin);
int  boire_potion(int *pv, int pv_max, int *potions);
int  acheter(int *or_joueur, int prix, int *quantite);
int  stats_monstre(int type, int etage, int *pv, int *attaque, int *defense);
int  gagner_xp(int *xp, int *niveau, int gain,
               int *pv_max, int *attaque, int *defense);

/* =====================================================================
 * PARTIE 5 - Assemblage : le combat
 * ===================================================================== */
int combat(int type_monstre, int etage,
           int *pv, int pv_max, int attaque, int defense, int *potions);

#endif
