/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculate_map_size.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/17 15:02:13 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 14:20:48 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

static void	initialize_map_vars(t_MapSizeInfo *info)
{
	info->current_width = 0;
	info->max_width = 0;
	info->num_lines = 0;
}

static void	update_size(t_MapSizeInfo *info)
{
	if (info->current_width > info->max_width)
		info->max_width = info->current_width;
	info->current_width = 0;
	info->num_lines++;
}

static void	process_character(int file, t_MapSizeInfo *info)
{
	char	ch;
	ssize_t	result;

	result = read(file, &ch, 1);
	while (result > 0)
	{
		handle_character(ch, &info->current_width, &info->max_width,
			&info->num_lines);
		if (ch == '\n')
		{
			update_size(info);
		}
		else
		{
			info->current_width++;
		}
		result = read(file, &ch, 1);
	}
}

static void	finalize_map_size(const t_MapSizeInfo *info, int *width,
		int *height)
{
	int	final_width;
	int	final_height;

	final_width = info->max_width;
	final_height = info->num_lines;
	if (info->current_width > final_width)
		final_width = info->current_width;
	if (final_height == 0 && info->current_width > 0)
		final_height = 1;
	*width = final_width;
	*height = final_height;
}

int	calculate_map_size(int file, int *width, int *height)
{
	t_MapSizeInfo	info;

	initialize_map_vars(&info);
	process_character(file, &info);
	finalize_map_size(&info, width, height);
	return (0);
}
