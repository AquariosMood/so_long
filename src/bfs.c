/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bfs.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 10:58:18 by crios             #+#    #+#             */
/*   Updated: 2024/09/17 15:45:10 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

bool	bfs(t_game *game, int start_x, int start_y, char target)
{
	t_bfs	bfs;
	bool	found;

	prepare_bfs(game, &bfs, target);
	if (!bfs.queue || !bfs.visited || !bfs.front || !bfs.rear)
	{
		return (false);
	}
	add_to_queue(bfs.queue, bfs.rear, start_x, start_y);
	bfs.visited[start_y][start_x] = true;
	found = bfs_search(game, &bfs);
	free_visited(bfs.visited, game->map_height / TILE_SIZE);
	free_queue(bfs.queue);
	free(bfs.front);
	free(bfs.rear);
	return (found);
}

int	**initialize_queue(t_game *game)
{
	int	queue_size;
	int	*queue_x;
	int	*queue_y;
	int	**queue;

	queue_size = game->map_width * game->map_height / TILE_SIZE / TILE_SIZE;
	queue_x = malloc(queue_size * sizeof(int));
	queue_y = malloc(queue_size * sizeof(int));
	if (!queue_x || !queue_y)
	{
		ft_printf("%s", "Failed to allocate memory for BFS queue");
		free(queue_x);
		free(queue_y);
		return (NULL);
	}
	queue = malloc(2 * sizeof(int *));
	queue[0] = queue_x;
	queue[1] = queue_y;
	return (queue);
}

bool	**initialize_visited(t_game *game)
{
	int		height;
	bool	**visited;
	int		i;

	height = game->map_height / TILE_SIZE;
	visited = malloc(height * sizeof(bool *));
	i = 0;
	if (!visited)
		return (NULL);
	while (i < height)
	{
		visited[i] = calloc(game->map_width / TILE_SIZE, sizeof(bool));
		if (!visited[i])
		{
			free_visited(visited, i);
			return (NULL);
		}
		i++;
	}
	return (visited);
}

bool	bfs_search(t_game *game, t_bfs *bfs)
{
	int	x;
	int	y;

	while (*(bfs->front) < *(bfs->rear))
	{
		x = bfs->queue[0][*(bfs->front)];
		y = bfs->queue[1][*(bfs->front)];
		(*(bfs->front))++;
		if (game->map[y][x] == bfs->target)
			return (true);
		process_neighbors(game, bfs, x, y);
	}
	return (false);
}

void	process_neighbors(t_game *game, t_bfs *bfs, int x, int y)
{
	int	i;
	int	new_x;
	int	new_y;

	i = 0;
	while (i < 4)
	{
		new_x = x + bfs->directions[i][0];
		new_y = y + bfs->directions[i][1];
		if (is_valid_point(game, new_x, new_y) && !bfs->visited[new_y][new_x])
		{
			bfs->visited[new_y][new_x] = true;
			bfs->queue[0][*(bfs->rear)] = new_x;
			bfs->queue[1][*(bfs->rear)] = new_y;
			(*(bfs->rear))++;
			if (*(bfs->rear) >= (game->map_width * game->map_height / TILE_SIZE
					/ TILE_SIZE))
			{
				ft_printf("%s", "Warning: BFS queue overflow\n");
				return ;
			}
		}
		i++;
	}
}
