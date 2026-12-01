/*
 * tests.c  --  FICHIER FOURNI, NE PAS MODIFIER
 *
 * Tests automatiques des fonctions de fonctions.c.
 * Lancez ce programme après chaque fonction codée : il vous dit
 * ce qui marche [OK] et ce qui ne marche pas encore [KO].
 *
 * Les fonctions qui affichent ou lisent au clavier (afficher_ligne,
 * afficher_barre_vie, saisir_entier, afficher_monstre, combat) ne sont pas
 * testées ici : testez-les en jouant !
 */

#include <stdio.h>
#include <stdlib.h>
#include "../src/jeu.h"

static int total_ok = 0;
static int total_tests = 0;
static int fonctions_ok = 0;
static int fonctions_total = 0;
static int erreurs_fonction = 0;

static void debut(const char *nom)
{
    erreurs_fonction = 0;
    fonctions_total++;
    printf("%-20s ", nom);
}

static void fin(void)
{
    if (erreurs_fonction == 0) {
        fonctions_ok++;
        printf("[OK]\n");
    } else {
        printf("       --> %d erreur(s)\n", erreurs_fonction);
    }
}

/* Vérifie une condition ; affiche le message si elle est fausse */
#define VERIFIE(cond, ...)                                  \
    do {                                                    \
        total_tests++;                                      \
        if (cond) {                                         \
            total_ok++;                                     \
        } else {                                            \
            if (erreurs_fonction == 0) printf("[KO]\n");    \
            erreurs_fonction++;                             \
            printf("   - ");                                \
            printf(__VA_ARGS__);                            \
            printf("\n");                                   \
        }                                                   \
    } while (0)

#define PROCHE(x, y) ((x) - (y) < 0.01 && (y) - (x) < 0.01)


/* =================================================================== */

static void test_partie1(void)
{
    int i, r, vu1 = 0, vu6 = 0, hors = 0;
    double p;

    printf("\n--- PARTIE 1 : variables, casts, ternaire ---\n");

    debut("maximum");
    VERIFIE(maximum(3, 7) == 7,   "maximum(3, 7) renvoie %d au lieu de 7", maximum(3, 7));
    VERIFIE(maximum(9, 2) == 9,   "maximum(9, 2) renvoie %d au lieu de 9", maximum(9, 2));
    VERIFIE(maximum(-4, -8) == -4, "maximum(-4, -8) renvoie %d au lieu de -4", maximum(-4, -8));
    VERIFIE(maximum(5, 5) == 5,   "maximum(5, 5) renvoie %d au lieu de 5", maximum(5, 5));
    fin();

    debut("borner");
    VERIFIE(borner(5, 0, 10) == 5,    "borner(5, 0, 10) renvoie %d au lieu de 5", borner(5, 0, 10));
    VERIFIE(borner(-3, 0, 10) == 0,   "borner(-3, 0, 10) renvoie %d au lieu de 0", borner(-3, 0, 10));
    VERIFIE(borner(42, 0, 10) == 10,  "borner(42, 0, 10) renvoie %d au lieu de 10", borner(42, 0, 10));
    VERIFIE(borner(10, 0, 10) == 10,  "borner(10, 0, 10) renvoie %d au lieu de 10", borner(10, 0, 10));
    VERIFIE(borner(1, 2, 4) == 2,     "borner(1, 2, 4) renvoie %d au lieu de 2", borner(1, 2, 4));
    fin();

    debut("pourcentage");
    p = pourcentage(50, 200);
    VERIFIE(PROCHE(p, 25.0), "pourcentage(50, 200) renvoie %.2f au lieu de 25.00", p);
    p = pourcentage(1, 3);
    VERIFIE(PROCHE(p, 33.33),
            "pourcentage(1, 3) renvoie %.2f au lieu de 33.33 (division entiere ? cast oublie ?)", p);
    p = pourcentage(7, 7);
    VERIFIE(PROCHE(p, 100.0), "pourcentage(7, 7) renvoie %.2f au lieu de 100.00", p);
    p = pourcentage(5, 0);
    VERIFIE(PROCHE(p, 0.0), "pourcentage(5, 0) renvoie %.2f au lieu de 0.00 (total nul)", p);
    fin();

    debut("lancer_de");
    for (i = 0; i < 2000; i++) {
        r = lancer_de(6);
        if (r < 1 || r > 6) hors++;
        if (r == 1) vu1 = 1;
        if (r == 6) vu6 = 1;
    }
    VERIFIE(hors == 0, "lancer_de(6) a renvoye %d valeur(s) hors de [1, 6] sur 2000 lancers", hors);
    VERIFIE(vu1 && vu6, "lancer_de(6) ne renvoie jamais 1 ou jamais 6 (oubli du +1 ?)");
    VERIFIE(lancer_de(1) == 1,  "lancer_de(1) renvoie %d au lieu de 1", lancer_de(1));
    VERIFIE(lancer_de(0) == 0,  "lancer_de(0) renvoie %d au lieu de 0", lancer_de(0));
    VERIFIE(lancer_de(-5) == 0, "lancer_de(-5) renvoie %d au lieu de 0", lancer_de(-5));
    fin();
}

