# so_long - 42 School Project

## 📋 Description
so_long est un projet graphique du tronc commun à 42 qui consiste à développer un jeu 2D en utilisant la bibliothèque MiniLibX. Ce projet introduit les concepts de programmation graphique, de gestion d'événements et de création de jeux vidéo basiques.

## 🎯 Objectifs
- Maîtriser la bibliothèque graphique MiniLibX
- Comprendre les boucles de jeu et la gestion des entrées
- Implémenter un moteur de rendu 2D basique
- Gérer la collision et les interactions entre éléments

## 🛠️ Technologies Utilisées

### 🎨 Graphisme
- **MiniLibX** - Bibliothèque graphique de 42
- **Sprites 2D** - Images XPM pour les éléments du jeu
- **Rendu en temps réel** - Affichage et rafraîchissement

### 🎮 Gameplay
- **Mouvement du joueur** - Déplacement au clavier
- **Collisions** - Détection des obstacles
- **Collectibles** - Système de collection d'items
- **Conditions de victoire** - Objectifs à accomplir

## 🚀 Installation et Compilation

### 📋 Prérequis
- MiniLibX installée et configurée
- Compilateur GCC
- Make

### ⚙️ Compilation
```bash
git clone [URL-du-repository]
cd so_long
make
./so_long maps/map1.ber
```

📊 Fonctionnalités Implémentées
🗺️ Système de Carte
Parsing de fichiers .ber - Lecture et validation des cartes

Éléments de carte :

1 - Murs

0 - Sol

P - Position du joueur

C - Collectibles

E - Sortie

🎯 Mécaniques de Jeu
Déplacement du joueur (ZQSD ou flèches)

Compteur de mouvements - Affichage en temps réel

Collection des items - Tous les collectibles requis pour ouvrir la sortie

Gestion des collisions - Empêchement de traverser les murs

🖥️ Interface
Fenêtre graphique - Affichage de la carte

Sprites - Représentation visuelle des éléments

Compteur de pas - Affichage du nombre de mouvements

Gestion des événements - Fermeture propre de la fenêtre

💡 Compétences Développées
Programmation graphique avec MiniLibX

Gestion des événements clavier/souris

Création de moteur de jeu 2D

Parsing et validation de fichiers

Gestion mémoire dans un contexte graphique

Algorithmie de pathfinding et collisions

Organisation de projet graphique

🎮 Règles du Jeu
Le joueur doit collecter tous les items avant de pouvoir sortir

Les murs sont infranchissables

La sortie ne s'active qu'après collection de tous les collectibles

Le jeu affiche le nombre de mouvements effectués

📁 Structure du Projet
```
text
so_long/
├── src/           # Code source
├── include/       # Fichiers d'en-tête
├── assets/        # Sprites XPM
├── map/           # Fichiers de carte .ber
├── Makefile       # Système de compilation
└── README.md      # Documentation
```
Ce projet offre une introduction complète à la création de jeux 2D et sert de base pour des projets graphiques plus complexes dans le cursus 42.
