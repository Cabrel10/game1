# 🤝 Guide de Contribution - Jeu du Serpent

Merci de votre intérêt pour contribuer au projet Snake Game ! Ce guide vous aidera à contribuer efficacement.

## 📋 Table des Matières

- [Code de Conduite](#code-de-conduite)
- [Comment Contribuer](#comment-contribuer)
- [Standards de Code](#standards-de-code)
- [Process de Pull Request](#process-de-pull-request)
- [Conventions de Commit](#conventions-de-commit)
- [Tests](#tests)

## 🌟 Code de Conduite

En participant à ce projet, vous acceptez de respecter les principes suivants :

- ✅ Soyez respectueux et inclusif
- ✅ Acceptez les critiques constructives
- ✅ Concentrez-vous sur ce qui est meilleur pour la communauté
- ✅ Faites preuve d'empathie envers les autres membres

## 🚀 Comment Contribuer

### Rapporter des Bugs

1. Vérifiez que le bug n'a pas déjà été signalé dans les [Issues](https://github.com/Cabrel10/game1/issues)
2. Créez une nouvelle issue avec le label `bug`
3. Incluez :
   - Description claire du problème
   - Étapes pour reproduire
   - Comportement attendu vs réel
   - Version de l'OS et de SDL2
   - Captures d'écran si applicable

### Proposer des Fonctionnalités

1. Créez une issue avec le label `enhancement`
2. Décrivez clairement la fonctionnalité proposée
3. Expliquez pourquoi elle serait utile
4. Proposez une implémentation possible

### Soumettre des Changements

1. **Fork** le projet
2. **Clone** votre fork localement
3. **Créer** une branche pour vos modifications
4. **Développer** votre fonctionnalité ou correction
5. **Tester** vos modifications
6. **Commit** avec des messages clairs
7. **Push** vers votre fork
8. **Créer** une Pull Request

## 💻 Standards de Code

### Style de Code C

```c
// Indentation : 4 espaces (pas de tabs)
// Accolades style K&R
void function_name(int parameter) {
    if (condition) {
        // Code indenté
    }
}

// Noms de variables : snake_case
int variable_name = 0;

// Noms de fonctions : module_action
void snake_update(Snake* snake, float delta_time);

// Noms de structures : PascalCase
typedef struct {
    int x;
    int y;
} Position;

// Constantes : UPPER_SNAKE_CASE
#define MAX_SPEED 50
```

### Commentaires

```c
/* Commentaires de fonction en français */
/* Cette fonction met à jour la position du serpent */
void snake_update(Snake* snake, float delta_time) {
    // Commentaires internes en français
    if (!snake->is_alive) return;
    
    // Mettre à jour le timer
    snake->move_timer += delta_time;
}
```

### Organisation des Fichiers

- **Un module = Un fichier .c + Un fichier .h**
- Headers dans `include/`
- Implémentations dans `src/`
- Ordre des includes :
  1. Header correspondant
  2. Headers système
  3. Headers SDL2
  4. Headers du projet

```c
#include "module.h"          // Header correspondant
#include <stdio.h>           // Headers système
#include <SDL2/SDL.h>        // Headers SDL2
#include "config.h"          // Headers du projet
```

## 🔄 Process de Pull Request

### Avant de Soumettre

- [ ] Le code compile sans warnings
- [ ] Les tests passent (si applicables)
- [ ] Le code suit les standards du projet
- [ ] La documentation est à jour
- [ ] Les commentaires sont en français
- [ ] Le code est bien formaté

### Template de Pull Request

```markdown
## Description
[Description claire des modifications]

## Type de Changement
- [ ] Bug fix
- [ ] Nouvelle fonctionnalité
- [ ] Breaking change
- [ ] Documentation

## Tests Effectués
[Décrivez les tests réalisés]

## Screenshots
[Si applicable]

## Checklist
- [ ] Code compilé et testé
- [ ] Documentation mise à jour
- [ ] Pas de warnings de compilation
```

### Processus de Review

1. Au moins un reviewer doit approuver
2. Tous les commentaires doivent être résolus
3. CI/CD doit passer (si configuré)
4. Pas de conflits avec main

## 📝 Conventions de Commit

Utilisez le format [Conventional Commits](https://www.conventionalcommits.org/) :

```
<type>(<scope>): <description>

[corps optionnel]

[footer optionnel]
```

### Types de Commit

- `feat`: Nouvelle fonctionnalité
- `fix`: Correction de bug
- `docs`: Documentation uniquement
- `style`: Formatage (pas de changement de code)
- `refactor`: Refactoring
- `perf`: Amélioration de performance
- `test`: Ajout ou modification de tests
- `chore`: Tâches de maintenance

### Exemples

```bash
# Nouvelle fonctionnalité
git commit -m "feat(snake): add speed boost power-up"

# Correction de bug
git commit -m "fix(collision): resolve wall detection issue"

# Documentation
git commit -m "docs(readme): add installation guide for Fedora"

# Refactoring
git commit -m "refactor(ui): simplify HUD rendering logic"
```

## 🧪 Tests

### Tests Manuels Requis

Avant chaque PR, testez :

1. **Compilation** : `make clean && make`
2. **Lancement** : `./bin/snake_game`
3. **Gameplay** :
   - Déplacement du serpent dans toutes les directions
   - Consommation de nourriture
   - Collisions (murs, serpent)
   - Pause et reprise
   - Game over et restart
   - Transition de niveaux
4. **Performance** : Pas de lag, FPS stable

### Tests Automatisés (Futur)

Nous prévoyons d'ajouter :
- Tests unitaires avec CUnit
- Tests d'intégration
- CI/CD avec GitHub Actions

## 🏗️ Architecture du Projet

Respectez l'architecture modulaire existante :

```
Module Graphics    → Rendu SDL2
Module Colors      → Palette de couleurs
Module Snake       → Logique du serpent
Module Food        → Système de nourriture
Module Game Logic  → État du jeu
Module UI          → Interface utilisateur
Module Input       → Gestion des entrées
```

### Dépendances entre Modules

```
main.c
  ├── graphics.c
  ├── game_logic.c
  │   ├── snake.c
  │   │   └── colors.c
  │   └── food.c
  │       └── colors.c
  ├── ui.c
  │   └── graphics.c
  └── input.c
```

## 📚 Ressources Utiles

### Documentation
- [README.md](README.md) - Documentation principale
- [INSTALL.md](INSTALL.md) - Guide d'installation
- [QUICKSTART.md](QUICKSTART.md) - Démarrage rapide

### Liens Externes
- [SDL2 Documentation](https://wiki.libsdl.org/)
- [C Programming Guide](https://en.cppreference.com/w/c)
- [Git Best Practices](https://git-scm.com/book/en/v2)

## 🎯 Domaines de Contribution

Voici où vous pouvez aider :

### Priorité Haute
- Correction de bugs critiques
- Amélioration de la documentation
- Support multi-plateforme
- Optimisation de performance

### Priorité Moyenne
- Nouvelles fonctionnalités (obstacles, power-ups)
- Support audio avec SDL2_mixer
- Système de sauvegarde de scores
- Thèmes de couleurs alternatifs

### Priorité Basse
- Traductions
- Améliorations UI/UX
- Mode multijoueur
- Support manette de jeu

## 💬 Communication

- **Issues GitHub** : Pour bugs et suggestions
- **Pull Requests** : Pour soumettre du code
- **Discussions** : Pour questions générales

## 🏆 Reconnaissance

Tous les contributeurs sont reconnus dans la section "Contributors" du README.

Merci de contribuer au projet Snake Game ! 🐍✨

---

**Questions ?** N'hésitez pas à ouvrir une issue avec le label `question`.
