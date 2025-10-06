/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_map_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 14:33:56 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 14:54:30 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	open_and_calculate_dimensions(t_game *game, const char *filename,
		t_map_info *map_info)
{
	map_info->file = open_map_file(filename);
	if (map_info->file < 0)
		return (-1);
	if (calculate_map_dimensions(map_info->file, &map_info->lines,
			&map_info->max_width) != 0)
	{
		close(map_info->file);
		free_game_resources(game);
		return (-1);
	}
	return (0);
}

int	allocate_and_load_map(t_game *game, t_map_info *map_info)
{
	if (allocate_map_memory(game, map_info->lines, map_info->max_width) != 0)
	{
		close(map_info->file);
		free_game_resources(game);
		return (-1);
	}
	if (lseek(map_info->file, 0, SEEK_SET) == -1)
	{
		ft_printf("%s", "Error:\nError seeking file.\n");
		free_game_resources(game);
		close(map_info->file);
		return (-1);
	}
	load_map_data(game, map_info->file, map_info->lines, map_info->max_width);
	close(map_info->file);
	return (0);
}

int	finalize_and_validate_map(t_game *game, int max_width, int lines)
{
	finalize_map_setup(game, max_width, lines);
	if (!is_map_closed(game))
	{
		free_game_resources(game);
		return (-1);
	}
	return (0);
}
