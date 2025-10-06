/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bfs.helpers.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/17 13:20:52 by crios             #+#    #+#             */
/*   Updated: 2024/09/17 15:43:20 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

static int	**initialize_bfs_queue(t_game *game)
{
	int	**queue;

	queue = initialize_queue(game);
	if (!queue)
		ft_printf("%s", "Failed to initialize BFS queue\n");
	return (queue);
}

static bool	initialize_bfs_pointers(t_bfs *bfs)
{
	bfs->front = malloc(sizeof(int));
	bfs->rear = malloc(sizeof(int));
	if (!bfs->front || !bfs->rear)
	{
		ft_printf("%s", "Failed to allocate memory for BFS pointers\n");
		free(bfs->front);
		free(bfs->rear);
		return (false);
	}
	*(bfs->front) = 0;
	*(bfs->rear) = 0;
	return (true);
}

static bool	initialize_bfs_visited(t_game *game, t_bfs *bfs)
{
	bfs->visited = initialize_visited(game);
	if (!bfs->visited)
	{
		ft_printf("%s", "Failed to initialize visited array\n");
		return (false);
	}
	return (true);
}

static void	set_bfs_directions(t_bfs *bfs)
{
	bfs->directions[0][0] = 0;
	bfs->directions[0][1] = 1;
	bfs->directions[1][0] = 1;
	bfs->directions[1][1] = 0;
	bfs->directions[2][0] = 0;
	bfs->directions[2][1] = -1;
	bfs->directions[3][0] = -1;
	bfs->directions[3][1] = 0;
}

void	prepare_bfs(t_game *game, t_bfs *bfs, char target)
{
	bfs->queue = initialize_bfs_queue(game);
	if (!bfs->queue)
		return ;
	if (!initialize_bfs_pointers(bfs))
	{
		free_queue(bfs->queue);
		return ;
	}
	if (!initialize_bfs_visited(game, bfs))
	{
		free_queue(bfs->queue);
		free(bfs->front);
		free(bfs->rear);
		return ;
	}
	bfs->target = target;
	set_bfs_directions(bfs);
}
