/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/25 18:47:34 by crios             #+#    #+#             */
/*   Updated: 2024/09/23 11:56:12 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "../lib/inc/ft_printf.h"
# include "../lib/inc/libft.h"
# include "../minilibx/minilibx-linux/mlx.h"
# include <fcntl.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

# define TILE_SIZE 64
# define PLAYER_SIZE 64
# define TILE_SIZE_REDUCED 21
# define MAX_LINES 1000

// key binding
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_UP 65362
# define KEY_DOWN 65364

typedef struct s_game
{
	void		*mlx;
	void		*window;
	void		*player_img;
	void		*wall_img;
	void		*empty_img;
	void		*obstacle_img;
	int			map_width;
	int			map_height;
	int			player_x;
	int			player_y;
	char		**map;
	int			win_width;
	int			win_height;
	int			old_player_x;
	int			old_player_y;
	int			*keys;
	void		*player_img_left;
	void		*player_img_right;
	void		*player_img_up;
	void		*player_img_down;
	void		*player_img_neutral;
	int			player_width;
	int			player_height;
	void		*item_img;
	void		*exit_img;
	int			items_collected;
	int			total_items;
	int			is_loaded;
	int			total_moves;
	int			exit_count;
}				t_game;

typedef struct DrawBackgroundParams
{
	void		*mlx;
	void		*window;
	const char	*background_file;
	int			win_width;
	int			win_height;
}				t_DrawBackgroundParams;

typedef struct ResizeSpriteParam
{
	void		*mlx;
	void		*img;
	int			original_width;
	int			original_height;
	int			new_width;
	int			new_height;
}				t_ResizeSpriteParams;

typedef struct ImageDat
{
	char		*img_data;
	char		*new_img_data;
	int			img_line_size;
	int			new_img_line_size;
	int			img_bits_per_pixel;
	int			new_img_bits_per_pixel;
}				t_ImageData;

typedef struct CalculateNewPositionParams
{
	int			keycode;
	t_game		*game;
	int			*new_x;
	int			*new_y;
	void		**new_player_img;
}				t_CalculateNewPositionParams;

typedef struct ImageAssets
{
	void		*wall_img;
	void		*empty_img;
	void		*obstacle_img;
	void		*player_img;
	void		*item_img;
	void		*exit_img;
	void		*player_img_left;
	void		*player_img_right;
	void		*player_img_up;
	void		*player_img_down;
}				t_ImageAssets;

typedef struct DrawTileParams
{
	void		*mlx;
	void		*window;
	void		*tile_img;
	int			x;
	int			y;
}				t_DrawTileParams;

typedef struct s_draw_background_image_params
{
	void		*mlx;
	void		*window;
	void		*background_img;
	int			img_width;
	int			img_height;
	int			win_width;
	int			win_height;
}				t_draw_background_image_params;

typedef struct s_resize_image_params
{
	void		*mlx;
	void		*img;
	int			original_width;
	int			original_height;
	int			new_width;
	int			new_height;
	const char	*filepath;
}				t_resize_image_params;

typedef struct s_game_params
{
	const char	*map_file;
	const char	*background_file;
	int			map_width;
	int			map_height;
}				t_game_params;

typedef struct s_Point
{
	int			x;
	int			y;
}				t_Point;

typedef struct s_Game
{
	char		map[1024][1024];
	int			width;
	int			height;
	t_Point		player;
	t_Point		exit;
	int			total_items;
}				t_Game;

typedef struct s_MapSizeInfo
{
	int			current_width;
	int			max_width;
	int			num_lines;
}				t_MapSizeInfo;

typedef struct s_bfs
{
	int			**queue;
	int			*front;
	int			*rear;
	bool		**visited;
	char		target;
	int			directions[4][2];
}				t_bfs;

typedef struct s_map_info
{
	int			file;
	int			lines;
	int			max_width;
}				t_map_info;

// init program
int				init_game_structure(t_game *game, const char *map_file,
					int *map_width, int *map_height);
int				init_minilibx(t_game *game, int map_width, int map_height);
int				load_resources(t_game *game, t_DrawBackgroundParams *params,
					const char *map_file);
void			set_up_hooks(t_game *game);
void			adjust_window_size(t_game *game, int map_width, int map_height);
int				open_ber_file(const char *filename);

// window
int				initialize_game(t_game *game);
int				calculate_map_dimensions(int file, int *lines, int *max_width);
int				get_map_size(const char *filename, int *map_width,
					int *map_height);
void			handle_character(char ch, int *current_width, int *max_width,
					int *num_lines);
int				calculate_map_size(int file, int *width, int *height);
int				close_window(void *param);

// map
int				load_map(t_game *game, const char *filename);
void			process_tile_char(t_game *game, char ch, int tile_x,
					int tile_y);
int				read_and_draw_map(t_game *game, int file);
void			*get_tile_image(t_game *game, char ch);
void			free_map_resources(t_game *game);

// draw background
int				draw_background(t_DrawBackgroundParams params);
int				draw_map(t_game *game, const char *filename);
void			draw_background_image(t_draw_background_image_params params);

// load
void			*load_background_image(void *mlx, const char *background_file,
					int *img_width, int *img_height);
void			load_and_check_image(t_game *game, const char *path,
					void **img_ptr, const char *img_name);
void			*load_and_resize_image(t_game *game, const char *filepath,
					int new_width, int new_height);
void			load_player_images(t_game *game);

// resize
void			*resize_sprite(t_ResizeSpriteParams params);
void			resize_image(t_ResizeSpriteParams params, t_ImageData data);
void			*resize_image_utils(t_resize_image_params *params);

// checks
bool			is_map_closed(t_game *game);
bool			check_map_is_rectangle(t_game *game);
bool			check_items_and_exit_accessibility(t_game *game);
bool			is_valid_point(t_game *game, int x, int y);

// bfs
bool			bfs(t_game *game, int start_x, int start_y, char target);
int				**initialize_queue(t_game *game);
bool			**initialize_visited(t_game *game);
void			free_queue(int **queue);
void			free_visited(bool **visited, int map_height);
void			add_to_queue(int **queue, int *rear, int x, int y);
bool			bfs_search(t_game *game, t_bfs *bfs);
void			process_neighbors(t_game *game, t_bfs *bfs, int x, int y);
bool			bfs_wrapper(t_game *game, int start_x, int start_y,
					char target);
void			check_exit_reachability_main(t_game *game);
void			prepare_bfs(t_game *game, t_bfs *bfs, char target);

// load sprites
int				load_sprites(t_game *game);
void			*load_image(t_game *game, const char *filepath, int *img_width,
					int *img_height);
void			load_wall_image(t_game *game);
void			load_empty_image(t_game *game);
void			load_item_and_exit_images(t_game *game);

// draw
void			draw_tile(t_DrawTileParams params);

// player
void			draw_player(t_game *game);
void			move_player(t_game *game, int new_x, int new_y);

// controls
int				handle_key(int keycode, t_game *game);
int				can_move(t_game *game, int x, int y);
int				update_game(t_game *game);

// update player position
void			update_player_position(t_game *game, int new_x, int new_y,
					void *player_img);
void			update_old_position(t_game *game);
void			handle_item_collection(t_game *game, int new_x, int new_y);
void			handle_exit_reached(t_game *game, int new_x, int new_y);
void			update_new_position(t_game *game, int new_x, int new_y,
					void *player_img);

// items
void			count_total_items(t_game *game);

// utils
void			free_sprites(t_game *game);
void			free_game_resources(t_game *game);
ssize_t			get_next_line(int fd, char *buffer, size_t size);
void			run_game(t_game *game, t_DrawBackgroundParams *bg_params,
					const char *map_file);
int				open_and_calculate_dimensions(t_game *game,
					const char *filename,
					t_map_info *map_info);
int				allocate_and_load_map(t_game *game, t_map_info *map_info);
int				finalize_and_validate_map(t_game *game, int max_width,
					int lines);
int				open_map_file(const char *filename);
int				finalize_map_setup(t_game *game, int max_width, int lines);
void			load_map_data(t_game *game, int file, int lines, int max_width);
int				allocate_map_memory(t_game *game, int lines, int max_width);

#endif