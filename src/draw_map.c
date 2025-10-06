/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 15:29:07 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 11:59:19 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	*get_tile_image(t_game *game, char ch)
{
	if (ch == '1')
		return (game->wall_img);
	else if (ch == '0')
		return (game->empty_img);
	else if (ch == 'C')
		return (game->item_img);
	else if (ch == 'E')
		return (game->exit_img);
	else if (ch == 'P')
		return (game->player_img);
	else
	{
		ft_printf("%s", "Warning: Unknown character in map\n", ch);
		free_game_resources(game);
		exit(0);
	}
}

int	draw_map(t_game *game, const char *filename)
{
	int		file;
	int		result;

	file = open(filename, O_RDONLY);
	if (file < 0)
	{
		ft_printf("%s", "Error opening file");
		return (-1);
	}
	result = read_and_draw_map(game, file);
	if (result != 0)
		ft_printf("%s", "Error: read_and_draw_map failed\n");
	if (close(file) != 0)
	{
		ft_printf("%s", "Error closing file");
		return (-1);
	}
	return (result);
}
