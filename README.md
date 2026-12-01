# 🐉 Le Donjon des Pointeurs

> 📚 Ce dépôt contient deux projets de révision :
> - **Projet 1 — Le Donjon des Pointeurs** (ce dossier) : variables, casts, tests, boucles, pointeurs.
> - **Projet 2 — [Touché-Coulé](bataille-navale/)** (dossier `bataille-navale/`) : structures, tableaux, puis chaînes de caractères et aléatoire.

**ING1 — Soutien Langage C — Projet de révision « fonctions »**

Vous allez coder, fonction par fonction, un petit jeu de rôle en mode console.
Votre héros descend les 10 étages d'un donjon : combats contre des monstres, coffres, fontaines, marchand… et un dragon au dernier étage.

Le programme principal (`main.c`) est **déjà écrit**. Il appelle des fonctions qui, elles, sont **vides** : c'est à vous de les écrire dans `fonctions.c`. À chaque fonction terminée, le jeu devient un peu plus complet, et à la fin… vous pouvez jouer !

> **Notions révisées :** variables, casts, opérateur ternaire, `if` / `else`, `switch`, boucles `for` / `while` / `do…while`, pointeurs, passage par valeur et par adresse.
>
> **Interdit :** les tableaux et les structures (on ne les a pas encore vus). Vous verrez qu'on peut s'en passer !

---

## Sommaire

