/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   resize.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 13:42:23 by crios             #+#    #+#             */
/*   Updated: 2024/09/13 13:57:49 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	*create_new_image(t_ResizeSpriteParams params)
{
	void	*new_img;

	new_img = mlx_new_image(params.mlx, params.new_width, params.new_height);
	if (new_img == NULL)
	{
		ft_printf("%s", "Error: Failed to create new image\n");
		return (NULL);
	}
	return (new_img);
}

t_ImageData	get_image_data(t_ResizeSpriteParams params, void *new_img)
{
	t_ImageData	data;
	int			img_endian;
	int			new_img_endian;

	data.new_img_data = mlx_get_data_addr(new_img, &data.new_img_bits_per_pixel,
			&data.new_img_line_size, &new_img_endian);
	data.img_data = mlx_get_data_addr(params.img, &data.img_bits_per_pixel,
			&data.img_line_size, &img_endian);
	return (data);
}

void	copy_pixel(char *src_pixel, char *dst_pixel)
{
	if (src_pixel != NULL && dst_pixel != NULL)
	{
		dst_pixel[0] = src_pixel[0];
		dst_pixel[1] = src_pixel[1];
		dst_pixel[2] = src_pixel[2];
		dst_pixel[3] = src_pixel[3];
	}
}

void	resize_image(t_ResizeSpriteParams params, t_ImageData data)
{
	int		y;
	int		x;
	char	*src_pixel;
	char	*dst_pixel;

	y = 0;
	while (y < params.new_height)
	{
		x = 0;
		while (x < params.new_width)
		{
			src_pixel = data.img_data + ((y * params.original_height
						/ params.new_height) * data.img_line_size + (x
						* params.original_width / params.new_width)
					* (data.img_bits_per_pixel / 8));
			dst_pixel = data.new_img_data + (y * data.new_img_line_size + x
					* (data.new_img_bits_per_pixel / 8));
			copy_pixel(src_pixel, dst_pixel);
			x++;
		}
		y++;
	}
}

void	*resize_sprite(t_ResizeSpriteParams params)
{
	void		*new_img;
	t_ImageData	data;

	new_img = create_new_image(params);
	if (new_img == NULL)
		return (NULL);
	data = get_image_data(params, new_img);
	if (!data.new_img_data || !data.img_data)
	{
		mlx_destroy_image(params.mlx, new_img);
		return (NULL);
	}
	resize_image(params, data);
	return (new_img);
}
