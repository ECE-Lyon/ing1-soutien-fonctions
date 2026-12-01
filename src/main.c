/*
 * main.c  --  FICHIER FOURNI, NE PAS MODIFIER
 *
 * Boucle principale du jeu "Le Donjon des Pointeurs".
 * Ce fichier utilise les fonctions que VOUS codez dans fonctions.c.
 *
 * Remarquez qu'on n'utilise ni tableau ni structure : l'état du héros est
 * stocké dans des variables simples, et on passe leur ADRESSE aux fonctions
 * qui doivent les modifier.
 *
 * Astuce : ./jeu 42  lance une partie avec la graine aléatoire 42
 *          (toujours la même partie : pratique pour déboguer).
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "jeu.h"

#define SALLES_PAR_ETAGE 3

int main(int argc, char *argv[])
{
    /* ----- État du héros : de simples variables ----- */
    int pv = 100, pv_max = 100;
    int attaque = 10, defense = 5;
    int or_joueur = 20, potions = 2;
    int niveau = 1, xp = 0;

    int etage, salle, tirage, evenement, type, resultat;
    int pv_m, att_m, def_m;            /* stats d'un monstre (pour calculer l'XP) */
    int gain, gain_xp, niveaux, choix, difficulte;
    int monstres_vaincus = 0;
    int partie_finie = 0, victoire = 0;

    if (argc > 1) {
        srand((unsigned int)atoi(argv[1]));
    } else {
        srand((unsigned int)time(NULL));
    }

    /* ----- Écran titre ----- */
    afficher_ligne('=', 50);
    printf("          LE DONJON DES POINTEURS\n");
    afficher_ligne('=', 50);
    printf("Descendez les %d etages du donjon et terrassez\n", NB_ETAGES);
    printf("le dragon qui garde le tresor !\n\n");

    printf("Difficulte : 1 = Facile   2 = Normal   3 = Difficile\n");
    difficulte = saisir_entier(1, 3);
    switch (difficulte) {
        case 1:  potions = 4; or_joueur = 40; break;
        case 3:  potions = 0; or_joueur = 0;  pv = pv_max = 80; break;
        default: break;                       /* Normal : on garde les valeurs */
    }

    /* ----- Les étages ----- */
    for (etage = 1; etage <= NB_ETAGES && !partie_finie; etage++) {
        printf("\n");
        afficher_ligne('-', 50);
        printf("  ETAGE %d / %d   (exploration : %.0f %%)\n",
               etage, NB_ETAGES, pourcentage(etage - 1, NB_ETAGES));
        printf("  Niveau %d  |  XP %d/%d  |  Or %d  |  Potions %d\n",
               niveau, xp, xp_pour_niveau(niveau), or_joueur, potions);
        printf("  ATT %d  DEF %d  PV ", attaque, defense);
        afficher_barre_vie(pv, pv_max);
        afficher_ligne('-', 50);

        /* ===== Dernier étage : le boss ===== */
        if (etage == NB_ETAGES) {
            printf("\nVous trouvez un feu de camp et reprenez toutes vos forces.\n");
            soigner(&pv, pv_max, pv_max);
            printf("\nLe sol tremble... Le DRAGON se reveille !\n");
            resultat = combat(MONSTRE_DRAGON, etage, &pv, pv_max,
                              attaque, defense, &potions);
            if (resultat == COMBAT_VICTOIRE && est_vivant(pv)) {
                victoire = 1;
            }
            partie_finie = 1;
            break;
        }

        /* ===== Étages normaux : plusieurs salles ===== */
        for (salle = 1; salle <= SALLES_PAR_ETAGE && !partie_finie; salle++) {
            printf("\n>> Salle %d-%d : ", etage, salle);
            tirage = lancer_de(100);
            evenement = type_evenement(tirage);

            switch (evenement) {
                case EVT_COMBAT:
                    /* plus on descend, plus les monstres sont dangereux */
                    type = lancer_de(borner(1 + etage / 2, 2, 4));
                    printf("un ");
                    afficher_monstre(type);
                    printf(" surgit !\n");

                    resultat = combat(type, etage, &pv, pv_max,
                                      attaque, defense, &potions);

                    if (resultat == COMBAT_DEFAITE || !est_vivant(pv)) {
                        partie_finie = 1;
                    } else if (resultat == COMBAT_VICTOIRE) {
                        monstres_vaincus++;
                        /* l'XP gagnée dépend de la résistance du monstre */
                        if (stats_monstre(type, etage, &pv_m, &att_m, &def_m)) {
                            gain_xp = pv_m + 10;
                        } else {
                            gain_xp = 10;
                        }
                        gain = lancer_de(6) + etage;
                        or_joueur += gain;
                        printf("  Victoire ! +%d XP, +%d pieces d'or.\n", gain_xp, gain);

                        niveaux = gagner_xp(&xp, &niveau, gain_xp,
                                            &pv_max, &attaque, &defense);
                        if (niveaux > 0) {
                            printf("  *** NIVEAU %d ! ATT %d, DEF %d, PV max %d ***\n",
                                   niveau, attaque, defense, pv_max);
                            soigner(&pv, pv_max, pv_max);   /* soin complet */
                        }
                    }
                    break;

                case EVT_COFFRE:
                    printf("un coffre !\n");
                    if (lancer_de(100) <= 15) {
                        printf("  Il est maudit ! Votre attaque et votre defense"
                               " sont inversees.\n");
                        echanger(&attaque, &defense);
                        printf("  ATT %d  DEF %d\n", attaque, defense);
                    } else {
                        gain = lancer_de(10) + 2 * etage;
                        or_joueur += gain;
                        printf("  Vous trouvez %d pieces d'or (total : %d).\n",
                               gain, or_joueur);
                    }
                    break;

                case EVT_FONTAINE:
                    printf("une fontaine magique.\n");
                    gain = 20 + lancer_de(20);
                    soigner(&pv, pv_max, gain);
                    printf("  Vous buvez et recuperez des forces. PV ");
                    afficher_barre_vie(pv, pv_max);
                    break;

                case EVT_MARCHAND:
                    printf("un marchand ambulant.\n");
                    do {
                        printf("  Or : %d | Potions : %d | ATT %d | DEF %d\n",
                               or_joueur, potions, attaque, defense);
                        printf("  1 = Potion (%d or)   2 = Pierre a aiguiser +1 ATT (25 or)\n",
                               PRIX_POTION);
                        printf("  3 = Bouclier renforce +1 DEF (25 or)   0 = Partir\n  ");
                        choix = saisir_entier(0, 3);
                        switch (choix) {
                            case 1: resultat = acheter(&or_joueur, PRIX_POTION, &potions); break;
                            case 2: resultat = acheter(&or_joueur, 25, &attaque);          break;
                            case 3: resultat = acheter(&or_joueur, 25, &defense);          break;
                            default: resultat = 1;                                         break;
                        }
                        if (!resultat) {
                            printf("  \"Pas assez d'or, l'ami !\"\n");
                        }
                    } while (choix != 0);
                    break;

                default:
                    printf("une salle vide. Rien a signaler.\n");
                    break;
            }
        }
    }

    /* ----- Fin de partie ----- */
    printf("\n");
    afficher_ligne('=', 50);
    if (victoire) {
        printf("  VICTOIRE ! Le dragon est vaincu, le tresor est a vous !\n");
    } else {
        printf("  GAME OVER... Vous etes tombe a l'etage %d.\n",
               borner(etage, 1, NB_ETAGES));
    }
    printf("  Niveau atteint : %d   Monstres vaincus : %d   Or : %d\n",
           niveau, monstres_vaincus, or_joueur);
    printf("  Score : %d\n",
           or_joueur + 100 * niveau + 50 * monstres_vaincus + (victoire ? 1000 : 0));
    afficher_ligne('=', 50);

    return 0;
}
