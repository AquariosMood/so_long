/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/26 11:30:35 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 14:15:43 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	initialize_game(t_game *game)
{
	game->old_player_x = game->player_x;
	game->old_player_y = game->player_y;
	return (0);
}

void	handle_character(char ch, int *current_width, int *max_width,
		int *num_lines)
{
	if (ch == '\n')
	{
		if (*current_width > *max_width)
			*max_width = *current_width;
		(*num_lines)++;
		*current_width = 0;
	}
	else
	{
		(*current_width)++;
	}
}

int	get_map_size(const char *map_file, int *map_width, int *map_height)
{
	int	file;
	int	result;

	file = open(map_file, O_RDONLY);
	if (file < 0)
	{
		ft_printf("%s", "Error:\nError opening file\n");
		return (-1);
	}
	result = calculate_map_size(file, map_width, map_height);
	if (close(file) != 0)
	{
		ft_printf("%s", "Error closing file\n");
		return (-1);
	}
	return (result);
}

int	close_window(void *param)
{
	t_game	*game;

	game = (t_game *)param;
	if (game)
		free_game_resources(game);
	exit(0);
}
