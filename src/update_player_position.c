/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_player_position.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 14:41:37 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 13:31:04 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	update_player_position(t_game *game, int new_x, int new_y,
		void *player_img)
{
	update_old_position(game);
	handle_item_collection(game, new_x, new_y);
	handle_exit_reached(game, new_x, new_y);
	update_new_position(game, new_x, new_y, player_img);
}

void	update_old_position(t_game *game)
{
	int		old_pixel_x;
	int		old_pixel_y;
	char	current_tile;
	void	*tile_img;

	old_pixel_x = game->player_x * TILE_SIZE_REDUCED;
	old_pixel_y = game->player_y * TILE_SIZE_REDUCED;
	current_tile = game->map[game->player_y][game->player_x];
	if (current_tile == '1')
		tile_img = game->wall_img;
	else
		tile_img = game->empty_img;
	mlx_put_image_to_window(game->mlx, game->window, tile_img, old_pixel_x,
		old_pixel_y);
}

void	handle_item_collection(t_game *game, int new_x, int new_y)
{
	if (game->map[new_y][new_x] == 'C')
	{
		game->items_collected++;
		game->map[new_y][new_x] = '0';
		ft_printf("%s", "Item ramassé ! Total:");
		ft_printf("%d\n", game->items_collected, game->total_items);
	}
}

void	handle_exit_reached(t_game *game, int new_x, int new_y)
{
	if (game->map[new_y][new_x] == 'E')
	{
		if (game->items_collected == game->total_items)
		{
			ft_printf("%s", "Le joueur a atteint la sortie!\n");
			free_game_resources(game);
			exit(0);
		}
		else
		{
			ft_printf("%s", "Vous devez ramasser tous les items!\n");
		}
	}
}

void	update_new_position(t_game *game, int new_x, int new_y,
		void *player_img)
{
	int	new_pixel_x;
	int	new_pixel_y;

	new_pixel_x = new_x * TILE_SIZE_REDUCED;
	new_pixel_y = new_y * TILE_SIZE_REDUCED;
	game->player_x = new_x;
	game->player_y = new_y;
	mlx_put_image_to_window(game->mlx, game->window, player_img, new_pixel_x,
		new_pixel_y);
}
