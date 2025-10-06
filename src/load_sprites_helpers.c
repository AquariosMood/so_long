/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_sprites_helpers.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/17 15:18:02 by crios             #+#    #+#             */
/*   Updated: 2024/09/17 15:18:29 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

static int	check_loaded_images(t_game *game)
{
	return (game->wall_img && game->player_img && game->player_img_left
		&& game->player_img_right && game->player_img_up
		&& game->player_img_down && game->empty_img && game->item_img
		&& game->exit_img);
}

static void	destroy_loaded_images(t_game *game)
{
	if (game->wall_img)
		mlx_destroy_image(game->mlx, game->wall_img);
	if (game->player_img)
		mlx_destroy_image(game->mlx, game->player_img);
	if (game->player_img_left)
		mlx_destroy_image(game->mlx, game->player_img_left);
	if (game->player_img_right)
		mlx_destroy_image(game->mlx, game->player_img_right);
	if (game->player_img_up)
		mlx_destroy_image(game->mlx, game->player_img_up);
	if (game->player_img_down)
		mlx_destroy_image(game->mlx, game->player_img_down);
	if (game->empty_img)
		mlx_destroy_image(game->mlx, game->empty_img);
	if (game->item_img)
		mlx_destroy_image(game->mlx, game->item_img);
	if (game->exit_img)
		mlx_destroy_image(game->mlx, game->exit_img);
}

int	load_sprites(t_game *game)
{
	load_wall_image(game);
	load_player_images(game);
	load_empty_image(game);
	load_item_and_exit_images(game);
	if (!check_loaded_images(game))
	{
		destroy_loaded_images(game);
		return (-1);
	}
	return (0);
}
