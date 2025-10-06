/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   items.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:57:01 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 14:16:33 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

static int	count_items_on_map(t_game *game)
{
	int	total_items;
	int	y;
	int	x;

	total_items = 0;
	y = 0;
	while (y < game->map_height / TILE_SIZE)
	{
		x = 0;
		while (x < game->map_width / TILE_SIZE)
		{
			if (game->map[y][x] == 'C')
			{
				total_items++;
			}
			x++;
		}
		y++;
	}
	return (total_items);
}

void	count_total_items(t_game *game)
{
	int	total_items;

	total_items = count_items_on_map(game);
	if (total_items == 0)
	{
		ft_printf("%s", "Error:\nThere must be at least one item.\n");
		free_game_resources(game);
		exit(EXIT_FAILURE);
	}
	game->total_items = total_items;
	game->items_collected = 0;
	ft_printf("%s", "Total items on map:");
	ft_printf("%d\n", game->total_items);
}
