/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/07 09:53:25 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 14:56:09 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"
#include <stdbool.h>

int	allocate_map_memory(t_game *game, int lines, int max_width)
{
	int	i;

	game->map = malloc(sizeof(char *) * lines);
	if (!game->map)
		return (-1);
	i = 0;
	while (i < lines)
	{
		game->map[i] = malloc(sizeof(char) * (max_width + 1));
		if (!game->map[i])
		{
			while (i > 0)
			{
				i--;
				free(game->map[i]);
			}
			free(game->map);
			game->map = NULL;
			return (-1);
		}
		i++;
	}
	return (0);
}

int	open_map_file(const char *filename)
{
	int	file;

	file = open(filename, O_RDONLY);
	if (file < 0)
	{
		ft_printf("%s", "Error:\nError opening map file\n");
		return (-1);
	}
	return (file);
}

void	load_map_data(t_game *game, int file, int lines, int max_width)
{
	char	line[1024];
	int		i;
	int		len;

	i = 0;
	while (get_next_line(file, line, sizeof(line)) > 0 && i < lines)
	{
		len = ft_strlen(line);
		if (len > 0 && line[len - 1] == '\n')
			line[len - 1] = '\0';
		if (ft_strlen(line) > max_width)
			ft_printf("%s", "Warning: Line length exceeds max_width.\n");
		ft_strcpy(game->map[i], line);
		i++;
	}
}

int	finalize_map_setup(t_game *game, int max_width, int lines)
{
	if (max_width < 0 || lines < 0)
	{
		game->map_width = 0;
		game->map_height = 0;
		return (-1);
	}
	game->map_width = max_width * TILE_SIZE;
	game->map_height = lines * TILE_SIZE;
	game->win_width = game->map_width;
	game->win_height = game->map_height;
	return (0);
}

int	load_map(t_game *game, const char *filename)
{
	t_map_info	map_info;

	if (open_and_calculate_dimensions(game, filename, &map_info) != 0)
		return (-1);
	if (allocate_and_load_map(game, &map_info) != 0)
		return (-1);
	if (finalize_and_validate_map(game, map_info.max_width,
			map_info.lines) != 0)
		return (-1);
	count_total_items(game);
	return (0);
}
