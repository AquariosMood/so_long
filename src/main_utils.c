/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 14:29:42 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 14:33:28 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	run_game(t_game *game, t_DrawBackgroundParams *bg_params,
		const char *map_file)
{
	set_up_hooks(game);
	draw_player(game);
	mlx_loop(game->mlx);
}
