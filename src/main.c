/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 11:03:06 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 14:50:29 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	adjust_window_size(t_game *game, int map_width, int map_height)
{
	game->win_width = map_width / 6;
	game->win_height = map_height / 6;
}

void	init_game_params(t_game_params *params, const char *map_file)
{
	params->map_file = map_file;
	params->background_file = "assets/background.xpm";
	params->map_width = 0;
	params->map_height = 0;
}

void	init_background_params(t_DrawBackgroundParams *params, t_game *game,
		const char *background_file)
{
	params->mlx = game->mlx;
	params->window = game->window;
	params->background_file = background_file;
	params->win_width = game->win_width;
	params->win_height = game->win_height;
}

int	initialize_main(t_game *game, t_game_params *game_params,
		t_DrawBackgroundParams *bg_params, const char *map_file)
{
	int	file;

	file = open_ber_file(map_file);
	if (file < 0)
		return (EXIT_FAILURE);
	init_game_params(game_params, map_file);
	if (init_game_structure(game, game_params->map_file,
			&game_params->map_width, &game_params->map_height) != 0
		|| game_params->map_width == 0 || game_params->map_height == 0
		|| init_minilibx(game, game_params->map_width,
			game_params->map_height) != 0)
	{
		if (game_params->map_width == 0 || game_params->map_height == 0)
			ft_printf("Error:\nEmpty map\n");
		free_game_resources(game);
		return (EXIT_FAILURE);
	}
	init_background_params(bg_params, game, game_params->background_file);
	free_map_resources(game);
	if (load_resources(game, bg_params, game_params->map_file) != 0)
	{
		free_game_resources(game);
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

int	main(int argc, char **argv)
{
	t_game					game;
	t_game_params			game_params;
	t_DrawBackgroundParams	bg_params;

	if (argc < 2)
	{
		ft_printf("Error\n: Map file not provided.\n");
		return (EXIT_FAILURE);
	}
	if (initialize_main(&game, &game_params, &bg_params, argv[1]) != 0)
	{
		return (EXIT_FAILURE);
	}
	run_game(&game, &bg_params, game_params.map_file);
	free_game_resources(&game);
	return (EXIT_SUCCESS);
}