/* =================================================================== */

static void test_partie2(void)
{
    printf("\n--- PARTIE 2 : boucles ---\n");

    debut("nb_cases_pleines");
    VERIFIE(nb_cases_pleines(50, 100, 20) == 10,
            "nb_cases_pleines(50, 100, 20) renvoie %d au lieu de 10", nb_cases_pleines(50, 100, 20));
    VERIFIE(nb_cases_pleines(100, 100, 20) == 20,
            "nb_cases_pleines(100, 100, 20) renvoie %d au lieu de 20", nb_cases_pleines(100, 100, 20));
    VERIFIE(nb_cases_pleines(1, 3, 20) == 6,
            "nb_cases_pleines(1, 3, 20) renvoie %d au lieu de 6 (division entiere ?)", nb_cases_pleines(1, 3, 20));
    VERIFIE(nb_cases_pleines(25, 100, 10) == 2,
            "nb_cases_pleines(25, 100, 10) renvoie %d au lieu de 2", nb_cases_pleines(25, 100, 10));
    VERIFIE(nb_cases_pleines(0, 100, 20) == 0,
            "nb_cases_pleines(0, 100, 20) renvoie %d au lieu de 0", nb_cases_pleines(0, 100, 20));
    VERIFIE(nb_cases_pleines(150, 100, 20) == 20,
            "nb_cases_pleines(150, 100, 20) renvoie %d au lieu de 20 (pv > pv_max)", nb_cases_pleines(150, 100, 20));
    VERIFIE(nb_cases_pleines(-10, 100, 20) == 0,
            "nb_cases_pleines(-10, 100, 20) renvoie %d au lieu de 0 (pv negatifs)", nb_cases_pleines(-10, 100, 20));
    VERIFIE(nb_cases_pleines(10, 0, 20) == 0,
            "nb_cases_pleines(10, 0, 20) renvoie %d au lieu de 0 (pv_max nul)", nb_cases_pleines(10, 0, 20));
    fin();

    debut("xp_pour_niveau");
    VERIFIE(xp_pour_niveau(1) == 100, "xp_pour_niveau(1) renvoie %d au lieu de 100", xp_pour_niveau(1));
    VERIFIE(xp_pour_niveau(2) == 150, "xp_pour_niveau(2) renvoie %d au lieu de 150", xp_pour_niveau(2));
    VERIFIE(xp_pour_niveau(3) == 225, "xp_pour_niveau(3) renvoie %d au lieu de 225", xp_pour_niveau(3));
    VERIFIE(xp_pour_niveau(4) == 337, "xp_pour_niveau(4) renvoie %d au lieu de 337", xp_pour_niveau(4));
    VERIFIE(xp_pour_niveau(5) == 505,
            "xp_pour_niveau(5) renvoie %d au lieu de 505 (il faut tronquer a CHAQUE tour)", xp_pour_niveau(5));
    VERIFIE(xp_pour_niveau(0) == 0, "xp_pour_niveau(0) renvoie %d au lieu de 0", xp_pour_niveau(0));
    fin();
}

/* =================================================================== */

