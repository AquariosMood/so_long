/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_game_resources.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/17 15:07:15 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 13:41:38 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

static void	free_image_resource(void *img, void *mlx)
{
	if (img)
	{
		mlx_destroy_image(mlx, img);
	}
}

static void	free_all_images(t_game *game)
{
	free_image_resource(game->player_img, game->mlx);
	free_image_resource(game->player_img_left, game->mlx);
	free_image_resource(game->player_img_right, game->mlx);
	free_image_resource(game->player_img_up, game->mlx);
	free_image_resource(game->player_img_down, game->mlx);
	free_image_resource(game->player_img_neutral, game->mlx);
	free_image_resource(game->item_img, game->mlx);
	free_image_resource(game->exit_img, game->mlx);
	free_image_resource(game->wall_img, game->mlx);
	free_image_resource(game->empty_img, game->mlx);
	free_image_resource(game->obstacle_img, game->mlx);
}

static void	free_window_and_mlx(t_game *game)
{
	if (game->window)
	{
		mlx_destroy_window(game->mlx, game->window);
		game->window = NULL;
	}
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
}

void	free_map_resources(t_game *game)
{
	int	i;

	i = 0;
	if (game->map)
	{
		while (i < game->map_height / TILE_SIZE)
		{
			free(game->map[i]);
			game->map[i] = NULL;
			i++;
		}
		free(game->map);
		game->map = NULL;
	}
}

void	free_game_resources(t_game *game)
{
	if (game->keys)
	{
		free(game->keys);
		game->keys = NULL;
	}
	free_all_images(game);
	free_window_and_mlx(game);
	free_map_resources(game);
}
