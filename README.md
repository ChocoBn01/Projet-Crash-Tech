# Projet Crash Tech

Projet d'informatique (Pré-ING2 - CY Tech) permettant d'analyser des statistiques sur les accidents de la route survenus en France entre 2005 et 2024 à partir d'un fichier `.csv`.

## Structure du projet

* `main.c` : point d'entrée du programme, gère les arguments de la ligne de commande et lance le mode choisi.
* `Makefile` : permet de compiler et nettoyer le projet.
* `Code/` :
  * `Biblio.h` : structures de données et constantes communes.
  * `year_data.c` / `year_data.h` : traitement par année (tableau statique de 20 cases).
  * `age_data.c` / `age_data.h` : traitement par âge et génération (listes chaînées).
  * `crash_data.c` / `crash_data.h` : recherche d'un accident précis (arbre AVL + listes chaînées de véhicules et victimes).
* `Data (small)/` : fichiers `.csv` de test fournis.

## Compilation

Depuis la racine du projet, compiler avec le Makefile :

```bash
make
```

Pour supprimer les fichiers objets (`.o`) et l'exécutable :

```bash
make clean
```

## Exécution

Le programme prend obligatoirement deux arguments : le mode de traitement et le chemin vers le fichier `.csv`.

```bash
./crashTech <MODE> <fichier.csv>
```

### Exemples d'utilisation

**1. Mode YEAR_DATA (statistiques par année de 2005 à 2024)**
```bash
./crashTech YEAR_DATA "Data (small)/cy_crash_tech_small_sorted.csv"
```
Permet de consulter le nombre total d'accidents et la répartition des victimes (indemnes, morts, blessés graves, blessés légers) pour une année donnée, ainsi que la meilleure et la pire année.

**2. Mode AGE_DATA (pyramide des âges)**
```bash
./crashTech AGE_DATA "Data (small)/cy_crash_tech_small_sorted.csv"
```
Permet d'afficher la répartition des personnes impliquées selon l'âge ou la génération, avec filtrage par type d'usager (piéton, conducteur, passager) ou par genre.

**3. Mode CRASH_DATA (recherche d'un accident)**
```bash
./crashTech CRASH_DATA "Data (small)/cy_crash_tech_small_sorted.csv"
```
Permet de rechercher un accident à partir de son année et de son `collision_id` afin d'afficher les véhicules impliqués, leur motif de trajet et le détail de chaque victime.