static void test_partie3(void)
{
    printf("\n--- PARTIE 3 : conditions et switch ---\n");

    debut("type_evenement");
    VERIFIE(type_evenement(1) == EVT_COMBAT,    "type_evenement(1) devrait renvoyer EVT_COMBAT");
    VERIFIE(type_evenement(50) == EVT_COMBAT,   "type_evenement(50) devrait renvoyer EVT_COMBAT");
    VERIFIE(type_evenement(51) == EVT_COFFRE,   "type_evenement(51) devrait renvoyer EVT_COFFRE");
    VERIFIE(type_evenement(70) == EVT_COFFRE,   "type_evenement(70) devrait renvoyer EVT_COFFRE");
    VERIFIE(type_evenement(71) == EVT_FONTAINE, "type_evenement(71) devrait renvoyer EVT_FONTAINE");
    VERIFIE(type_evenement(85) == EVT_FONTAINE, "type_evenement(85) devrait renvoyer EVT_FONTAINE");
    VERIFIE(type_evenement(86) == EVT_MARCHAND, "type_evenement(86) devrait renvoyer EVT_MARCHAND");
    VERIFIE(type_evenement(100) == EVT_MARCHAND, "type_evenement(100) devrait renvoyer EVT_MARCHAND");
    VERIFIE(type_evenement(0) == 0,   "type_evenement(0) devrait renvoyer 0 (tirage invalide)");
    VERIFIE(type_evenement(101) == 0, "type_evenement(101) devrait renvoyer 0 (tirage invalide)");
    fin();

    debut("normaliser_action");
    VERIFIE(normaliser_action('a') == 'a', "normaliser_action('a') devrait renvoyer 'a'");
    VERIFIE(normaliser_action('A') == 'a', "normaliser_action('A') devrait renvoyer 'a'");
    VERIFIE(normaliser_action('D') == 'd', "normaliser_action('D') devrait renvoyer 'd'");
    VERIFIE(normaliser_action('d') == 'd', "normaliser_action('d') devrait renvoyer 'd'");
    VERIFIE(normaliser_action('p') == 'p', "normaliser_action('p') devrait renvoyer 'p'");
    VERIFIE(normaliser_action('P') == 'p', "normaliser_action('P') devrait renvoyer 'p'");
    VERIFIE(normaliser_action('F') == 'f', "normaliser_action('F') devrait renvoyer 'f'");
    VERIFIE(normaliser_action('x') == '?', "normaliser_action('x') devrait renvoyer '?'");
    VERIFIE(normaliser_action('1') == '?', "normaliser_action('1') devrait renvoyer '?'");
    fin();
}

/* =================================================================== */

