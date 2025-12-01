# 🚀 Démarrage Rapide - Jeu du Serpent

Guide de démarrage ultra-rapide pour commencer à jouer en moins de 5 minutes !

## Installation Express (Ubuntu/Kali/Debian)

```bash
# Copier-coller ces 4 lignes dans votre terminal :
git clone https://github.com/votre-username/snake-game.git
cd snake-game
make install-deps
make run
```

**C'est tout !** Le jeu devrait se lancer automatiquement. 🎮

## Commandes du Jeu

| Touche | Action |
|--------|--------|
| **↑ ↓ ← →** | Diriger le serpent |
| **ESPACE** | Commencer / Pause |
| **ESC** | Quitter |
| **R** | Rejouer (après Game Over) |

## Objectif

🍎 Mangez la nourriture pour grandir et marquer des points  
⚠️ Évitez les murs et votre propre queue  
🏆 Atteignez le score le plus élevé possible !

## Types de Nourriture

- 🔴 **Rouge** : +10 points (normale)
- 🟡 **Jaune** : +25 points (bonus)
- 🟣 **Violet** : -5 points (malus)

## Astuces

- 💡 La vitesse augmente tous les 20 points
- 💡 Planifiez vos mouvements à l'avance
- 💡 Utilisez les bords de l'écran prudemment
- 💡 Les niveaux supérieurs nécessitent plus de réflexes

## Problèmes ?

Si le jeu ne se lance pas :

```bash
# Vérifier les dépendances
make check-deps

# Réinstaller si nécessaire
make install-deps

# Recompiler
make rebuild
```

Pour plus de détails, consultez :
- 📖 [README.md](README.md) - Documentation complète
- 🔧 [INSTALL.md](INSTALL.md) - Guide d'installation détaillé

---

**Amusez-vous bien !** 🐍✨
