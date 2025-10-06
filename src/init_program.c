/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_program.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 18:43:53 by crios             #+#    #+#             */
/*   Updated: 2024/09/23 11:56:29 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	init_game_structure(t_game *game, const char *map_file, int *map_width,
		int *map_height)
{
	ft_memset(game, 0, sizeof(t_game));
	if (get_map_size(map_file, map_width, map_height) != 0)
	{
		ft_printf("%s", "Error: get_map_size failed\n");
		return (EXIT_FAILURE);
	}
	game->keys = malloc(256 * sizeof(int));
	if (game->keys == NULL)
	{
		ft_printf("%s", "Error: malloc failed for keys\n");
		return (EXIT_FAILURE);
	}
	ft_memset(game->keys, 0, 256 * sizeof(int));
	return (EXIT_SUCCESS);
}

int	init_minilibx(t_game *game, int map_width, int map_height)
{
	int	window_width;
	int	window_height;

	game->mlx = mlx_init();
	if (game->mlx == NULL)
	{
		ft_printf("%s", "Error: mlx_init failed\n");
		return (-1);
	}
	window_width = map_width * TILE_SIZE;
	window_height = map_height * TILE_SIZE;
	adjust_window_size(game, window_width, window_height);
	game->window = mlx_new_window(game->mlx, game->win_width, game->win_height,
			"So Long");
	if (game->window == NULL)
	{
		ft_printf("%s", "Error: mlx_new_window failed\n");
		free_game_resources(game);
		return (-1);
	}
	return (0);
}

int	load_resources(t_game *game, t_DrawBackgroundParams *params,
		const char *map_file)
{
	if (draw_background(*params) != 0)
		exit(0);
	if (load_sprites(game) != 0)
		exit(0);
	if (load_map(game, map_file) != 0)
		exit(0);
	if (draw_map(game, map_file) != 0)
		exit(0);
	return (EXIT_SUCCESS);
}

void	set_up_hooks(t_game *game)
{
	mlx_hook(game->window, 17, 0, close_window, game);
	mlx_hook(game->window, 2, 1L << 0, handle_key, game);
}
