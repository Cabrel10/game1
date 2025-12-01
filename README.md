# 🐍 Jeu du Serpent (Snake Game)

Un jeu de serpent classique développé en C avec SDL2, offrant une expérience de jeu fluide avec des graphismes modernes et une architecture modulaire professionnelle.

![Version](https://img.shields.io/badge/version-1.0.0-blue)
![License](https://img.shields.io/badge/license-MIT-green)
![Language](https://img.shields.io/badge/language-C-orange)
![Platform](https://img.shields.io/badge/platform-Linux-lightgrey)

## 📋 Table des Matières

- [Caractéristiques](#caractéristiques)
- [Captures d'écran](#captures-décran)
- [Prérequis](#prérequis)
- [Installation](#installation)
- [Compilation](#compilation)
- [Utilisation](#utilisation)
- [Commandes](#commandes)
- [Architecture](#architecture)
- [Système de Score](#système-de-score)
- [Contribuer](#contribuer)
- [License](#license)

## ✨ Caractéristiques

- 🎮 **Gameplay Classique** - Le jeu de serpent traditionnel revisité
- 🎨 **Palette de Couleurs Moderne** - Thème vert professionnel réduisant la fatigue oculaire
- 📊 **Système de Niveaux** - Difficulté progressive avec augmentation de vitesse
- 🏆 **Système de Score** - Trois types de nourriture (normale, bonus, malus)
- 💫 **Animations Fluides** - Effets visuels et transitions élégantes
- 🎯 **Interface Intuitive** - HUD informatif avec barre de progression
- 🏗️ **Architecture Modulaire** - Code bien structuré et maintenable
- 🐧 **Multi-Plateforme Linux** - Compatible Ubuntu, Kali, Debian, Fedora, Arch

## 🎮 Captures d'écran

```
┌─────────────────────────────────────────────┐
│  Score: 150    Niveau: 8    Best: 230      │
│  ╔═══════════════════════════════════════╗  │
│  ║ [████████████░░░░░░░░░░] 60% Niveau 9║  │
│  ╚═══════════════════════════════════════╝  │
│                                             │
│     ▓▓▓▓▓▓▓▓                                │
│     ▓▓▒▒▒▒▒▒                                │
│     ▓▓                                      │
│     ▓▓        ●  (Nourriture)               │
│     ▓▓                                      │
│     ▓▓▓▓▓▓                                  │
│                                             │
└─────────────────────────────────────────────┘
```

## 📦 Prérequis

### Systèmes d'exploitation supportés
- Ubuntu 18.04 ou supérieur
- Kali Linux (toutes versions récentes)
- Debian 10 ou supérieur
- Fedora 30 ou supérieur
- Arch Linux
- Autres distributions Linux basées sur les précédentes

### Dépendances requises
- **GCC** - Compilateur C (version 7.0+)
- **Make** - Outil de compilation
- **SDL2** - Simple DirectMedia Layer 2 (version 2.0.8+)
- **pkg-config** - Utilitaire de configuration

## 🚀 Installation

### Installation Automatique (Recommandé)

```bash
# Cloner le dépôt
git clone https://github.com/votre-username/snake-game.git
cd snake-game

# Installer les dépendances
make install-deps

# Compiler le jeu
make

# Lancer le jeu
make run
```

### Installation Manuelle

#### Sur Ubuntu / Kali / Debian
```bash
# Installer les dépendances
sudo apt-get update
sudo apt-get install build-essential libsdl2-dev pkg-config

# Cloner le dépôt
git clone https://github.com/votre-username/snake-game.git
cd snake-game

# Compiler
make

# Exécuter
./bin/snake_game
```

#### Sur Fedora
```bash
# Installer les dépendances
sudo dnf install gcc make SDL2-devel pkg-config

# Cloner et compiler
git clone https://github.com/votre-username/snake-game.git
cd snake-game
make
./bin/snake_game
```

#### Sur Arch Linux
```bash
# Installer les dépendances
sudo pacman -S gcc make sdl2 pkg-config

# Cloner et compiler
git clone https://github.com/votre-username/snake-game.git
cd snake-game
make
./bin/snake_game
```

## 🔨 Compilation

### Commandes Makefile

```bash
make              # Compiler le projet
make run          # Compiler et exécuter
make clean        # Nettoyer les fichiers de compilation
make rebuild      # Nettoyer et recompiler
make install-deps # Installer les dépendances (nécessite sudo)
make check-deps   # Vérifier les dépendances
make help         # Afficher l'aide
```

### Options de compilation

Le Makefile supporte plusieurs configurations :

```bash
# Compilation en mode debug
make CFLAGS="-Wall -Wextra -g -Iinclude"

# Compilation optimisée
make CFLAGS="-Wall -Wextra -O3 -Iinclude"
```

## 🎯 Utilisation

### Lancer le jeu

```bash
# Méthode 1 : Via make
make run

# Méthode 2 : Exécution directe
./bin/snake_game
```

### Commandes en Jeu

| Touche | Action |
|--------|--------|
| **↑ ↓ ← →** | Diriger le serpent |
| **ESPACE** | Commencer / Pause / Reprendre |
| **R** | Rejouer (après Game Over) |
| **ESC** | Quitter le jeu |

### Règles du Jeu

1. **Objectif** : Manger la nourriture pour faire grandir le serpent et accumuler des points
2. **Game Over** : Le jeu se termine si :
   - Le serpent percute un mur
   - Le serpent se mord la queue
3. **Progression** : Tous les 20 points, vous passez au niveau suivant
4. **Vitesse** : La vitesse augmente de 10ms par niveau (minimum 50ms)

## 🎨 Système de Score

### Types de Nourriture

| Type | Apparence | Points | Probabilité | Effet |
|------|-----------|--------|-------------|-------|
| 🔴 **Normale** | Rouge vif | +10 | 70% | Le serpent grandit d'un segment |
| 🟡 **Bonus** | Jaune doré | +25 | 20% | Le serpent grandit d'un segment |
| 🟣 **Malus** | Violet | -5 | 10% | Perte de points (pas de croissance) |

### Système de Niveaux

- **Niveau 1** : Vitesse normale (200ms par case)
- **Niveau 2-10** : Accélération progressive (-10ms par niveau)
- **Niveau 10+** : Vitesse maximale (50ms par case)
- **Passage de niveau** : Tous les 20 points

### Calcul du Score

```
Score = (Nourriture normale × 10) + (Bonus × 25) - (Malus × 5)
Niveau = (Score ÷ 20) + 1
Vitesse = max(200 - (Niveau - 1) × 10, 50) ms
```

## 🏗️ Architecture

### Structure du Projet

```
snake-game/
├── src/                    # Code source
│   ├── main.c             # Point d'entrée
│   ├── graphics.c         # Moteur de rendu SDL2
│   ├── colors.c           # Palette de couleurs
│   ├── snake.c            # Logique du serpent
│   ├── food.c             # Gestion de la nourriture
│   ├── game_logic.c       # Logique principale du jeu
│   ├── ui.c               # Interface utilisateur
│   └── input.c            # Gestion des entrées
├── include/               # Fichiers d'en-tête
│   ├── types.h            # Types et structures
│   ├── config.h           # Configuration
│   ├── graphics.h         # API graphique
│   ├── colors.h           # Définitions de couleurs
│   ├── snake.h            # API du serpent
│   ├── food.h             # API de la nourriture
│   ├── game_logic.h       # API du jeu
│   ├── ui.h               # API de l'interface
│   └── input.h            # API des entrées
├── assets/                # Ressources
│   ├── fonts/             # Polices (future extension)
│   ├── sounds/            # Sons (future extension)
│   └── textures/          # Textures (future extension)
├── build/                 # Fichiers objets (généré)
├── bin/                   # Exécutables (généré)
├── Makefile              # Script de compilation
├── README.md             # Ce fichier
├── INSTALL.md            # Guide d'installation détaillé
└── LICENSE               # Licence MIT
```

### Modules Principaux

#### 🎨 Module Graphics (`graphics.c/h`)
- Initialisation et gestion de SDL2
- Primitives de dessin (rectangles, cercles, lignes)
- Double buffering pour animations fluides

#### 🐍 Module Snake (`snake.c/h`)
- Structure de données en liste chaînée
- Gestion du mouvement et de la croissance
- Détection de collisions (murs, auto-collision)

#### 🍎 Module Food (`food.c/h`)
- Génération aléatoire de nourriture
- Types de nourriture (normale, bonus, malus)
- Animations de pulsation

#### 🎮 Module Game Logic (`game_logic.c/h`)
- Machine à états (Menu, Jeu, Pause, Game Over, Transition)
- Gestion du score et des niveaux
- Logique de collision et de progression

#### 🖥️ Module UI (`ui.c/h`)
- Affichage du HUD (score, niveau, barre de progression)
- Écrans de menu et game over
- Transitions de niveau

#### ⌨️ Module Input (`input.c/h`)
- Gestion des événements clavier
- Contrôle du serpent avec anti-demi-tour

## 🎨 Palette de Couleurs

Le jeu utilise une palette de couleurs professionnelle basée sur le vert :

```c
Fond principal       : #1a4d2e (Vert foncé)
Grille               : #2d6a4f (Vert moyen, transparence 30%)
Tête du serpent      : #76ff03 (Vert lime brillant)
Corps du serpent     : #4caf50 → #2e7d32 (Dégradé)
Nourriture normale   : #ff1744 (Rouge vif)
Nourriture bonus     : #ffc107 (Jaune doré)
Nourriture malus     : #9c27b0 (Violet)
Texte UI             : #f5f5f5 (Blanc cassé)
Barre de progression : #8bc34a (Vert clair)
```

## 🔧 Configuration

Les paramètres du jeu peuvent être modifiés dans `include/config.h` :

```c
#define WINDOW_WIDTH 800            // Largeur de la fenêtre
#define WINDOW_HEIGHT 600           // Hauteur de la fenêtre
#define GRID_WIDTH 40               // Largeur de la grille
#define GRID_HEIGHT 30              // Hauteur de la grille
#define INITIAL_SPEED 200           // Vitesse initiale (ms)
#define MIN_SPEED 50                // Vitesse maximale (ms)
#define SPEED_DECREASE 10           // Accélération par niveau
#define POINTS_PER_LEVEL 20         // Points pour niveau suivant
#define INITIAL_SNAKE_LENGTH 4      // Longueur initiale
```

## 🐛 Dépannage

### Erreur : SDL2 non trouvé

```bash
# Vérifier si SDL2 est installé
pkg-config --modversion sdl2

# Si non installé :
make install-deps
```

### Erreur : Fenêtre ne s'affiche pas

Assurez-vous d'avoir un serveur X en cours d'exécution :
```bash
echo $DISPLAY
# Devrait afficher quelque chose comme ":0" ou ":1"
```

### Performances faibles

- Vérifiez que l'accélération matérielle est activée
- Réduisez la résolution dans `config.h`
- Compilez en mode optimisé : `make CFLAGS="-Wall -O3 -Iinclude"`

## 🤝 Contribuer

Les contributions sont les bienvenues ! Voici comment contribuer :

1. **Fork** le projet
2. **Créer** une branche pour votre fonctionnalité (`git checkout -b feature/AmazingFeature`)
3. **Commit** vos changements (`git commit -m 'Add some AmazingFeature'`)
4. **Push** vers la branche (`git push origin feature/AmazingFeature`)
5. **Ouvrir** une Pull Request

### Guidelines de Contribution

- Respectez l'architecture modulaire existante
- Commentez votre code en français
- Testez sur Ubuntu et Kali avant de soumettre
- Mettez à jour la documentation si nécessaire

## 📝 TODO / Améliorations Futures

- [ ] Système de sauvegarde des scores
- [ ] Support audio avec SDL2_mixer
- [ ] Obstacles dynamiques aux niveaux supérieurs
- [ ] Mode multijoueur local
- [ ] Thèmes de couleurs alternatifs
- [ ] Leaderboard en ligne
- [ ] Support des manettes de jeu

## 📄 License

Ce projet est sous licence MIT. Voir le fichier [LICENSE](LICENSE) pour plus de détails.

```
MIT License

Copyright (c) 2024 Snake Game Contributors

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## 👥 Auteurs

- **Développeur Principal** - Développement initial et architecture

## 🙏 Remerciements

- SDL2 Team pour leur excellente bibliothèque
- La communauté open source Linux
- Tous les contributeurs qui ont aidé au projet

## 📞 Contact & Support

- **Issues** : [GitHub Issues](https://github.com/votre-username/snake-game/issues)
- **Discussions** : [GitHub Discussions](https://github.com/votre-username/snake-game/discussions)

---

<div align="center">
  <strong>Fait avec ❤️ en C et SDL2</strong>
  <br>
  <sub>Jeu du Serpent - Version 1.0.0</sub>
</div>
