# Nom de l'exécutable
NAME = so_long

# Dossiers
SRC_DIR = src
OBJ_DIR = obj
LIBMLX_DIR = minilibx/minilibx-linux
LIB_DIR = lib

# Options de compilation
CFLAGS = -g -I/usr/local/include -I/usr/include/GLES3 -I$(LIBMLX_DIR) -I$(LIB_DIR)
LDFLAGS = -L$(LIBMLX_DIR) -L$(LIB_DIR) -lmlx -lft -lXext -lX11 -lGL -lm -lz

# Dépendances automatiques
SRC_FILES := $(wildcard $(SRC_DIR)/*.c)
OBJ_FILES := $(SRC_FILES:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Règle principale
$(NAME): $(OBJ_FILES) $(LIBMLX_DIR)/libmlx.a
	$(CC) -o $(NAME) $(OBJ_FILES) $(LDFLAGS)

# Compilation des fichiers .o dans obj/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Compilation de la librairie minilibx
$(LIBMLX_DIR)/libmlx.a: $(LIBMLX_DIR)/libmlx.a
	@echo "Building minilibx library..."
	@make -C $(LIBMLX_DIR)

# Nettoyage des fichiers objets et de l'exécutable
clean:
	rm -rf $(OBJ_DIR)
	@make -C $(LIBMLX_DIR) clean

fclean: clean
	rm -f $(NAME)

# Recompilation complète
re: fclean $(NAME)

.PHONY: all clean fclean re
