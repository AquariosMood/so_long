/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_sprites.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 13:59:15 by crios             #+#    #+#             */
/*   Updated: 2024/09/19 12:58:54 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	load_and_check_image(t_game *game, const char *path, void **img_ptr,
		const char *img_name)
{
	void	*old_img;

	old_img = *img_ptr;
	*img_ptr = load_and_resize_image(game, path, TILE_SIZE_REDUCED,
			TILE_SIZE_REDUCED);
	if (!*img_ptr)
	{
		ft_printf("%s", "Error loading and resizing %s\n", img_name);
	}
	if (old_img)
	{
		mlx_destroy_image(game->mlx, old_img);
	}
}

void	load_wall_image(t_game *game)
{
	game->wall_img = load_and_resize_image(game, "assets/wall.xpm",
			TILE_SIZE_REDUCED, TILE_SIZE_REDUCED);
	if (!game->wall_img)
	{
		ft_printf("%s", "Error loading and resizing wall image\n");
	}
}

void	load_empty_image(t_game *game)
{
	game->empty_img = load_and_resize_image(game, "assets/empty.xpm",
			TILE_SIZE_REDUCED, TILE_SIZE_REDUCED);
	if (!game->empty_img)
	{
		ft_printf("%s", "Error loading and resizing empty image\n");
	}
}

void	load_item_and_exit_images(t_game *game)
{
	game->item_img = load_and_resize_image(game, "assets/item.xpm",
			TILE_SIZE_REDUCED, TILE_SIZE_REDUCED);
	if (!game->item_img)
	{
		ft_printf("%s", "Error loading and resizing item image\n");
	}
	game->exit_img = load_and_resize_image(game, "assets/exit.xpm",
			TILE_SIZE_REDUCED, TILE_SIZE_REDUCED);
	if (!game->exit_img)
	{
		ft_printf("%s", "Error loading and resizing exit image\n");
	}
}
