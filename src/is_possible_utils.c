/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_possible_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/17 15:24:23 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 13:41:05 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

static int	find_exit_coordinates(t_game *game, int *exit_x, int *exit_y)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map_height / TILE_SIZE)
	{
		x = 0;
		while (x < game->map_width / TILE_SIZE)
		{
			if (game->map[y][x] == 'E')
			{
				*exit_x = x;
				*exit_y = y;
				return (1);
			}
			x++;
		}
		y++;
	}
	return (0);
}

static void	check_exit_reachability(t_game *game, int exit_x, int exit_y)
{
	if (!bfs_wrapper(game, game->player_x, game->player_y, 'E'))
	{
		ft_printf("%s", "Error: Exit ('E') is not reachable.\n");
		free_game_resources(game);
		exit(EXIT_FAILURE);
	}
}

void	check_exit_reachability_main(t_game *game)
{
	int	exit_x;
	int	exit_y;

	exit_x = -1;
	exit_y = -1;
	if (find_exit_coordinates(game, &exit_x, &exit_y))
		check_exit_reachability(game, exit_x, exit_y);
}
