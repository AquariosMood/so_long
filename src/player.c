/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/06 14:13:08 by crios             #+#    #+#             */
/*   Updated: 2024/09/19 12:52:58 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	draw_player(t_game *game)
{
	int	old_y;
	int	new_y;
	int	old_x;
	int	new_x;

	if (!game->player_img || !game->empty_img)
	{
		ft_printf("%s", "Error:\nplayer_img or empty_img is not loaded.\n");
		return ;
	}
	old_x = game->old_player_x * TILE_SIZE_REDUCED;
	old_y = game->old_player_y * TILE_SIZE_REDUCED;
	new_x = game->player_x * TILE_SIZE_REDUCED;
	new_y = game->player_y * TILE_SIZE_REDUCED;
	mlx_put_image_to_window(game->mlx, game->window, game->empty_img, old_x,
		old_y);
	mlx_put_image_to_window(game->mlx, game->window, game->player_img, new_x,
		new_y);
	game->old_player_x = game->player_x;
	game->old_player_y = game->player_y;
}

void	move_player(t_game *game, int dx, int dy)
{
	int		new_x;
	int		new_y;
	char	next_tile;

	new_x = game->player_x + dx;
	new_y = game->player_y + dy;
	if (new_x >= 0 && new_x < game->map_width && new_y >= 0
		&& new_y < game->map_height)
	{
		next_tile = game->map[new_y][new_x];
		if (next_tile != '1' && next_tile != '2')
		{
			game->player_x = new_x;
			game->player_y = new_y;
		}
	}
	draw_player(game);
}
