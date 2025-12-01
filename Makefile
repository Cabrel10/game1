# Makefile pour le Jeu du Serpent
# Compatible avec Ubuntu, Kali Linux et autres distributions Linux

# Compilateur et flags
CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude
LDFLAGS = -lSDL2 -lm

# Répertoires
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin

# Nom de l'exécutable
TARGET = $(BIN_DIR)/snake_game

# Fichiers sources et objets
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

# Couleurs pour les messages
COLOR_RESET = \033[0m
COLOR_GREEN = \033[32m
COLOR_YELLOW = \033[33m
COLOR_BLUE = \033[34m

# Règle par défaut
all: directories $(TARGET)
	@echo "$(COLOR_GREEN)✓ Compilation terminée avec succès!$(COLOR_RESET)"
	@echo "$(COLOR_BLUE)Exécutez: ./$(TARGET)$(COLOR_RESET)"

# Créer les répertoires nécessaires
directories:
	@mkdir -p $(BUILD_DIR) $(BIN_DIR)

# Compiler l'exécutable
$(TARGET): $(OBJECTS)
	@echo "$(COLOR_YELLOW)Liaison de l'exécutable...$(COLOR_RESET)"
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)

# Compiler les fichiers objets
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "$(COLOR_YELLOW)Compilation de $<...$(COLOR_RESET)"
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyer les fichiers compilés
clean:
	@echo "$(COLOR_YELLOW)Nettoyage des fichiers de compilation...$(COLOR_RESET)"
	rm -rf $(BUILD_DIR) $(BIN_DIR)
	@echo "$(COLOR_GREEN)✓ Nettoyage terminé$(COLOR_RESET)"

# Recompiler complètement
rebuild: clean all

# Installer les dépendances (nécessite sudo)
install-deps:
	@echo "$(COLOR_YELLOW)Installation des dépendances SDL2...$(COLOR_RESET)"
	@if command -v apt-get > /dev/null; then \
		echo "Détection d'un système basé sur Debian/Ubuntu..."; \
		sudo apt-get update && sudo apt-get install -y libsdl2-dev; \
	elif command -v dnf > /dev/null; then \
		echo "Détection d'un système basé sur Fedora..."; \
		sudo dnf install -y SDL2-devel; \
	elif command -v pacman > /dev/null; then \
		echo "Détection d'un système basé sur Arch..."; \
		sudo pacman -S --noconfirm sdl2; \
	else \
		echo "$(COLOR_YELLOW)⚠ Gestionnaire de paquets non reconnu$(COLOR_RESET)"; \
		echo "Veuillez installer manuellement libsdl2-dev"; \
	fi
	@echo "$(COLOR_GREEN)✓ Installation des dépendances terminée$(COLOR_RESET)"

# Exécuter le jeu
run: all
	@echo "$(COLOR_BLUE)Lancement du jeu...$(COLOR_RESET)"
	./$(TARGET)

# Vérifier les dépendances
check-deps:
	@echo "$(COLOR_YELLOW)Vérification des dépendances...$(COLOR_RESET)"
	@command -v gcc > /dev/null || (echo "$(COLOR_YELLOW)⚠ GCC n'est pas installé$(COLOR_RESET)" && exit 1)
	@pkg-config --exists sdl2 || (echo "$(COLOR_YELLOW)⚠ SDL2 n'est pas installé. Exécutez: make install-deps$(COLOR_RESET)" && exit 1)
	@echo "$(COLOR_GREEN)✓ Toutes les dépendances sont présentes$(COLOR_RESET)"

# Afficher l'aide
help:
	@echo "$(COLOR_BLUE)=== Makefile du Jeu du Serpent ===$(COLOR_RESET)"
	@echo ""
	@echo "Commandes disponibles:"
	@echo "  $(COLOR_GREEN)make$(COLOR_RESET)              - Compiler le projet"
	@echo "  $(COLOR_GREEN)make run$(COLOR_RESET)          - Compiler et exécuter le jeu"
	@echo "  $(COLOR_GREEN)make clean$(COLOR_RESET)        - Nettoyer les fichiers de compilation"
	@echo "  $(COLOR_GREEN)make rebuild$(COLOR_RESET)      - Nettoyer et recompiler"
	@echo "  $(COLOR_GREEN)make install-deps$(COLOR_RESET) - Installer les dépendances (nécessite sudo)"
	@echo "  $(COLOR_GREEN)make check-deps$(COLOR_RESET)   - Vérifier les dépendances"
	@echo "  $(COLOR_GREEN)make help$(COLOR_RESET)         - Afficher cette aide"
	@echo ""
	@echo "$(COLOR_YELLOW)Prérequis:$(COLOR_RESET)"
	@echo "  - GCC (compilateur C)"
	@echo "  - SDL2 (Simple DirectMedia Layer 2)"
	@echo "  - make"
	@echo ""
	@echo "$(COLOR_YELLOW)Installation des prérequis sur Ubuntu/Kali:$(COLOR_RESET)"
	@echo "  sudo apt-get update"
	@echo "  sudo apt-get install build-essential libsdl2-dev"

# Déclarer les cibles qui ne sont pas des fichiers
.PHONY: all directories clean rebuild install-deps run check-deps help
