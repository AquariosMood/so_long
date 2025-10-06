/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/26 10:49:05 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 10:59:42 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	draw_background(t_DrawBackgroundParams params)
{
	int								img_width;
	int								img_height;
	void							*background_img;
	t_draw_background_image_params	draw_params;

	background_img = load_background_image(params.mlx, params.background_file,
			&img_width, &img_height);
	if (background_img == NULL)
		return (-1);
	draw_params.mlx = params.mlx;
	draw_params.window = params.window;
	draw_params.background_img = background_img;
	draw_params.img_width = img_width;
	draw_params.img_height = img_height;
	draw_params.win_width = params.win_width;
	draw_params.win_height = params.win_height;
	draw_background_image(draw_params);
	mlx_destroy_image(params.mlx, background_img);
	return (0);
}

void	*load_background_image(void *mlx, const char *background_file,
		int *img_width, int *img_height)
{
	void	*background_img;

	if (mlx == NULL)
	{
		ft_printf("%s", "Error:\nMLX pointer is NULL.\n");
		return (NULL);
	}
	if (background_file == NULL)
	{
		ft_printf("%s", "Error:\nBackground file path is NULL.\n");
		return (NULL);
	}
	background_img = mlx_xpm_file_to_image(mlx, (char *)background_file,
			img_width, img_height);
	if (background_img == NULL)
	{
		ft_printf("%s", "Error:\nmlx_xpm_file_to_image failed for %s\n",
			background_file);
		return (NULL);
	}
	return (background_img);
}

void	draw_background_image(t_draw_background_image_params params)
{
	int	y;
	int	x;

	y = 0;
	while (y < params.win_height)
	{
		x = 0;
		while (x < params.win_width)
		{
			mlx_put_image_to_window(params.mlx, params.window,
				params.background_img, x, y);
			x += params.img_width;
		}
		y += params.img_height;
	}
}

void	draw_tile(t_DrawTileParams params)
{
	int	draw_x;
	int	draw_y;

	if (params.tile_img == NULL)
		return ;
	draw_x = params.x * TILE_SIZE_REDUCED;
	draw_y = params.y * TILE_SIZE_REDUCED;
	mlx_put_image_to_window(params.mlx, params.window, params.tile_img, draw_x,
		draw_y);
}
