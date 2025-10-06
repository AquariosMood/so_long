/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_images.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 18:02:39 by crios             #+#    #+#             */
/*   Updated: 2024/09/17 15:23:23 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	*load_and_resize_image(t_game *game, const char *filepath,
		int new_width, int new_height)
{
	void					*img;
	t_resize_image_params	resize_params;
	void					*resized_img;
	int						img_width;
	int						img_height;

	img = load_image(game, filepath, &img_width, &img_height);
	if (!img)
		return (NULL);
	resize_params.mlx = game->mlx;
	resize_params.img = img;
	resize_params.original_width = img_width;
	resize_params.original_height = img_height;
	resize_params.new_width = new_width;
	resize_params.new_height = new_height;
	resize_params.filepath = filepath;
	resized_img = resize_image_utils(&resize_params);
	if (!resized_img)
	{
		mlx_destroy_image(game->mlx, img);
		return (NULL);
	}
	mlx_destroy_image(game->mlx, img);
	return (resized_img);
}

void	*load_image(t_game *game, const char *filepath, int *img_width,
		int *img_height)
{
	void	*img;

	img = mlx_xpm_file_to_image(game->mlx, (char *)filepath, img_width,
			img_height);
	if (!img)
	{
		ft_printf("%s", "Error loading image: %s\n", filepath);
		return (NULL);
	}
	return (img);
}

void	*resize_image_utils(t_resize_image_params *params)
{
	t_ResizeSpriteParams	sprite_params;
	void					*resized_img;

	sprite_params.mlx = params->mlx;
	sprite_params.img = params->img;
	sprite_params.original_width = params->original_width;
	sprite_params.original_height = params->original_height;
	sprite_params.new_width = params->new_width;
	sprite_params.new_height = params->new_height;
	resized_img = resize_sprite(sprite_params);
	if (!resized_img)
	{
		ft_printf("%s", "Error resizing image: %s\n", params->filepath);
		mlx_destroy_image(params->mlx, params->img);
		params->img = NULL;
		return (NULL);
	}
	return (resized_img);
}

void	load_player_images(t_game *game)
{
	load_and_check_image(game, "assets/player.xpm", &game->player_img,
		"player image");
	load_and_check_image(game, "assets/player_left.xpm", &game->player_img_left,
		"player left image");
	load_and_check_image(game, "assets/player_right.xpm",
		&game->player_img_right, "player right image");
	load_and_check_image(game, "assets/player_up.xpm", &game->player_img_up,
		"player up image");
	load_and_check_image(game, "assets/player_down.xpm", &game->player_img_down,
		"player down image");
}
