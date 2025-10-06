/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   border_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/09 13:55:12 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 12:21:23 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

bool	check_top_and_bottom_rows(t_game *game)
{
	int	x;
	int	width;

	x = 0;
	width = ft_strlen(game->map[0]);
	while (x < width)
	{
		if (game->map[0][x] != '1' || game->map[game->map_height / TILE_SIZE
			- 1][x] != '1')
		{
			ft_printf("%s", "Error:\nMap is not closed at top or bottom row\n");
			return (false);
		}
		x++;
	}
	return (true);
}

bool	check_left_and_right_columns(t_game *game)
{
	int	y;
	int	height;
	int	width;

	y = 0;
	height = game->map_height / TILE_SIZE;
	width = ft_strlen(game->map[0]);
	while (y < height)
	{
		if (game->map[y][0] != '1' || game->map[y][width - 1] != '1')
		{
			ft_printf("%s", "Error:\nMap is not closed\n");
			free_game_resources(game);
			exit(0);
		}
		y++;
	}
	return (true);
}

bool	is_map_closed(t_game *game)
{
	int	width;
	int	height;

	width = ft_strlen(game->map[0]);
	height = game->map_height / TILE_SIZE;
	if (width < 3 && height < 5 || height < 3 && width < 5)
	{
		ft_printf("%s", "Error:\nInvalid map dimensions.\n");
		return (false);
	}
	if (!check_map_is_rectangle(game))
	{
		return (false);
	}
	if (!check_top_and_bottom_rows(game) || !check_left_and_right_columns(game))
	{
		return (false);
	}
	return (true);
}
