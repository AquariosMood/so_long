/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_possible.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 13:42:12 by crios             #+#    #+#             */
/*   Updated: 2024/09/19 15:24:59 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

bool	is_valid_point(t_game *game, int x, int y)
{
	return (x >= 0 && x < game->map_width / TILE_SIZE && y >= 0
		&& y < game->map_height / TILE_SIZE && game->map[y][x] != '1');
}

static void	reset_visited(bool **visited, int map_width, int map_height)
{
	int	i;

	i = 0;
	while (i < map_height)
	{
		ft_memset(visited[i], 0, map_width * sizeof(bool));
		i++;
	}
}

static void	check_item_reachability(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map_height / TILE_SIZE)
	{
		x = 0;
		while (x < game->map_width / TILE_SIZE)
		{
			if (game->map[y][x] == 'C')
			{
				if (!bfs_wrapper(game, game->player_x, game->player_y, 'C'))
				{
					ft_printf("%s", "Error:\nAn item ('C') is not reachable.\n",
						x, y);
					free_game_resources(game);
					exit(EXIT_FAILURE);
				}
			}
			x++;
		}
		y++;
	}
}

bool	check_items_and_exit_accessibility(t_game *game)
{
	check_item_reachability(game);
	check_exit_reachability_main(game);
	return (true);
}
