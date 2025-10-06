/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bfs_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 11:26:56 by crios             #+#    #+#             */
/*   Updated: 2024/09/17 14:42:07 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	free_visited(bool **visited, int map_height)
{
	int	i;

	i = 0;
	while (i < map_height)
	{
		free(visited[i]);
		i++;
	}
	free(visited);
}

void	free_queue(int **queue)
{
	free(queue[0]);
	free(queue[1]);
	free(queue);
}

void	add_to_queue(int **queue, int *rear, int x, int y)
{
	queue[0][*rear] = x;
	queue[1][*rear] = y;
	(*rear)++;
}

bool	bfs_wrapper(t_game *game, int start_x, int start_y, char target)
{
	return (bfs(game, start_x, start_y, target));
}
