# Wolf3D

Un moteur de raycasting 3D inspiré de Wolfenstein 3D, développé en C avec la bibliothèque CSFML.

---

## Table des matières

- [Aperçu](#aperçu)
- [Fonctionnalités](#fonctionnalités)
- [Prérequis](#prérequis)
- [Installation & Compilation](#installation--compilation)
- [Utilisation](#utilisation)
- [Contrôles](#contrôles)
- [Tests](#tests)

---

## Aperçu

Wolf3D est un jeu de tir à la première personne en pseudo-3D utilisant la technique du **raycasting**. Le joueur explore un labyrinthe, affronte des ennemis dotés d'une IA, gère ses ressources (santé, armure, munitions) et peut naviguer dans les menus via souris, clavier ou manette.

---

## Fonctionnalités

### Rendu
- Raycasting avec textures multi-murs (pierre, brique, mousse…)
- Sol et plafond texturés
- Ombrage dynamique par distance et côté
- Sprites ennemis triés et dessinés avec z-buffer
- Minimap en temps réel avec cône de vision du joueur
- Support du plein écran et changement de résolution à chaud

### Gameplay
- Deux armes : couteau (mêlée) et pistolet (avec rechargement)
- Système de tir hitscan avec flash viseur
- HUD : points de vie, munitions, icônes de balles
- Sauvegardes automatiques (joueur, statistiques, carte, paramètres)

### Intelligence artificielle
- Ennemis avec machine à états : `IDLE → CHASE → ATTACK → DEAD`
- Pathfinding A* avec re-pathfinding périodique
- Animations synchronisées (marche, tir, mort)
- Respawn automatique des ennemis

### Système de stats joueur
- Santé, armure, stamina, vitesse de marche
- API complète : `add_`, `remove_`, `set_` pour chaque stat et son maximum

### Interface graphique
- Menu principal animé (caméra tournante)
- Menu pause
- Navigation clavier et manette dans les menus
- Boutons avec effets hover/scale

### Audio
- Musique de fond en boucle
- Effets sonores : tir, couteau, rechargement, dégâts ennemis
- Volume ajustable en jeu

---

## Prérequis

- **Clang** (ou GCC pour les tests)
- **CSFML** ≥ 2.5 (`csfml-graphics`, `csfml-window`, `csfml-system`, `csfml-audio`)
- **Criterion** (pour les tests unitaires)
- **gcovr** (optionnel, pour la couverture de code)

Sur Ubuntu/Debian :

```bash
sudo apt install libcsfml-dev libcriterion-dev gcovr
```

---

## Installation & Compilation

```bash
# Cloner le dépôt
git clone <url-du-repo>
cd <nom-du-repo>

# Compiler le jeu
make

# Nettoyer les objets
make clean

# Recompiler from scratch
make re

# Compiler avec AddressSanitizer
make debug

# Générer compile_commands.json (pour les outils LSP)
make bear
```

---

## Utilisation

```bash
# Lancer le jeu
./wolf3d

# Charger une carte personnalisée
./wolf3d -m chemin/vers/ma_carte.map
```

Au premier lancement, une carte par défaut est générée dans `.save/maps/map1.map`.

### Format de carte

Les cartes sont des fichiers texte :
```
rows
cols
[données ligne par ligne, valeurs ASCII : '0'=vide, '1'-'5'=mur]
```

---

## Contrôles

### Clavier

| Touche | Action |
|--------|--------|
| `Z` / `↑` | Avancer |
| `S` / `↓` | Reculer |
| `Q` | Strafe gauche |
| `D` | Strafe droit |
| `←` / `→` | Tourner |
| `LShift` | Sprint |
| `LCtrl` | S'accroupir |
| `C` | Activer/désactiver la lampe |
| `Échap` | Pause |
| `R` | Recharger |
| `1` / `2` (ou pavé num.) | Changer d'arme |
| `RShift` | Tirer |
| `F11` | Plein écran |
| `=` | Changer la résolution |
| `F2` / `F3` | Baisser/monter le volume |

### Souris

| Action | Effet |
|--------|-------|
| Déplacement horizontal | Rotation de la caméra |
| Clic gauche | Tirer |
| Molette | Changer d'arme |

### Manette (Xbox)

| Bouton/Axe | Action |
|-----------|--------|
| Stick gauche | Déplacement |
| Stick droit (axe U) | Rotation |
| `B` | Sprint |
| `RB` | Tirer |
| `Start` | Quitter |
| `X` | Lampe |

---

### Modules clés

**`game_t`** — Structure centrale passée partout, agrège le joueur, la carte, le contexte de rendu, les sprites, les GUIs et les paramètres.

**Raycasting** (`render/`) — DDA classique colonne par colonne, avec z-buffer pour le tri des sprites. Les murs supportent plusieurs types de textures via un registre `wall_texture_registry_t`.

**A\*** (`Astar/`) — Recherche de chemin sur grille avec min-heap, diagonales et re-pathfinding toutes les 0,5 secondes par ennemi.

**GUI** (`gui/`) — Système de frames conteneurs avec boutons positionnés par échelle relative au parent, navigation clavier/manette intégrée.

---

## Tests

```bash
# Compiler et lancer les tests unitaires
make tests_run

# Afficher la couverture de code
make coverage
```

## Auteurs

Projet EPITECH — 2026 — Grégoire Riviere | Ilan Menerville | Emilien Arnaud