1. [Organisation du projet](#1-organisation-du-projet)
2. [Compiler et lancer](#2-compiler-et-lancer)
3. [Méthode de travail](#3-méthode-de-travail)
4. [Partie 1 — Variables, casts, ternaire](#partie-1--variables-casts-ternaire)
5. [Partie 2 — Boucles](#partie-2--boucles)
6. [Partie 3 — Conditions et switch](#partie-3--conditions-et-switch)
7. [Partie 4 — Pointeurs](#partie-4--pointeurs--passage-par-valeur--passage-par-adresse)
8. [Partie 5 — Le combat](#partie-5--assemblage--le-combat)
9. [Questions de compréhension](#questions-de-compréhension)
10. [Bonus](#bonus)

---

## 1. Organisation du projet

```
ing1-soutien-fonctions/
├── README.md          ← ce sujet
├── CMakeLists.txt     ← configuration pour CLion
├── src/
│   ├── jeu.h          ← prototypes + constantes        (NE PAS MODIFIER)
│   ├── main.c         ← la boucle du jeu               (NE PAS MODIFIER)
│   └── fonctions.c    ← VOS FONCTIONS                  (À COMPLÉTER)
└── tests/
    └── tests.c        ← tests automatiques             (NE PAS MODIFIER)
```

Le projet produit **deux programmes** :

| Programme | Fichiers compilés              | Rôle                                           |
|-----------|--------------------------------|------------------------------------------------|
| `jeu`     | `main.c` + `fonctions.c`       | le jeu, pour jouer                             |
| `tests`   | `tests.c` + `fonctions.c`      | vérifie automatiquement vos fonctions          |

Les deux programmes utilisent **le même** `fonctions.c` : `jeu.h` contient les prototypes, ce qui permet à `main.c` et `tests.c` d'appeler des fonctions écrites dans un autre fichier.

## 2. Compiler et lancer

### Avec CLion

1. `File > Open…` et choisissez le dossier du projet.
2. En haut à droite, dans la liste des configurations, choisissez **`tests`** ou **`jeu`**, puis ▶.

### En ligne de commande (gcc)

Depuis le dossier du projet :

```bash
# les tests
gcc -Wall -std=c99 tests/tests.c src/fonctions.c -o tests
./tests

# le jeu
gcc -Wall -std=c99 src/main.c src/fonctions.c -o jeu
./jeu
./jeu 42      # partie avec la graine 42 : toujours la même partie (pratique pour déboguer)
```

> Sous Windows, remplacez `./tests` par `tests.exe` et `./jeu` par `jeu.exe`.

## 3. Méthode de travail

Pour **chaque** fonction :

1. Lisez la consigne ci-dessous **et** le commentaire au-dessus de la fonction dans `fonctions.c`.
2. Remplacez le bloc `/* TODO */` et le `return` « bouchon » par votre code.
3. Lancez **`tests`** : la fonction doit passer de `[KO]` à `[OK]`. Les messages vous disent quelle valeur était attendue.
4. Lancez **`jeu`** de temps en temps pour voir le jeu prendre forme.

Au départ, les tests affichent `Fonctions validees : 0 / 17`. Objectif : **17 / 17**, puis coder `combat()` et battre le dragon.

> 💡 **Réutilisez vos fonctions !** `nb_cases_pleines` utilise `borner`, `boire_potion` utilise `soigner`, `gagner_xp` utilise `xp_pour_niveau`, `combat` utilise presque tout.

---

## Partie 1 — Variables, casts, ternaire

### 1.1 `int maximum(int a, int b)`

Renvoie le plus grand des deux entiers.
**Contrainte :** une seule instruction `return`, avec l'opérateur ternaire `condition ? valeur_si_vrai : valeur_si_faux`.

| Appel | Résultat |
|---|---|
| `maximum(3, 7)` | `7` |
| `maximum(-4, -8)` | `-4` |

### 1.2 `int borner(int valeur, int min, int max)`

Ramène `valeur` dans l'intervalle `[min, max]`.

| Appel | Résultat |
|---|---|
| `borner(5, 0, 10)` | `5` |
| `borner(-3, 0, 10)` | `0` |
| `borner(42, 0, 10)` | `10` |

*Défi :* l'écrire en une seule ligne avec deux ternaires imbriqués.
*Utilisée dans le jeu* pour choisir le type de monstre selon l'étage.

### 1.3 `double pourcentage(int valeur, int total)`

Renvoie `valeur / total × 100`. Si `total <= 0`, renvoie `0.0`.

| Appel | Résultat |
|---|---|
| `pourcentage(50, 200)` | `25.0` |
| `pourcentage(1, 3)` | `33.333…` |

⚠️ **Piège :** `1 * 100 / 3` vaut `33` et `1 / 3 * 100` vaut `0`, car une division entre deux `int` est une **division entière**. Il faut convertir (caster) au moins un des opérandes en `double` **avant** la division : `(double)valeur`.

### 1.4 `int lancer_de(int faces)`

Simule un dé : renvoie un entier aléatoire entre `1` et `faces` (inclus). Si `faces < 1`, renvoie `0`.

**Rappel :** `rand()` (de `<stdlib.h>`) renvoie un grand entier aléatoire positif. `rand() % n` donne donc un entier entre `0` et `n - 1`.
`srand(...)` est déjà appelé dans `main.c`, vous n'avez pas à vous en occuper.

---

## Partie 2 — Boucles

### 2.1 `void afficher_ligne(char c, int n)`

Affiche `n` fois le caractère `c`, puis un retour à la ligne.
`afficher_ligne('=', 10)` affiche `==========`.

*Pas de test automatique : lancez le jeu, l'écran titre doit être encadré.*

### 2.2 `int nb_cases_pleines(int pv, int pv_max, int largeur)`

Calcule combien de cases d'une barre de vie de `largeur` cases doivent être pleines : `(pv / pv_max) × largeur`, **tronqué** à l'entier inférieur.

- si `pv_max <= 0`, renvoie `0` ;
- `pv` est d'abord ramené entre `0` et `pv_max` (avec `borner` !).

| Appel | Résultat | Explication |
|---|---|---|
| `nb_cases_pleines(50, 100, 20)` | `10` | moitié de 20 |
| `nb_cases_pleines(1, 3, 20)` | `6` | 6,66… tronqué |
| `nb_cases_pleines(150, 100, 20)` | `20` | pv bornés à 100 |

Encore une histoire de division entière et de cast…

### 2.3 `void afficher_barre_vie(int pv, int pv_max)`

Affiche une barre de `LARGEUR_BARRE` cases (constante définie dans `jeu.h`), puis les PV et un retour à la ligne :

```
[##########----------] 50/100
```

Une boucle de `0` à `LARGEUR_BARRE - 1` : si l'indice est inférieur au nombre de cases pleines, on affiche `#`, sinon `-`. (Un ternaire dans le `printf` fait très bien l'affaire.)

*Pas de test automatique : vérifiez dans le jeu.*

### 2.4 `int xp_pour_niveau(int niveau)`

Renvoie l'expérience nécessaire pour passer du niveau `niveau` au suivant :

- niveau 1 → `100` ;
- chaque niveau demande **1,5 fois plus** que le précédent, **tronqué en `int` à chaque étape**.

| niveau | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| XP | 100 | 150 | 225 | 337 | 505 |

(337 × 1,5 = 505,5 → 505.) Si `niveau < 1`, renvoie `0`.

### 2.5 `int saisir_entier(int min, int max)`

Demande un entier à l'utilisateur **tant qu'il** n'est pas dans `[min, max]` (boucle `do … while`). Avant chaque saisie, afficher :

```
Votre choix (1-3) : 
```

⚠️ **Piège :** si l'utilisateur tape `abc`, `scanf("%d", &x)` échoue (il renvoie `0`), et `abc` reste dans le tampon du clavier → boucle infinie ! Il faut alors :
- considérer la saisie comme invalide ;
- **vider le tampon** avec :

```c
int c;
while ((c = getchar()) != '\n' && c != EOF) { }
```

*Pas de test automatique : testez dans le jeu (choix de la difficulté, marchand) en tapant des lettres, des nombres trop grands…*

---

## Partie 3 — Conditions et switch

### 3.1 `int type_evenement(int tirage)`

Le jeu tire un nombre entre 1 et 100 pour chaque salle. Cette fonction renvoie ce qui s'y trouve (constantes de `jeu.h`) :

| tirage | résultat |
|---|---|
| 1 à 50 | `EVT_COMBAT` |
| 51 à 70 | `EVT_COFFRE` |
| 71 à 85 | `EVT_FONTAINE` |
| 86 à 100 | `EVT_MARCHAND` |
| autre | `0` |

Une cascade de `if / else if` (un `switch` ne sait pas tester des intervalles).

### 3.2 `char normaliser_action(char c)`

Transforme la touche tapée par le joueur pendant un combat, **avec un `switch`** :

| touche | résultat |
|---|---|
| `'a'` ou `'A'` | `'a'` (attaquer) |
| `'d'` ou `'D'` | `'d'` (défendre) |
| `'p'` ou `'P'` | `'p'` (potion) |
| `'f'` ou `'F'` | `'f'` (fuir) |
| autre | `'?'` |

💡 Deux `case` peuvent se suivre sans `break` pour partager le même code :
```c
case 'a':
case 'A':
    return 'a';
```

### 3.3 `void afficher_monstre(int type)`

Affiche le nom du monstre **sans retour à la ligne**, avec un `switch` :

| type | affichage |
|---|---|
| `MONSTRE_RAT` | `Rat geant` |
| `MONSTRE_GOBELIN` | `Gobelin` |
| `MONSTRE_SQUELETTE` | `Squelette` |
| `MONSTRE_ORC` | `Orc` |
| `MONSTRE_DRAGON` | `DRAGON` |
| autre | `Monstre inconnu` |

*Pas de test automatique.* (Évitez les accents dans les `printf` : certaines consoles Windows les affichent mal.)

---

## Partie 4 — Pointeurs : passage par valeur / passage par adresse

### Rappel essentiel

En C, une fonction reçoit toujours une **copie** de ses arguments.

```c
void soigner_rate(int pv, int soin)   /* passage par VALEUR */
{
    pv = pv + soin;                   /* modifie la COPIE   */
}

int main(void)
{
    int pv = 50;
    soigner_rate(pv, 30);
    printf("%d\n", pv);               /* affiche 50 ! */
}
```

Pour qu'une fonction **modifie** une variable de l'appelant, on lui passe **l'adresse** de cette variable, et la fonction travaille via un pointeur :

```c
void soigner_ok(int *pv, int soin)    /* passage par ADRESSE */
{
    *pv = *pv + soin;                 /* modifie la variable d'origine */
}

int main(void)
{
    int pv = 50;
    soigner_ok(&pv, 30);              /* on donne l'adresse de pv */
    printf("%d\n", pv);               /* affiche 80 */
}
```

Dans notre jeu, il n'y a **pas de structure** pour regrouper l'état du héros : il est stocké dans des variables simples (`pv`, `or_joueur`, `potions`, `attaque`…) déclarées dans `main`. Regardez dans `main.c` : toutes les fonctions qui doivent les modifier reçoivent leur **adresse** (`&pv`, `&or_joueur`…).

**Règle simple :** la fonction doit-elle *modifier* la variable ? → pointeur. Doit-elle seulement *lire* la valeur ? → passage par valeur.

### 4.1 `void echanger(int *a, int *b)`

Échange le contenu des deux variables pointées. Le classique ! (Il faut une variable temporaire.)
*Dans le jeu :* un coffre maudit inverse votre attaque et votre défense…

### 4.2 `int est_vivant(int pv)`

Renvoie `1` si `pv > 0`, `0` sinon. *Passage par valeur : on ne fait que lire.*

### 4.3 `int calculer_degats(int attaque, int defense, int critique)`

```
degats = attaque - defense / 2             (division entière)
si critique est vrai : degats = degats × 1,5   (résultat tronqué en int)
les dégâts valent au minimum 1             (ternaire !)
```

| Appel | Résultat |
|---|---|
| `calculer_degats(10, 4, 0)` | `8` |
| `calculer_degats(10, 5, 0)` | `8` (5 / 2 = 2) |
| `calculer_degats(10, 4, 1)` | `12` |
| `calculer_degats(9, 0, 1)` | `13` (13,5 tronqué) |
| `calculer_degats(5, 20, 0)` | `1` (minimum) |

### 4.4 `void subir_degats(int *pv, int degats)`

Retire `degats` à la variable pointée par `pv`. Les PV ne descendent **jamais sous 0**. Si `degats` est négatif, ne rien faire.

### 4.5 `void soigner(int *pv, int pv_max, int soin)`

Ajoute `soin` à la variable pointée par `pv`, **sans dépasser** `pv_max`. Si `soin` est négatif, ne rien faire.

> Pourquoi `pv` est-il un pointeur mais pas `pv_max` ?

### 4.6 `int boire_potion(int *pv, int pv_max, int *potions)`

S'il reste au moins une potion : en retirer une, soigner de `SOIN_POTION` points **en appelant `soigner`**, et renvoyer `1`. Sinon, ne rien modifier et renvoyer `0`.

⚠️ **Deux pièges :**
- Ici, `pv` est **déjà** une adresse (un `int *`). Pour appeler `soigner`, qui attend un `int *`, on écrit `soigner(pv, …)` et **pas** `soigner(&pv, …)` (ce serait l'adresse du pointeur !).
- `*potions--` ne fait **pas** ce que vous croyez (priorité des opérateurs). Écrivez `(*potions)--` ou `*potions = *potions - 1`.

### 4.7 `int acheter(int *or_joueur, int prix, int *quantite)`

Si `*or_joueur >= prix` : retirer le prix, augmenter `*quantite` de 1, renvoyer `1`. Sinon ne rien modifier et renvoyer `0`.

*Dans le jeu*, la même fonction sert à acheter une potion (`&potions`), +1 en attaque (`&attaque`) ou +1 en défense (`&defense`) : c'est toute la puissance du passage par adresse !

### 4.8 `int stats_monstre(int type, int etage, int *pv, int *attaque, int *defense)`

Une fonction ne peut renvoyer qu'**une seule** valeur avec `return`… mais un monstre a trois caractéristiques ! Solution : la fonction les **écrit** dans trois variables de l'appelant, via des pointeurs (on parle de *paramètres de sortie*). Le `return` sert à dire si tout s'est bien passé.

Valeurs de base (`switch` sur `type`) :

| type | PV | ATT | DEF |
|---|---|---|---|
| `MONSTRE_RAT` | 20 | 6 | 1 |
| `MONSTRE_GOBELIN` | 30 | 8 | 2 |
| `MONSTRE_SQUELETTE` | 40 | 10 | 4 |
| `MONSTRE_ORC` | 60 | 12 | 6 |
| `MONSTRE_DRAGON` | 100 | 15 | 6 |

Chaque valeur est ensuite augmentée de 5 % par étage, avec ce calcul **en entiers** :

```
valeur = base * (19 + etage) / 20
```

- un étage `< 1` est traité comme l'étage 1 ;
- renvoie `1` si le type est connu ;
- si le type est inconnu (`default`), renvoie `0` **sans modifier** `*pv`, `*attaque`, `*defense`.

| Appel | `*pv` | `*attaque` | `*defense` |
|---|---|---|---|
| gobelin, étage 1 | 30 | 8 | 2 |
| orc, étage 5 | 72 | 14 | 7 |
| dragon, étage 10 | 145 | 21 | 8 |

Exemple d'appel (dans `main.c`) :
```c
int pv_m, att_m, def_m;
if (stats_monstre(type, etage, &pv_m, &att_m, &def_m)) {
    /* pv_m, att_m et def_m sont remplis */
}
```

### 4.9 `int gagner_xp(int *xp, int *niveau, int gain, int *pv_max, int *attaque, int *defense)`

Ajoute `gain` à l'XP du héros. Puis, **tant que** l'XP est suffisante pour passer au niveau suivant (`xp_pour_niveau(*niveau)`) :

- retirer ce coût de l'XP ;
- augmenter le niveau de 1 ;
- `pv_max` +10, `attaque` +2, `defense` +1.

Renvoie le **nombre de niveaux gagnés** (un gros gain peut en faire passer plusieurs d'un coup !). Si `gain <= 0`, ne rien modifier et renvoyer `0`.

| Avant | gain | Après | Renvoie |
|---|---|---|---|
| xp=0, niveau 1 | 50 | xp=50, niveau 1 | 0 |
| xp=80, niveau 1 | 30 | xp=10, niveau 2 | 1 |
| xp=0, niveau 1 | 300 | xp=50, niveau 3 | 2 |

---

## Partie 5 — Assemblage : le combat

```c
int combat(int type_monstre, int etage,
           int *pv, int pv_max, int attaque, int defense, int *potions);
```

Tant que cette fonction n'est pas codée, chaque combat est une victoire automatique. À vous de faire un vrai combat, tour par tour !

**Observez les paramètres :** `pv` et `potions` sont des pointeurs (le combat les modifie et le héros doit garder ces changements après le combat), tandis que `pv_max`, `attaque` et `defense` sont passés par valeur (le combat les lit seulement).

### Algorithme

```
déclarer pv_m, att_m, def_m (variables LOCALES pour le monstre)
remplir ces variables avec stats_monstre(...)
    (si stats_monstre renvoie 0 : renvoyer COMBAT_VICTOIRE)
mémoriser pv_m_max = pv_m (pour sa barre de vie)

TANT QUE le héros est vivant ET le monstre est vivant :
    afficher la barre de vie du héros, celle du monstre (avec son nom),
    et le nombre de potions
    afficher "[A]ttaquer  [D]efendre  [P]otion  [F]uir > "
    lire un caractère :  scanf(" %c", &saisie);   (notez l'espace avant %c)
    action = normaliser_action(saisie)
    defense_tour = defense

    SELON action (switch) :
      'a' : critique = (lancer_de(10) == 10)     → 1 chance sur 10
            calculer les dégâts (attaque du héros contre def_m)
            les infliger au monstre
            afficher les dégâts (et "COUP CRITIQUE !" le cas échéant)
      'd' : defense_tour = defense * 2 pour ce tour
      'p' : boire une potion ; si impossible, afficher un message
      'f' : si c'est le dragon : impossible de fuir !
            sinon 1 chance sur 2 (lancer_de(2) == 1) → renvoyer COMBAT_FUITE
            sinon "La fuite echoue !"
      autre : afficher "Action inconnue." et recommencer le tour (continue)

    SI le monstre est encore vivant :
        il attaque : critique 1 chance sur 10,
        dégâts = att_m contre defense_tour, infligés au héros

renvoyer COMBAT_VICTOIRE si le héros est vivant, COMBAT_DEFAITE sinon
```

### Le point clé : `&` ou pas `&` ?

Dans `combat`, vous manipulez deux sortes de PV :

| Variable | Son type dans `combat` | Pour appeler `subir_degats(int *pv, int degats)` |
|---|---|---|
| `pv_m` (le monstre) | `int` — variable **locale** | `subir_degats(&pv_m, degats);` |
| `pv` (le héros) | `int *` — **déjà une adresse** | `subir_degats(pv, degats);` |

Et pour lire les PV du héros : `*pv` (par exemple `est_vivant(*pv)`).

### Testez !

Jouez une partie complète. Essayez la défense contre les gros monstres, gardez des potions pour le dragon… Sauriez-vous le battre en mode **Difficile** ?

---

## Questions de compréhension

À préparer par écrit, puis à discuter en séance.

1. Dans `pourcentage`, quelle est la différence entre `(double)(valeur * 100 / total)` et `(double)valeur * 100 / total` ? Lequel est correct, et pourquoi ?
2. Pourquoi `subir_degats` prend-elle `int *pv` alors que `est_vivant` prend `int pv` ?
3. Que se passerait-il si `echanger` était déclarée `void echanger(int a, int b)` ? Le programme compilerait-il ? Fonctionnerait-il ?
4. Dans `boire_potion`, que fait exactement `*potions--` ? Pourquoi est-ce un bug ?
5. Dans `combat`, pourquoi écrit-on `subir_degats(&pv_m, …)` mais `subir_degats(pv, …)` ? Que contiendrait `&pv` ?
6. `stats_monstre` « renvoie » quatre informations. Expliquez comment, sans tableau ni structure.
7. Dans `main.c`, la même fonction `acheter` permet d'acheter des potions, de l'attaque ou de la défense. Expliquez comment c'est possible.
8. Dans `gagner_xp`, pourquoi faut-il un `while` et pas un simple `if` ?
9. Dans `main.c`, pourquoi les variables du héros (`pv`, `or_joueur`…) sont-elles déclarées dans `main` et pas dans `combat` ?

---

## Bonus

Pour ceux qui ont fini (modifiez alors aussi `main.c` et `jeu.h` si besoin, mais gardez une copie de la version qui marche !) :

- **Nouveau monstre** : ajoutez une constante `MONSTRE_FANTOME` dans `jeu.h`, ses stats dans `stats_monstre` et son nom dans `afficher_monstre`. Il pourrait esquiver une attaque sur trois.
- **Attaque puissante** : une nouvelle action `'s'` (sort) qui fait le double de dégâts mais coûte 10 PV au héros.
- **Esquive** : ajoutez un paramètre `agilite` et une chance d'esquiver les coups du monstre.
- **Coffre piégé** : un coffre qui inflige des dégâts (utilisez `subir_degats`).
- **Couleurs** : sur la plupart des terminaux, `printf("\033[31m")` passe le texte en rouge et `printf("\033[0m")` revient à la normale. Barre de vie verte / orange / rouge selon le pourcentage ?
- **Meilleur score** : affichez le score et comparez-le avec celui de vos camarades, à graine identique (`./jeu 2026`).

---

### Récapitulatif des fonctions

| # | Fonction | Notions | Test auto |
|---|---|---|---|
| 1.1 | `maximum` | ternaire | ✅ |
| 1.2 | `borner` | conditions, ternaire | ✅ |
| 1.3 | `pourcentage` | cast, division entière | ✅ |
| 1.4 | `lancer_de` | `rand`, modulo | ✅ |
| 2.1 | `afficher_ligne` | `for` | 🎮 |
| 2.2 | `nb_cases_pleines` | cast, réutilisation | ✅ |
| 2.3 | `afficher_barre_vie` | `for`, ternaire | 🎮 |
| 2.4 | `xp_pour_niveau` | `for`, cast | ✅ |
| 2.5 | `saisir_entier` | `do…while`, `scanf` | 🎮 |
| 3.1 | `type_evenement` | `if / else if` | ✅ |
| 3.2 | `normaliser_action` | `switch` | ✅ |
| 3.3 | `afficher_monstre` | `switch` | 🎮 |
| 4.1 | `echanger` | pointeurs | ✅ |
| 4.2 | `est_vivant` | passage par valeur | ✅ |
| 4.3 | `calculer_degats` | cast, ternaire | ✅ |
| 4.4 | `subir_degats` | passage par adresse | ✅ |
| 4.5 | `soigner` | passage par adresse | ✅ |
| 4.6 | `boire_potion` | pointeur transmis, `(*p)--` | ✅ |
| 4.7 | `acheter` | passage par adresse | ✅ |
| 4.8 | `stats_monstre` | paramètres de sortie, `switch` | ✅ |
| 4.9 | `gagner_xp` | `while`, pointeurs | ✅ |
| 5 | `combat` | tout ! | 🎮 |

✅ = vérifié par `tests` 🎮 = à vérifier en jouant

Bon courage, et méfiez-vous du dragon. 🐉
