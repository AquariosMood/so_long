/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_map_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/17 14:46:40 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 14:15:39 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

static void	initialize_game_vars(t_game *game)
{
	game->player_x = -1;
	game->player_y = -1;
	game->exit_count = 0;
}

static int	process_map_characters(t_game *game, int file)
{
	int		tile_x;
	int		tile_y;
	char	ch;

	tile_x = 0;
	tile_y = 0;
	while (read(file, &ch, 1) == 1)
	{
		if (ch == '\n')
		{
			tile_x = 0;
			tile_y++;
		}
		else
		{
			process_tile_char(game, ch, tile_x, tile_y);
			tile_x++;
		}
	}
	return (0);
}

static int	validate_map(t_game *game)
{
	if (game->player_x == -1 || game->player_y == -1)
	{
		ft_printf("%s", "Error:\nNo player ('P') found on the map.\n");
		free_game_resources(game);
		exit(0);
	}
	if (game->exit_count == 0)
	{
		ft_printf("%s", "Error:\nNo exit ('E') found on the map.\n");
		free_game_resources(game);
		exit(0);
	}
	if (!check_items_and_exit_accessibility(game))
	{
		free_game_resources(game);
		exit(0);
	}
	return (0);
}

int	read_and_draw_map(t_game *game, int file)
{
	initialize_game_vars(game);
	if (process_map_characters(game, file) == -1)
		return (-1);
	if (validate_map(game) == -1)
	{
		free_game_resources(game);
		close(file);
		exit(0);
	}
	return (0);
}