static void test_partie4(void)
{
    int a, b, pv, potions, or_j, quantite, r;
    int pv_m, att_m, def_m;
    int xp, niveau, pv_max, att, def;

    printf("\n--- PARTIE 4 : pointeurs ---\n");

    debut("echanger");
    a = 3; b = 8;
    echanger(&a, &b);
    VERIFIE(a == 8 && b == 3, "apres echanger(&a, &b) avec a=3, b=8 : a=%d, b=%d (attendu a=8, b=3)", a, b);
    a = -1; b = -1;
    echanger(&a, &b);
    VERIFIE(a == -1 && b == -1, "echanger avec deux valeurs egales doit les laisser identiques");
    fin();

    debut("est_vivant");
    VERIFIE(est_vivant(10) == 1, "est_vivant(10) renvoie %d au lieu de 1", est_vivant(10));
    VERIFIE(est_vivant(1) == 1,  "est_vivant(1) renvoie %d au lieu de 1", est_vivant(1));
    VERIFIE(est_vivant(0) == 0,  "est_vivant(0) renvoie %d au lieu de 0", est_vivant(0));
    VERIFIE(est_vivant(-7) == 0, "est_vivant(-7) renvoie %d au lieu de 0", est_vivant(-7));
    fin();

    debut("calculer_degats");
    VERIFIE(calculer_degats(10, 4, 0) == 8,
            "calculer_degats(10, 4, 0) renvoie %d au lieu de 8", calculer_degats(10, 4, 0));
    VERIFIE(calculer_degats(10, 5, 0) == 8,
            "calculer_degats(10, 5, 0) renvoie %d au lieu de 8 (5/2 = 2 en entiers)", calculer_degats(10, 5, 0));
    VERIFIE(calculer_degats(10, 4, 1) == 12,
            "calculer_degats(10, 4, 1) renvoie %d au lieu de 12 (critique)", calculer_degats(10, 4, 1));
    VERIFIE(calculer_degats(9, 0, 1) == 13,
            "calculer_degats(9, 0, 1) renvoie %d au lieu de 13 (13.5 tronque)", calculer_degats(9, 0, 1));
    VERIFIE(calculer_degats(5, 20, 0) == 1,
            "calculer_degats(5, 20, 0) renvoie %d au lieu de 1 (minimum 1)", calculer_degats(5, 20, 0));
    VERIFIE(calculer_degats(3, 10, 1) == 1,
            "calculer_degats(3, 10, 1) renvoie %d au lieu de 1 (minimum 1)", calculer_degats(3, 10, 1));
    fin();

    debut("subir_degats");
    pv = 50; subir_degats(&pv, 20);
    VERIFIE(pv == 30, "pv=50, subir_degats(&pv, 20) -> pv vaut %d au lieu de 30", pv);
    pv = 10; subir_degats(&pv, 25);
    VERIFIE(pv == 0, "pv=10, subir_degats(&pv, 25) -> pv vaut %d au lieu de 0 (jamais negatif)", pv);
    pv = 40; subir_degats(&pv, -5);
    VERIFIE(pv == 40, "pv=40, subir_degats(&pv, -5) -> pv vaut %d au lieu de 40 (degats negatifs ignores)", pv);
    fin();

    debut("soigner");
    pv = 50; soigner(&pv, 100, 30);
    VERIFIE(pv == 80, "pv=50, soigner(&pv, 100, 30) -> pv vaut %d au lieu de 80", pv);
    pv = 90; soigner(&pv, 100, 30);
    VERIFIE(pv == 100, "pv=90, soigner(&pv, 100, 30) -> pv vaut %d au lieu de 100 (plafond)", pv);
    pv = 50; soigner(&pv, 100, -10);
    VERIFIE(pv == 50, "pv=50, soigner(&pv, 100, -10) -> pv vaut %d au lieu de 50 (soin negatif ignore)", pv);
    fin();

    debut("boire_potion");
    pv = 40; potions = 2;
    r = boire_potion(&pv, 100, &potions);
    VERIFIE(r == 1, "boire_potion avec 2 potions renvoie %d au lieu de 1", r);
    VERIFIE(pv == 40 + SOIN_POTION, "boire_potion : pv vaut %d au lieu de %d", pv, 40 + SOIN_POTION);
    VERIFIE(potions == 1, "boire_potion : il reste %d potion(s) au lieu de 1 ((*potions)-- ?)", potions);
    pv = 95; potions = 1;
    boire_potion(&pv, 100, &potions);
    VERIFIE(pv == 100 && potions == 0, "pv=95, 1 potion : pv=%d potions=%d (attendu 100 et 0)", pv, potions);
    pv = 20; potions = 0;
    r = boire_potion(&pv, 100, &potions);
    VERIFIE(r == 0 && pv == 20 && potions == 0,
            "sans potion : renvoie %d, pv=%d, potions=%d (attendu 0, 20, 0)", r, pv, potions);
    fin();

    debut("acheter");
    or_j = 50; quantite = 1;
    r = acheter(&or_j, 15, &quantite);
    VERIFIE(r == 1 && or_j == 35 && quantite == 2,
            "or=50, prix=15, qte=1 : renvoie %d, or=%d, qte=%d (attendu 1, 35, 2)", r, or_j, quantite);
    or_j = 15; quantite = 0;
    r = acheter(&or_j, 15, &quantite);
    VERIFIE(r == 1 && or_j == 0 && quantite == 1,
            "or=15, prix=15 : renvoie %d, or=%d, qte=%d (attendu 1, 0, 1)", r, or_j, quantite);
    or_j = 10; quantite = 3;
    r = acheter(&or_j, 15, &quantite);
    VERIFIE(r == 0 && or_j == 10 && quantite == 3,
            "or=10, prix=15 : renvoie %d, or=%d, qte=%d (attendu 0, 10, 3)", r, or_j, quantite);
    fin();

    debut("stats_monstre");
    pv_m = att_m = def_m = -1;
    r = stats_monstre(MONSTRE_GOBELIN, 1, &pv_m, &att_m, &def_m);
    VERIFIE(r == 1 && pv_m == 30 && att_m == 8 && def_m == 2,
            "gobelin etage 1 : renvoie %d, pv=%d att=%d def=%d (attendu 1, 30, 8, 2)", r, pv_m, att_m, def_m);
    r = stats_monstre(MONSTRE_ORC, 5, &pv_m, &att_m, &def_m);
    VERIFIE(r == 1 && pv_m == 72 && att_m == 14 && def_m == 7,
            "orc etage 5 : renvoie %d, pv=%d att=%d def=%d (attendu 1, 72, 14, 7)", r, pv_m, att_m, def_m);
    r = stats_monstre(MONSTRE_DRAGON, 10, &pv_m, &att_m, &def_m);
    VERIFIE(r == 1 && pv_m == 145 && att_m == 21 && def_m == 8,
            "dragon etage 10 : renvoie %d, pv=%d att=%d def=%d (attendu 1, 145, 21, 8)", r, pv_m, att_m, def_m);
    r = stats_monstre(MONSTRE_RAT, 0, &pv_m, &att_m, &def_m);
    VERIFIE(r == 1 && pv_m == 20 && att_m == 6 && def_m == 1,
            "rat etage 0 (traite comme 1) : renvoie %d, pv=%d att=%d def=%d (attendu 1, 20, 6, 1)",
            r, pv_m, att_m, def_m);
    pv_m = att_m = def_m = 77;
    r = stats_monstre(99, 3, &pv_m, &att_m, &def_m);
    VERIFIE(r == 0 && pv_m == 77 && att_m == 77 && def_m == 77,
            "type inconnu : doit renvoyer 0 SANS modifier les variables (renvoie %d, pv=%d)", r, pv_m);
    fin();

    debut("gagner_xp");
    xp = 0; niveau = 1; pv_max = 100; att = 10; def = 5;
    r = gagner_xp(&xp, &niveau, 50, &pv_max, &att, &def);
    VERIFIE(r == 0 && xp == 50 && niveau == 1 && pv_max == 100,
            "xp=0 niv=1 gain=50 : renvoie %d, xp=%d niv=%d (attendu 0, 50, 1)", r, xp, niveau);
    xp = 80; niveau = 1;
    r = gagner_xp(&xp, &niveau, 30, &pv_max, &att, &def);
    VERIFIE(r == 1 && xp == 10 && niveau == 2 && pv_max == 110 && att == 12 && def == 6,
            "xp=80 niv=1 gain=30 : renvoie %d, xp=%d niv=%d pv_max=%d att=%d def=%d "
            "(attendu 1, 10, 2, 110, 12, 6)", r, xp, niveau, pv_max, att, def);
    xp = 0; niveau = 1; pv_max = 100; att = 10; def = 5;
    r = gagner_xp(&xp, &niveau, 300, &pv_max, &att, &def);
    VERIFIE(r == 2 && xp == 50 && niveau == 3 && pv_max == 120 && att == 14 && def == 7,
            "xp=0 niv=1 gain=300 : renvoie %d, xp=%d niv=%d pv_max=%d att=%d def=%d "
            "(attendu 2, 50, 3, 120, 14, 7) -> une boucle while ?", r, xp, niveau, pv_max, att, def);
    xp = 20; niveau = 2;
    r = gagner_xp(&xp, &niveau, -40, &pv_max, &att, &def);
    VERIFIE(r == 0 && xp == 20 && niveau == 2,
            "gain negatif : renvoie %d, xp=%d (attendu 0, 20 : rien ne change)", r, xp);
    fin();
}

/* =================================================================== */

int main(void)
{
    srand(12345);

    printf("==================================================\n");
    printf("   TESTS AUTOMATIQUES - Le Donjon des Pointeurs\n");
    printf("==================================================\n");

    test_partie1();
    test_partie2();
    test_partie3();
    test_partie4();

    printf("\n==================================================\n");
    printf("  Fonctions validees : %d / %d\n", fonctions_ok, fonctions_total);
    printf("  Verifications      : %d / %d\n", total_ok, total_tests);
    if (fonctions_ok == fonctions_total) {
        printf("  Bravo ! Il ne reste plus qu'a coder combat() et jouer.\n");
    }
    printf("==================================================\n");

    return (fonctions_ok == fonctions_total) ? 0 : 1;
}
