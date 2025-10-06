/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_tile_char.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/17 14:51:37 by crios             #+#    #+#             */
/*   Updated: 2024/09/19 14:28:02 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

static void	handle_player_tile(t_game *game, int tile_x, int tile_y)
{
	if (game->player_x != -1 && game->player_y != -1)
	{
		ft_printf("%s", "Error:\nMultiple players ('P') found on the map.\n");
		free_game_resources(game);
		exit(EXIT_FAILURE);
	}
	game->player_x = tile_x;
	game->player_y = tile_y;
	game->old_player_x = tile_x;
	game->old_player_y = tile_y;
}

static void	handle_exit_tile(t_game *game)
{
	game->exit_count++;
	if (game->exit_count > 1)
	{
		ft_printf("%s", "Error:\nMultiple exits ('E') found on the map.\n");
		free_game_resources(game);
		exit(EXIT_FAILURE);
	}
}

static void	draw_tile_image(t_game *game, void *tile_img, int tile_x,
		int tile_y)
{
	t_DrawTileParams	params;

	params.mlx = game->mlx;
	params.window = game->window;
	params.tile_img = tile_img;
	params.x = tile_x;
	params.y = tile_y;
	draw_tile(params);
}

void	process_tile_char(t_game *game, char ch, int tile_x, int tile_y)
{
	void	*tile_img;

	tile_img = get_tile_image(game, ch);
	if (tile_img == NULL)
		return ;
	if (ch == 'P')
	{
		handle_player_tile(game, tile_x, tile_y);
	}
	else if (ch == 'E')
	{
		handle_exit_tile(game);
	}
	draw_tile_image(game, tile_img, tile_x, tile_y);
}
