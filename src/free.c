/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 15:38:13 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 13:08:38 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	free_sprite(void *mlx, void **img)
{
	if (*img)
	{
		mlx_destroy_image(mlx, *img);
		*img = NULL;
	}
}

void	free_sprites(t_game *game)
{
	free_sprite(game->mlx, &game->wall_img);
	free_sprite(game->mlx, &game->empty_img);
	free_sprite(game->mlx, &game->item_img);
	free_sprite(game->mlx, &game->exit_img);
	free_sprite(game->mlx, &game->player_img);
	free_sprite(game->mlx, &game->player_img_left);
	free_sprite(game->mlx, &game->player_img_right);
	free_sprite(game->mlx, &game->player_img_up);
	free_sprite(game->mlx, &game->player_img_down);
}
