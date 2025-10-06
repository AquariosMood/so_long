/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 17:45:25 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 14:20:32 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	can_move(t_game *game, int x, int y)
{
	if (x < 0 || x >= game->map_width || y < 0 || y >= game->map_height)
		return (0);
	if (game->map[y][x] == '1')
		return (0);
	if (game->map[y][x] == 'E')
	{
		if (game->items_collected < game->total_items)
		{
			ft_printf("%s", "Vous devez ramasser tous les items!\n");
			return (0);
		}
	}
	return (1);
}

ssize_t	get_next_line(int fd, char *buffer, size_t size)
{
	ssize_t	bytes_read;
	ssize_t	total_read;
	char	ch;

	bytes_read = 0;
	total_read = 0;
	bytes_read = read(fd, &ch, 1);
	while (total_read < size - 1 && bytes_read > 0)
	{
		if (ch == '\n')
			break ;
		buffer[total_read++] = ch;
		bytes_read = read(fd, &ch, 1);
	}
	if (bytes_read == -1)
		return (-1);
	buffer[total_read] = '\0';
	return (total_read);
}

int	calculate_map_dimensions(int file, int *lines, int *max_width)
{
	char	line[1024];
	int		length;

	*lines = 0;
	*max_width = 0;
	while (get_next_line(file, line, sizeof(line)) > 0)
	{
		length = ft_strlen(line);
		if (length > 0 && line[length - 1] == '\n')
			line[length - 1] = '\0';
		if (length > *max_width)
			*max_width = length;
		(*lines)++;
	}
	if (*lines == 0 || *max_width == 0)
	{
		ft_printf("%s", "Error:\nMap dimensions are invalid\n");
		return (-1);
	}
	if ((*max_width == 3 && *lines == 5) || (*max_width == 5 && *lines == 3))
	{
		ft_printf("Error:\nThe map is too small to be possible.\n");
		return (EXIT_FAILURE);
	}
	return (0);
}

bool	check_map_is_rectangle(t_game *game)
{
	int	y;
	int	expected_width;
	int	current_width;

	y = 0;
	expected_width = ft_strlen(game->map[0]);
	while (y < game->map_height / TILE_SIZE)
	{
		current_width = ft_strlen(game->map[y]);
		if (current_width != expected_width)
		{
			ft_printf("%s", "Error:\nMap is not rectangular\n");
			free_game_resources(game);
			exit(0);
		}
		y++;
	}
	return (true);
}
