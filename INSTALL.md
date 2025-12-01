# 📦 Guide d'Installation Détaillé - Jeu du Serpent

Ce guide vous accompagne pas à pas dans l'installation et la configuration du jeu du Serpent sur différentes distributions Linux.

## Table des Matières

1. [Prérequis Système](#prérequis-système)
2. [Installation sur Ubuntu/Kali/Debian](#installation-sur-ubuntukali debian)
3. [Installation sur Fedora](#installation-sur-fedora)
4. [Installation sur Arch Linux](#installation-sur-arch-linux)
5. [Compilation Manuelle](#compilation-manuelle)
6. [Vérification de l'Installation](#vérification-de-linstallation)
7. [Résolution de Problèmes](#résolution-de-problèmes)

## Prérequis Système

### Configuration Minimale
- **Processeur** : x86_64 (64-bit)
- **RAM** : 256 MB
- **Espace disque** : 50 MB
- **Système** : Linux avec serveur X
- **Résolution** : 800x600 minimum

### Configuration Recommandée
- **Processeur** : Dual-core 1.5 GHz+
- **RAM** : 512 MB+
- **Espace disque** : 100 MB
- **Résolution** : 1024x768 ou supérieure

## Installation sur Ubuntu/Kali/Debian

### Méthode 1 : Installation Rapide (Recommandée)

```bash
# 1. Cloner le dépôt
git clone https://github.com/votre-username/snake-game.git
cd snake-game

# 2. Installer automatiquement les dépendances
make install-deps

# 3. Compiler
make

# 4. Lancer le jeu
make run
```

### Méthode 2 : Installation Manuelle Complète

```bash
# Étape 1 : Mettre à jour le système
sudo apt-get update
sudo apt-get upgrade -y

# Étape 2 : Installer les outils de développement
sudo apt-get install -y build-essential

# Étape 3 : Installer SDL2 et ses dépendances
sudo apt-get install -y libsdl2-dev pkg-config

# Étape 4 : Vérifier les installations
gcc --version        # Devrait afficher GCC 7.0+
pkg-config --version # Devrait afficher pkg-config
pkg-config --modversion sdl2  # Devrait afficher SDL2 2.0.8+

# Étape 5 : Cloner le projet
git clone https://github.com/votre-username/snake-game.git
cd snake-game

# Étape 6 : Compiler le projet
make clean    # Nettoyer d'éventuels fichiers précédents
make          # Compiler

# Étape 7 : Tester l'exécution
./bin/snake_game
```

### Installation sur Kali Linux (Spécifique)

Kali Linux utilise les mêmes commandes qu'Ubuntu/Debian, mais assurez-vous d'avoir les dépôts complets :

```bash
# Vérifier les dépôts
cat /etc/apt/sources.list

# Si nécessaire, ajouter les dépôts principaux
sudo nano /etc/apt/sources.list
# Ajouter : deb http://http.kali.org/kali kali-rolling main contrib non-free

# Mettre à jour
sudo apt-get update

# Continuer avec l'installation normale
make install-deps
make
make run
```

## Installation sur Fedora

### Installation Complète

```bash
# Étape 1 : Mettre à jour le système
sudo dnf update -y

# Étape 2 : Installer les outils de développement
sudo dnf groupinstall -y "Development Tools"

# Étape 3 : Installer SDL2
sudo dnf install -y SDL2-devel pkg-config

# Étape 4 : Vérifier les installations
gcc --version
pkg-config --modversion sdl2

# Étape 5 : Cloner et compiler
git clone https://github.com/votre-username/snake-game.git
cd snake-game
make
./bin/snake_game
```

## Installation sur Arch Linux

### Installation Complète

```bash
# Étape 1 : Mettre à jour le système
sudo pacman -Syu

# Étape 2 : Installer les dépendances
sudo pacman -S base-devel sdl2 pkg-config git

# Étape 3 : Cloner et compiler
git clone https://github.com/votre-username/snake-game.git
cd snake-game
make
./bin/snake_game
```

## Compilation Manuelle

Si vous préférez compiler manuellement sans Makefile :

```bash
# Créer les répertoires
mkdir -p build bin

# Compiler les fichiers objets
gcc -Wall -Wextra -O2 -Iinclude -c src/colors.c -o build/colors.o
gcc -Wall -Wextra -O2 -Iinclude -c src/graphics.c -o build/graphics.o
gcc -Wall -Wextra -O2 -Iinclude -c src/snake.c -o build/snake.o
gcc -Wall -Wextra -O2 -Iinclude -c src/food.c -o build/food.o
gcc -Wall -Wextra -O2 -Iinclude -c src/game_logic.c -o build/game_logic.o
gcc -Wall -Wextra -O2 -Iinclude -c src/ui.c -o build/ui.o
gcc -Wall -Wextra -O2 -Iinclude -c src/input.c -o build/input.o
gcc -Wall -Wextra -O2 -Iinclude -c src/main.c -o build/main.o

# Lier l'exécutable
gcc build/*.o -o bin/snake_game -lSDL2 -lm

# Exécuter
./bin/snake_game
```

## Vérification de l'Installation

### Vérifier les Dépendances

```bash
# Vérifier GCC
gcc --version
# Attendu : gcc (GCC) 7.0.0 ou supérieur

# Vérifier Make
make --version
# Attendu : GNU Make 4.0 ou supérieur

# Vérifier SDL2
pkg-config --modversion sdl2
# Attendu : 2.0.8 ou supérieur

# Vérifier les bibliothèques SDL2
pkg-config --libs sdl2
# Attendu : -lSDL2

# Utiliser la commande intégrée
cd snake-game
make check-deps
```

### Tester la Compilation

```bash
# Compiler en mode verbose
make clean
make CFLAGS="-Wall -Wextra -O2 -Iinclude -v"

# Vérifier l'exécutable
ls -lh bin/snake_game
# Devrait montrer un fichier d'environ 50-100 KB

# Vérifier les dépendances de l'exécutable
ldd bin/snake_game
# Devrait montrer libSDL2-2.0.so.0 et autres bibliothèques
```

### Premier Lancement

```bash
# Lancer le jeu
./bin/snake_game

# Vérifier la sortie console
# Attendu :
# === Jeu du Serpent ===
# Initialisation...
# Fenetre creee: 800x600
# Grille: 40x30 cellules de 20px
# Jeu initialise
# ...
```

## Résolution de Problèmes

### Problème : SDL2 non trouvé

**Symptôme** :
```
fatal error: SDL2/SDL.h: No such file or directory
```

**Solution** :
```bash
# Ubuntu/Debian/Kali
sudo apt-get install libsdl2-dev

# Fedora
sudo dnf install SDL2-devel

# Arch
sudo pacman -S sdl2
```

### Problème : pkg-config non trouvé

**Symptôme** :
```
bash: pkg-config: command not found
```

**Solution** :
```bash
# Ubuntu/Debian/Kali
sudo apt-get install pkg-config

# Fedora
sudo dnf install pkgconfig

# Arch
sudo pacman -S pkg-config
```

### Problème : GCC non trouvé

**Symptôme** :
```
bash: gcc: command not found
```

**Solution** :
```bash
# Ubuntu/Debian/Kali
sudo apt-get install build-essential

# Fedora
sudo dnf groupinstall "Development Tools"

# Arch
sudo pacman -S base-devel
```

### Problème : Erreur de liaison SDL2

**Symptôme** :
```
error while loading shared libraries: libSDL2-2.0.so.0
```

**Solution** :
```bash
# Mettre à jour le cache des bibliothèques
sudo ldconfig

# Ou installer les bibliothèques runtime
sudo apt-get install libsdl2-2.0-0  # Ubuntu/Debian
```

### Problème : Fenêtre ne s'affiche pas

**Symptôme** : Le programme se lance mais aucune fenêtre n'apparaît

**Solution** :
```bash
# Vérifier le serveur X
echo $DISPLAY
# Devrait afficher ":0" ou similaire

# Si vide, relancer X ou utiliser
export DISPLAY=:0

# Vérifier les permissions
xhost +local:
```

### Problème : Compilation échoue avec erreurs

**Solution** :
```bash
# Nettoyer complètement
make clean
rm -rf build bin

# Recompiler avec informations de débogage
make CFLAGS="-Wall -Wextra -g -Iinclude" LDFLAGS="-lSDL2 -lm -v"

# Vérifier les messages d'erreur détaillés
```

### Problème : Performances faibles

**Solutions** :
```bash
# 1. Compiler en mode optimisé
make clean
make CFLAGS="-Wall -O3 -Iinclude"

# 2. Vérifier l'accélération matérielle
glxinfo | grep "direct rendering"
# Devrait afficher : direct rendering: Yes

# 3. Réduire la résolution dans include/config.h
# Modifier WINDOW_WIDTH et WINDOW_HEIGHT
```

## Installation pour le Développement

Si vous souhaitez modifier le code :

```bash
# Installer des outils supplémentaires
sudo apt-get install -y \
    git \
    gdb \
    valgrind \
    clang-format \
    cppcheck

# Compiler en mode debug
make clean
make CFLAGS="-Wall -Wextra -g -DDEBUG -Iinclude"

# Déboguer avec GDB
gdb ./bin/snake_game

# Vérifier les fuites mémoire
valgrind --leak-check=full ./bin/snake_game

# Formater le code
find src include -name '*.c' -o -name '*.h' | xargs clang-format -i

# Analyse statique
cppcheck --enable=all src/
```

## Désinstallation

```bash
# Nettoyer les fichiers de compilation
cd snake-game
make clean

# Supprimer le dépôt
cd ..
rm -rf snake-game

# Désinstaller SDL2 (optionnel, si vous ne l'utilisez plus)
# Ubuntu/Debian/Kali
sudo apt-get remove libsdl2-dev

# Fedora
sudo dnf remove SDL2-devel

# Arch
sudo pacman -R sdl2
```

## Support et Aide

Si vous rencontrez des problèmes non couverts par ce guide :

1. **Vérifier les Issues GitHub** : [github.com/votre-username/snake-game/issues](https://github.com/votre-username/snake-game/issues)
2. **Créer une nouvelle Issue** avec :
   - Votre distribution Linux et version
   - La commande exacte qui échoue
   - Le message d'erreur complet
   - La sortie de `make check-deps`

## Mises à Jour

Pour mettre à jour vers la dernière version :

```bash
cd snake-game
git pull origin main
make rebuild
./bin/snake_game
```

---

**Installation réussie ?** Lancez `make run` et profitez du jeu ! 🐍🎮
